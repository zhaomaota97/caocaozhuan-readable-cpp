#include <caocao/native/local_unwind.hpp>

#include <caocao/native/exception_context_capture.hpp>

#include <intrin.h>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kLocalUnwindHandler = 0x00480F10U;
constexpr std::uint32_t kKoeicdaLocalUnwindHandler = 0x100041A0U;
constexpr std::uint32_t kLocalUnwindScope = 0xFFFFFFFEU;
constexpr std::uint32_t kCleanupToken = 0x101U;

void call_capture(std::uint32_t cleanup_token,
                  std::uint32_t cleanup_entry) noexcept {
  std::uint32_t caller_frame[3] = {0U, 0U, cleanup_token};
  capture_exception_context_from_caller_frame(
      caller_frame, cleanup_entry);
}

LocalUnwindCaptureEntry capture_entry = &call_capture;

LocalUnwindHandlerEntry* entry_at(
    LocalUnwindHandlerEntry* entries, std::int32_t index) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(entries) +
      static_cast<std::uint32_t>(index) * 0x0CU;
  return reinterpret_cast<LocalUnwindHandlerEntry*>(address);
}

}  // namespace

LocalUnwindCaptureEntry& local_unwind_capture_dependencies() noexcept {
  return capture_entry;
}

void reset_local_unwind_capture_dependencies() noexcept {
  capture_entry = &call_capture;
}

#pragma warning(push)
#pragma warning(disable : 4733)
void run_local_unwind(
    LocalUnwindRegistration* registration, std::int32_t stop_index,
    std::uint32_t handler_entry) noexcept {
  const auto selected = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(registration));
#if defined(_M_IX86)
  const auto previous = static_cast<std::uint32_t>(__readfsdword(0));
  std::uint32_t exception_registration[4] = {
      previous, handler_entry, kLocalUnwindScope, selected};
  __writefsdword(
      0, static_cast<unsigned long>(
             reinterpret_cast<std::uintptr_t>(exception_registration)));
#endif
  std::int32_t index = registration->current_index;
  while (index != -1 && index != stop_index) {
    LocalUnwindHandlerEntry* const entry =
        entry_at(registration->handlers, index);
    const std::int32_t next_index = entry->next_index;
    registration->current_index = next_index;
#if defined(_M_IX86)
    exception_registration[2] = static_cast<std::uint32_t>(next_index);
#endif
    if (entry->skip_cleanup == 0U) {
      local_unwind_capture_dependencies()(
          kCleanupToken,
          static_cast<std::uint32_t>(
              reinterpret_cast<std::uintptr_t>(entry->cleanup)));
      entry->cleanup();
    }
    index = next_index;
  }
#if defined(_M_IX86)
  __writefsdword(0, previous);
#endif
}

void __cdecl local_unwind2(
    LocalUnwindRegistration* registration, std::int32_t stop_index) noexcept {
  run_local_unwind(registration, stop_index, kLocalUnwindHandler);
}

void __cdecl local_unwind2_koeicda(
    LocalUnwindRegistration* registration, std::int32_t stop_index) noexcept {
  run_local_unwind(registration, stop_index, kKoeicdaLocalUnwindHandler);
}
#pragma warning(pop)

}  // namespace caocao::native
