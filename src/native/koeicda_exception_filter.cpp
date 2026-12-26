#include <caocao/native/koeicda_exception_filter.hpp>

#include <caocao/native/koeicda_crt.hpp>
#include <caocao/native/native_module_addresses.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <array>
#include <cstdint>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kDefaultRecordPreferredAddress = 0x10008070U;
constexpr std::size_t kRegisteredRecordCapacity = 10U;
constexpr std::uint32_t kFloatingPointSelector = 8U;
constexpr std::uintptr_t kNativeFloatingClearFirstPreferredAddress = 0x100080E8U;
constexpr std::uintptr_t kNativeFloatingClearCountPreferredAddress = 0x100080ECU;
constexpr std::uintptr_t kNativeRegisteredRecordCountPreferredAddress = 0x100080F4U;

constexpr std::array<KoeicdaExceptionRecord, kRegisteredRecordCapacity>
    kDefaultRecords{{
        {0xc0000005U, 0x0bU, 0U},
        {0xc000001dU, 0x04U, 0U},
        {0xc0000096U, 0x04U, 0U},
        {0xc000008dU, 0x08U, 0U},
        {0xc000008eU, 0x08U, 0U},
        {0xc000008fU, 0x08U, 0U},
        {0xc0000090U, 0x08U, 0U},
        {0xc0000091U, 0x08U, 0U},
        {0xc0000092U, 0x08U, 0U},
        {0xc0000093U, 0x08U, 0U},
    }};

std::array<KoeicdaExceptionRecord, kRegisteredRecordCapacity>
    default_records = kDefaultRecords;
std::uint32_t registered_record_count_storage = 10U;
std::uint32_t floating_clear_first_storage = 3U;
std::uint32_t floating_clear_count_storage = 7U;

std::uint32_t& exception_state_value(
    std::uint32_t* configured, std::uint32_t* fallback,
    std::uintptr_t native_address) noexcept {
  if (configured == fallback && native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(native_address);
  }
  return *configured;
}

std::uint32_t& registered_record_count_value(
    std::uint32_t* configured) noexcept {
  return exception_state_value(configured, &registered_record_count_storage,
                               koeicda_native_address(
                                   kNativeRegisteredRecordCountPreferredAddress));
}

std::uint32_t& floating_clear_first_value(
    std::uint32_t* configured) noexcept {
  return exception_state_value(configured, &floating_clear_first_storage,
                               koeicda_native_address(
                                   kNativeFloatingClearFirstPreferredAddress));
}

std::uint32_t& floating_clear_count_value(
    std::uint32_t* configured) noexcept {
  return exception_state_value(configured, &floating_clear_count_storage,
                               koeicda_native_address(
                                   kNativeFloatingClearCountPreferredAddress));
}

KoeicdaExceptionRecord* __cdecl resolve_default_records(
    std::uint32_t initializer_address) noexcept {
  const auto default_record_address = static_cast<std::uint32_t>(
      koeicda_native_address(kDefaultRecordPreferredAddress));
  if (initializer_address == default_record_address) {
    if (native_image_is_mapped()) {
      return reinterpret_cast<KoeicdaExceptionRecord*>(
          default_record_address);
    }
    return default_records.data();
  }
  return reinterpret_cast<KoeicdaExceptionRecord*>(
      static_cast<std::uintptr_t>(initializer_address));
}

std::int32_t __stdcall default_unhandled_exception_filter(
    void* exception_pointers) noexcept {
  return ::UnhandledExceptionFilter(
      static_cast<LPEXCEPTION_POINTERS>(exception_pointers));
}

const KoeicdaExceptionFilterDependencies kDefaultDependencies = {
    &resolve_default_records,
    &default_unhandled_exception_filter,
    &registered_record_count_storage,
    &floating_clear_first_storage,
    &floating_clear_count_storage,
};

KoeicdaExceptionFilterDependencies dependencies = kDefaultDependencies;

void invoke_one_argument_handler(
    std::uintptr_t handler, std::uint32_t selector) noexcept {
  using Handler = std::uint32_t(__cdecl*)(std::uint32_t);
  (void)reinterpret_cast<Handler>(handler)(selector);
}

void invoke_context_handler(
    std::uintptr_t handler, std::uint32_t selector,
    std::uint32_t exception_code) noexcept {
  using Handler = std::uint32_t(__cdecl*)(
      std::uint32_t, std::uint32_t);
  (void)reinterpret_cast<Handler>(handler)(selector, exception_code);
}

std::uint32_t map_floating_point_code(
    std::uint32_t exception_code, std::uint32_t current) noexcept {
  switch (exception_code) {
    case 0xc000008eU: return 0x83U;
    case 0xc0000090U: return 0x81U;
    case 0xc0000091U: return 0x84U;
    case 0xc0000093U: return 0x85U;
    case 0xc000008dU: return 0x82U;
    case 0xc000008fU: return 0x86U;
    case 0xc0000092U: return 0x8aU;
    default: return current;
  }
}

void clear_floating_point_payloads(
    KoeicdaExceptionRecord* records) noexcept {
  auto& hooks = dependencies;
  const auto first = floating_clear_first_value(hooks.floating_clear_first);
  const auto end =
      first + floating_clear_count_value(hooks.floating_clear_count);
  if (static_cast<std::int32_t>(first) >=
      static_cast<std::int32_t>(end)) {
    return;
  }
  for (std::uint32_t index = first; index != end; ++index) {
    records[index].payload = 0U;
  }
}

}  // namespace

KoeicdaExceptionFilterDependencies&
koeicda_exception_filter_dependencies() noexcept {
  return dependencies;
}

void reset_koeicda_exception_filter_dependencies() noexcept {
  if (!native_image_is_mapped()) {
    default_records = kDefaultRecords;
    registered_record_count_storage = 10U;
    floating_clear_first_storage = 3U;
    floating_clear_count_storage = 7U;
  }
  dependencies = kDefaultDependencies;
}

std::int32_t __cdecl filter_koeicda_structured_exception(
    std::uint32_t exception_code, void* exception_pointers) noexcept {
  auto& hooks = dependencies;
  auto* const thread = koeicda_crt_dependencies().get_thread_data();
  auto* const records = hooks.resolve_records(thread->initializer_address);
  auto* cursor = records;
  const auto record_count =
      registered_record_count_value(hooks.registered_record_count);
  const auto* const end = records + record_count;

  do {
    if (cursor->primary == exception_code) break;
    ++cursor;
  } while (cursor < end);

  if (cursor >= end || cursor->primary != exception_code) {
    cursor = nullptr;
  }
  if (cursor == nullptr || cursor->payload == 0U) {
    return hooks.unhandled_exception_filter(exception_pointers);
  }

  if (cursor->payload == 5U) {
    cursor->payload = 0U;
    return 1;
  }
  if (cursor->payload == 1U) return -1;

  const auto saved_context = thread->exception_context;
  thread->exception_context = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(exception_pointers));

  const auto handler = cursor->payload;
  if (cursor->secondary == kFloatingPointSelector) {
    clear_floating_point_payloads(records);
    const auto saved_selector = thread->floating_point_selector;
    const auto mapped =
        map_floating_point_code(cursor->primary, saved_selector);
    thread->floating_point_selector = mapped;
    invoke_context_handler(handler, kFloatingPointSelector, mapped);
    thread->floating_point_selector = saved_selector;
  } else {
    cursor->payload = 0U;
    invoke_one_argument_handler(handler, cursor->secondary);
  }

  thread->exception_context = saved_context;
  return -1;
}

}  // namespace caocao::native
