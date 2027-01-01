#include <caocao/native/koeicda_crt.hpp>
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

std::array<std::uint32_t, 16> validated_page_bases{};
std::uint32_t validated_page_count = 0;
volatile std::int32_t validation_lock = 0;

constexpr std::uintptr_t kNativeValidatedPageCount = 0x10008BF8U;
constexpr std::uintptr_t kNativeValidatedPageBases = 0x10008C00U;
constexpr std::uintptr_t kNativeValidationLock = 0x10008C40U;

bool koeicda_state_is_mapped() noexcept {
  return native_image_is_mapped() &&
         ::GetModuleHandleA("Koeicda.dll") != nullptr;
}

std::array<std::uint32_t, 16>& validated_page_bases_storage() noexcept {
  if (koeicda_state_is_mapped()) {
    return *reinterpret_cast<std::array<std::uint32_t, 16>*>(
        koeicda_native_address(kNativeValidatedPageBases));
  }
  return validated_page_bases;
}

std::uint32_t& validated_page_count_storage() noexcept {
  if (koeicda_state_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(
        koeicda_native_address(kNativeValidatedPageCount));
  }
  return validated_page_count;
}

volatile std::int32_t& validation_lock_storage() noexcept {
  if (koeicda_state_is_mapped()) {
    return *reinterpret_cast<volatile std::int32_t*>(
        koeicda_native_address(kNativeValidationLock));
  }
  return validation_lock;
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

void store_word(void* address, std::uint32_t value) noexcept {
  std::memcpy(address, &value, sizeof(value));
}

void store_pointer(void* address, const void* value) noexcept {
  std::memcpy(address, &value, sizeof(value));
}

void default_get_thread_context(KoeicdaThreadContext* context) noexcept {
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
  const auto result = ::VirtualQuery(
      address, &native, sizeof(native));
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

bool registration_points_into_stack(
    const void* registration, const KoeicdaThreadContext& context) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(registration);
  return address >= reinterpret_cast<std::uintptr_t>(context.stack_limit) &&
         address < reinterpret_cast<std::uintptr_t>(context.stack_base);
}

bool image_section_contains(
    std::uint8_t* allocation_base, const std::uint8_t* registration,
    std::size_t available) noexcept {
  if (available < 0x40U || load_word16(allocation_base) != 0x5A4DU) {
    return false;
  }
  const auto pe_offset = load_word(allocation_base + 0x3CU);
  if (pe_offset > available - 0x18U) return false;
  auto* const pe = allocation_base + pe_offset;
  if (load_word(pe) != 0x00004550U ||
      load_word16(pe + 0x18U) != 0x010BU ||
      load_word16(pe + 6U) == 0) {
    return false;
  }

  const auto optional_header_size = load_word16(pe + 0x14U);
  const auto section_offset =
      static_cast<std::uint64_t>(pe_offset) + 0x18U + optional_header_size;
  if (section_offset + 0x28U > available) return false;
  auto* const section = allocation_base + section_offset;
  const auto section_begin = load_word(section + 0x0CU);
  const auto section_size = load_word(section + 8U);
  const auto relative_registration = static_cast<std::uint32_t>(
      registration - allocation_base);
  return section_begin <= relative_registration &&
         relative_registration - section_begin < section_size &&
         (*(section + 0x27U) & 0x80U) != 0;
}

void remember_page(std::uint32_t page_base) noexcept {
  auto& pages = validated_page_bases_storage();
  auto& count = validated_page_count_storage();
  auto index = static_cast<std::int32_t>(count) - 1;
  while (index >= 0 && pages[static_cast<std::size_t>(index)] != page_base) {
    --index;
  }
  if (index == 0) return;
  if (index < 0) {
    const auto limit = static_cast<std::uint32_t>(
        count < pages.size() ? count : pages.size() - 1U);
    for (std::uint32_t slot = 0; slot <= limit; ++slot) {
      std::swap(pages[slot], page_base);
    }
    if (count < pages.size()) {
      ++count;
    }
    return;
  }

  for (std::int32_t slot = 0; slot <= index; ++slot) {
    std::swap(pages[static_cast<std::size_t>(slot)], page_base);
  }
}

}  // namespace

