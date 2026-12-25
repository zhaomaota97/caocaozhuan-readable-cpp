#include <caocao/native/exception_filter.hpp>

#include <caocao/native/game_lookup_tables.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <cstdint>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::int32_t kContinueExecution = 1;
constexpr std::int32_t kContinueSearch = -1;
constexpr std::uint32_t kClearedPayload = 0U;
constexpr std::uint32_t kIgnorePayloadSentinel = 1U;
constexpr std::uint32_t kUnwindPayloadSentinel = 5U;
constexpr std::uint32_t kFloatingPointSelector = 8U;
constexpr std::uintptr_t kNativeActiveExceptionContext = 0x004BCCD4U;
constexpr std::uintptr_t kNativeHandlerRecordFirst = 0x0048F3C0U;
constexpr std::uintptr_t kNativeHandlerRecordCount = 0x0048F3C4U;
constexpr std::uintptr_t kNativeFloatingPointCode = 0x0048F3CCU;

std::uint32_t active_exception_context_storage = 0U;
std::uint32_t handler_record_first_storage = 0U;
std::uint32_t handler_record_count_storage = 0U;
std::uint32_t floating_point_exception_code_storage = 0U;

std::uint32_t& exception_state_value(
    std::uint32_t* configured, std::uint32_t* fallback,
    std::uintptr_t native_address) noexcept {
  if (configured == fallback && native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(native_address);
  }
  return *configured;
}

std::uint32_t& active_exception_context_value(
    std::uint32_t* configured) noexcept {
  return exception_state_value(configured, &active_exception_context_storage,
                               kNativeActiveExceptionContext);
}

std::uint32_t& handler_record_first_value(
    std::uint32_t* configured) noexcept {
  return exception_state_value(configured, &handler_record_first_storage,
                               kNativeHandlerRecordFirst);
}

std::uint32_t& handler_record_count_value(
    std::uint32_t* configured) noexcept {
  return exception_state_value(configured, &handler_record_count_storage,
                               kNativeHandlerRecordCount);
}

std::uint32_t& floating_point_code_value(
    std::uint32_t* configured) noexcept {
  return exception_state_value(configured, &floating_point_exception_code_storage,
                               kNativeFloatingPointCode);
}

std::int32_t __stdcall default_unhandled_exception_filter(
    void* exception_pointers) noexcept {
  return ::UnhandledExceptionFilter(
      static_cast<LPEXCEPTION_POINTERS>(exception_pointers));
}

const ExceptionFilterDependencies kDefaultDependencies = {
    &default_unhandled_exception_filter,
    &active_exception_context_storage,
    &handler_record_first_storage,
    &handler_record_count_storage,
    &floating_point_exception_code_storage,
};

ExceptionFilterDependencies dependencies = kDefaultDependencies;

std::uint32_t native_address(const void* pointer) noexcept {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

void clear_registered_payload_range() noexcept {
  auto& hooks = dependencies;
  const auto first = handler_record_first_value(hooks.handler_record_first);
  const auto end =
      first + handler_record_count_value(hooks.handler_record_count);
  if (static_cast<std::int32_t>(first) >= static_cast<std::int32_t>(end)) {
    return;
  }
  for (std::uint32_t index = first; index != end; ++index) {
    auto* const record = registered_lookup_record(index);
    if (record != nullptr) record->payload = kClearedPayload;
  }
}

std::uint32_t map_floating_point_code(std::uint32_t exception_code,
                                     std::uint32_t current) noexcept {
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

void invoke_one_argument_handler(std::uintptr_t handler,
                                 std::uint32_t signal) noexcept {
  using Handler = std::uint32_t(__cdecl*)(std::uint32_t);
  (void)reinterpret_cast<Handler>(handler)(signal);
}

void invoke_context_handler(std::uintptr_t handler, std::uint32_t signal,
                            std::uint32_t context) noexcept {
  using Handler = std::uint32_t(__cdecl*)(std::uint32_t, std::uint32_t);
  (void)reinterpret_cast<Handler>(handler)(signal, context);
}

}  // namespace

ExceptionFilterDependencies& exception_filter_dependencies() noexcept {
  return dependencies;
}

void reset_exception_filter_dependencies() noexcept {
  if (!native_image_is_mapped()) {
    active_exception_context_storage = 0U;
    handler_record_first_storage = 0U;
    handler_record_count_storage = 0U;
    floating_point_exception_code_storage = 0U;
  }
  dependencies = kDefaultDependencies;
}

std::int32_t __cdecl filter_structured_exception(
    std::uint32_t exception_code, void* exception_pointers) noexcept {
  auto* const record = find_registered_primary(exception_code);
  if (record == nullptr || record->payload == 0U) {
    return dependencies.unhandled_exception_filter(exception_pointers);
  }

  const auto handler = record->payload;
  if (handler == kUnwindPayloadSentinel) {
    record->payload = kClearedPayload;
    return kContinueExecution;
  }
  if (handler == kIgnorePayloadSentinel) return kContinueSearch;

  auto& hooks = dependencies;
  auto& active_context = active_exception_context_value(
      hooks.active_exception_context);
  const auto saved_context = active_context;
  active_context = native_address(exception_pointers);

  if (record->secondary == kFloatingPointSelector) {
    clear_registered_payload_range();
    auto& floating_point_code = floating_point_code_value(
        hooks.floating_point_exception_code);
    const auto saved_code = floating_point_code;
    const auto mapped_code =
        map_floating_point_code(record->primary, saved_code);
    floating_point_code = mapped_code;
    invoke_context_handler(handler, kFloatingPointSelector, mapped_code);
    floating_point_code = saved_code;
  } else {
    record->payload = kClearedPayload;
    invoke_one_argument_handler(handler, record->secondary);
  }

  active_context = saved_context;
  return kContinueSearch;
}

}  // namespace caocao::native
