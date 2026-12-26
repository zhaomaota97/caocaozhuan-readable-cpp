#include <caocao/native/autodll_exception_validation.hpp>
#include <caocao/native/native_module_addresses.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

#pragma warning(disable : 4733)

#if defined(_M_IX86)
#include <intrin.h>
#endif

#if defined(_WIN32)
#include <windows.h>
#endif

namespace caocao::native {
namespace {

constexpr std::uint32_t kPageSize = 0x1000U;
constexpr std::uint32_t kImageType = 0x01000000U;
constexpr std::uint32_t kInvalidRegistrationCount = 0xFFFFFFFFU;
constexpr std::size_t kMemoryInformationSize = 0x1CU;

AutoDllExceptionValidationState default_state{};

constexpr std::uintptr_t kNativeCountPreferredAddress = 0x1000A410U;
constexpr std::uintptr_t kNativePageBasesPreferredAddress = 0x1000A418U;
constexpr std::uintptr_t kNativeLockPreferredAddress = 0x1000A458U;
std::uint32_t& count_value(AutoDllExceptionValidationState* state) noexcept {
  if (state == &default_state && native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(autodll_native_address(kNativeCountPreferredAddress));
  }
  return state->count;
}

std::uint32_t& page_base_value(
    AutoDllExceptionValidationState* state,
    std::size_t index) noexcept {
  if (state == &default_state && native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(
        autodll_native_address(kNativePageBasesPreferredAddress) + index * sizeof(std::uint32_t));
  }
  return state->page_bases[index];
}

volatile std::int32_t& lock_value(
    AutoDllExceptionValidationState* state) noexcept {
  if (state == &default_state && native_image_is_mapped()) {
    return *reinterpret_cast<volatile std::int32_t*>(autodll_native_address(kNativeLockPreferredAddress));
  }
  return state->lock;
}

std::uint8_t* load_pointer(const void* address) noexcept {
  std::uint8_t* value = nullptr;
  std::memcpy(&value, address, sizeof(value));
  return value;
}

std::uint32_t load_word(const void* address) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, address, sizeof(value));
  return value;
}

std::uint16_t load_word16(const void* address) noexcept {
  std::uint16_t value = 0;
  std::memcpy(&value, address, sizeof(value));
  return value;
}

void default_get_thread_context(AutoDllThreadContext* context) noexcept {
#if defined(_M_IX86)
  context->exception_registration = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(__readfsdword(0)));
  context->stack_base = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(__readfsdword(4)));
  context->stack_limit = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(__readfsdword(8)));
#else
  context->exception_registration = nullptr;
  context->stack_base = nullptr;
  context->stack_limit = nullptr;
#endif
}

std::size_t __stdcall default_virtual_query(
    const void* address, void* information,
    std::size_t information_size) noexcept {
#if defined(_WIN32)
  MEMORY_BASIC_INFORMATION native{};
  const auto result = ::VirtualQuery(address, &native, sizeof(native));
  if (result != 0 && information != nullptr) {
    std::memcpy(information, &native,
                (std::min)(information_size, sizeof(native)));
  }
  return result;
#else
  (void)address;
  (void)information;
  (void)information_size;
  return 0;
#endif
}

std::int32_t __stdcall default_interlocked_exchange(
    volatile std::int32_t* target, std::int32_t value) noexcept {
#if defined(_WIN32)
  return static_cast<std::int32_t>(::InterlockedExchange(
      reinterpret_cast<volatile LONG*>(target), value));
#else
  const auto previous = *target;
  *target = value;
  return previous;
#endif
}

const AutoDllExceptionValidationDependencies kDefaultDependencies = {
    &default_state,
    &default_get_thread_context,
    &default_virtual_query,
    &default_interlocked_exchange,
};

AutoDllExceptionValidationDependencies dependencies = kDefaultDependencies;

enum class ImageRegistration {
  kInvalidImage,
  kExecutableSection,
  kCacheable,
};

ImageRegistration validate_image_registration(
    std::uint8_t* allocation_base, const std::uint8_t* registration) noexcept {
  if (load_word16(allocation_base) != 0x5A4DU) {
    return ImageRegistration::kInvalidImage;
  }
  const auto pe_offset = load_word(allocation_base + 0x3CU);
  auto* const pe = allocation_base + pe_offset;
  if (load_word(pe) != 0x00004550U ||
      load_word16(pe + 0x18U) != 0x010BU ||
      load_word16(pe + 6U) == 0) {
    return ImageRegistration::kInvalidImage;
  }

  const auto optional_header_size = load_word16(pe + 0x14U);
  const auto section_offset =
      static_cast<std::uint64_t>(pe_offset) + 0x18U + optional_header_size;
  const auto* const section = allocation_base + section_offset;
  const auto section_begin = load_word(section + 0x0CU);
  const auto section_size = load_word(section + 8U);
  const auto relative_registration = static_cast<std::uint32_t>(
      registration - allocation_base);
  if (section_begin > relative_registration ||
      relative_registration - section_begin >= section_size) {
    return ImageRegistration::kCacheable;
  }
  return (*(section + 0x27U) & 0x80U) != 0
             ? ImageRegistration::kExecutableSection
             : ImageRegistration::kCacheable;
}