#if defined(_M_IX86)
__declspec(naked) void __cdecl seh_prolog(
    std::uint32_t, std::uint32_t) noexcept {
  __asm {
    push 100023D0h
    mov eax, dword ptr fs:[0]
    push eax
    mov eax, dword ptr [esp + 0x10]
    mov dword ptr [esp + 0x10], ebp
    lea ebp, [esp + 0x10]
    sub esp, eax
    push ebx
    push esi
    push edi
    mov eax, dword ptr [ebp - 8]
    mov dword ptr [ebp - 0x18], esp
    push eax
    mov eax, dword ptr [ebp - 4]
    mov dword ptr [ebp - 4], 0FFFFFFFFh
    mov dword ptr [ebp - 8], eax
    lea eax, [ebp - 0x10]
    mov dword ptr fs:[0], eax
    ret
  }
}

__declspec(naked) void __cdecl seh_epilog() noexcept {
  __asm {
    mov ecx, dword ptr [ebp - 0x10]
    mov dword ptr fs:[0], ecx
    pop ecx
    pop edi
    pop esi
    pop ebx
    leave
    push ecx
    ret
  }
}
#else
void __cdecl seh_prolog(std::uint32_t, std::uint32_t) noexcept {}
void __cdecl seh_epilog() noexcept {}
#endif

void reset_exception_validation_state() noexcept {
  if (!koeicda_state_is_mapped()) {
    validated_page_bases.fill(0);
    validated_page_count = 0;
    validation_lock = 0;
  }
}

KoeicdaExceptionValidationState exception_validation_state() noexcept {
  return {validated_page_count_storage(), validated_page_bases_storage()};
}

std::uint32_t __cdecl validate_exception_registrations(
    void* registration) noexcept {
  if (registration == nullptr) return 0;
  auto* const bytes = static_cast<std::uint8_t*>(registration);
  auto* const function_table = load_pointer(bytes + 8U);
  if ((reinterpret_cast<std::uintptr_t>(function_table) & 3U) != 0) return 0;

  KoeicdaThreadContext thread_context{};
  auto& runtime_dependencies = koeicda_crt_dependencies();
  if (runtime_dependencies.get_thread_context != nullptr) {
    runtime_dependencies.get_thread_context(&thread_context);
  } else {
    default_get_thread_context(&thread_context);
  }
  if (registration_points_into_stack(function_table, thread_context)) {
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

  const auto page_base = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(function_table)) & ~(kPageSize - 1U);
  auto& pages = validated_page_bases_storage();
  auto& count = validated_page_count_storage();
  auto& lock = validation_lock_storage();
  for (std::uint32_t index = 0; index < count; ++index) {
    if (pages[index] != page_base) continue;
    if (index == 0) return 1;
    const auto previous = runtime_dependencies.interlocked_exchange != nullptr
                              ? runtime_dependencies.interlocked_exchange(
                                    &lock, 1)
                              : default_interlocked_exchange(
                                    &lock, 1);
    if (previous != 0) {
      return 1;
    }
    remember_page(page_base);
    (runtime_dependencies.interlocked_exchange != nullptr
         ? runtime_dependencies.interlocked_exchange(&lock, 0)
         : default_interlocked_exchange(&lock, 0));
    return 1;
  }

  std::array<std::uint8_t, kMemoryInformationSize> information{};
  const auto query_result = runtime_dependencies.virtual_query != nullptr
                                ? runtime_dependencies.virtual_query(
                                      function_table, information.data(),
                                      information.size())
                                : default_virtual_query(
                                      function_table, information.data(),
                                      information.size());
  if (query_result == 0) {
    return kInvalidRegistrationCount;
  }
  if (load_word(information.data() + 0x18U) != kImageType) {
    return kInvalidRegistrationCount;
  }

  if ((information[0x14U] & 0xCCU) != 0) {
    auto* const allocation_base = load_pointer(information.data() + 4U);
    constexpr std::size_t kImageProbeSize = 0x10000U;
    if (!image_section_contains(
            allocation_base, function_table, kImageProbeSize)) {
      return kInvalidRegistrationCount;
    }
    return 0;
  }

  const auto previous = runtime_dependencies.interlocked_exchange != nullptr
                            ? runtime_dependencies.interlocked_exchange(
                                  &lock, 1)
                            : default_interlocked_exchange(
                                  &lock, 1);
  if (previous != 0) return 1;
  remember_page(page_base);
  (runtime_dependencies.interlocked_exchange != nullptr
       ? runtime_dependencies.interlocked_exchange(&lock, 0)
       : default_interlocked_exchange(&lock, 0));
  return 1;
}

}  // namespace caocao::native