void remember_page(
    AutoDllExceptionValidationState& state,
    std::uint32_t page_base) noexcept {
  auto& count = count_value(&state);
  auto index = static_cast<std::int32_t>(count) - 1;
  while (index >= 0 &&
         page_base_value(&state, static_cast<std::size_t>(index)) !=
             page_base) {
    --index;
  }
  if (index == 0) return;
  if (index < 0) {
    const auto limit = static_cast<std::uint32_t>(
        count < state.page_bases.size() ? count
                                        : state.page_bases.size() - 1U);
    for (std::uint32_t slot = 0; slot <= limit; ++slot) {
      std::swap(page_base_value(&state, slot), page_base);
    }
    if (count < state.page_bases.size()) ++count;
    return;
  }

  for (std::int32_t slot = 0; slot <= index; ++slot) {
    std::swap(page_base_value(&state, static_cast<std::size_t>(slot)),
              page_base);
  }
}

}  // namespace

AutoDllExceptionValidationDependencies&
autodll_exception_validation_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_exception_validation_dependencies() noexcept {
  default_state = AutoDllExceptionValidationState{};
  dependencies = kDefaultDependencies;
}

AutoDllExceptionValidationState autodll_exception_validation_state() noexcept {
  auto* const state = dependencies.state;
  AutoDllExceptionValidationState result;
  result.count = count_value(state);
  for (std::size_t index = 0; index < result.page_bases.size(); ++index) {
    result.page_bases[index] = page_base_value(state, index);
  }
  result.lock = lock_value(state);
  return result;
}

std::uint32_t __cdecl validate_autodll_exception_registration(
    void* registration) noexcept {
  auto& hooks = dependencies;
  auto& state = *hooks.state;
  auto* const bytes = static_cast<std::uint8_t*>(registration);
  auto* const function_table = load_pointer(bytes + 8U);
  if ((reinterpret_cast<std::uintptr_t>(function_table) & 3U) != 0) return 0;

  AutoDllThreadContext thread_context{};
  hooks.get_thread_context(&thread_context);
  const auto function_address =
      reinterpret_cast<std::uintptr_t>(function_table);
  if (function_address >=
          reinterpret_cast<std::uintptr_t>(thread_context.stack_limit) &&
      function_address <
          reinterpret_cast<std::uintptr_t>(thread_context.stack_base)) {
    return 0;
  }

  const auto registration_count = load_word(bytes + 0x0CU);
  if (registration_count == kInvalidRegistrationCount) return 1;

  std::uint32_t handler_count = 0;
  auto* entry = function_table;
  for (std::uint32_t index = 0; index <= registration_count; ++index) {
    const auto scope_start = load_word(entry);
    if (scope_start != kInvalidRegistrationCount && index <= scope_start) {
      return 0;
    }
    if (load_word(entry + 4U) != 0) ++handler_count;
    entry += 0x0CU;
  }

  if (handler_count != 0) {
    const auto* const base_entry = load_pointer(bytes - 8U);
    const auto base_address = reinterpret_cast<std::uintptr_t>(base_entry);
    if (base_address <
            reinterpret_cast<std::uintptr_t>(thread_context.stack_limit) ||
        base_address >= reinterpret_cast<std::uintptr_t>(registration)) {
      return 0;
    }
  }

  const auto page_base = static_cast<std::uint32_t>(function_address) &
                         ~(kPageSize - 1U);
  for (std::uint32_t index = 0; index < count_value(&state); ++index) {
    if (page_base_value(&state, index) != page_base) continue;
    if (index == 0) return 1;
    auto& lock = lock_value(&state);
    if (hooks.interlocked_exchange(&lock, 1) != 0) return 1;
    remember_page(state, page_base);
    hooks.interlocked_exchange(&lock, 0);
    return 1;
  }

  std::array<std::uint8_t, kMemoryInformationSize> information{};
  if (hooks.virtual_query(function_table, information.data(),
                          information.size()) == 0U) {
    return kInvalidRegistrationCount;
  }
  if (load_word(information.data() + 0x18U) != kImageType) {
    return kInvalidRegistrationCount;
  }

  if ((information[0x14U] & 0xCCU) != 0) {
    auto* const allocation_base = load_pointer(information.data() + 4U);
    const auto image =
        validate_image_registration(allocation_base, function_table);
    if (image == ImageRegistration::kInvalidImage) {
      return kInvalidRegistrationCount;
    }
    if (image == ImageRegistration::kExecutableSection) return 0U;
  }

  auto& lock = lock_value(&state);
  if (hooks.interlocked_exchange(&lock, 1) != 0) return 1;
  remember_page(state, page_base);
  hooks.interlocked_exchange(&lock, 0);
  return 1;
}

}  // namespace caocao::native
