#include <caocao/native/autodll_local_unwind.hpp>

#include <caocao/native/autodll_exception_context.hpp>
#include <caocao/native/native_module_addresses.hpp>

#include <intrin.h>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kAutoDllLocalUnwindHandlerPreferredAddress =
    0x10004360U;
constexpr std::uint32_t kLocalUnwindScope = 0xFFFFFFFEU;
constexpr std::uint32_t kCleanupToken = 0x101U;

void call_capture(std::uint32_t cleanup_token,
                  std::uint32_t cleanup_entry) noexcept {
  std::uint32_t caller_frame[3] = {0U, 0U, cleanup_token};
  capture_autodll_exception_context(
      cleanup_entry, static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(caller_frame)), cleanup_token);
}

AutoDllLocalUnwindCaptureEntry capture_entry = &call_capture;

LocalUnwindHandlerEntry* entry_at(
    LocalUnwindHandlerEntry* entries, std::int32_t index) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(entries) +
      static_cast<std::uint32_t>(index) * 0x0CU;
  return reinterpret_cast<LocalUnwindHandlerEntry*>(address);
}

}  // namespace

AutoDllLocalUnwindCaptureEntry&
autodll_local_unwind_capture_dependencies() noexcept {
  return capture_entry;
}

void reset_autodll_local_unwind_capture_dependencies() noexcept {
  capture_entry = &call_capture;
}

#pragma warning(push)
#pragma warning(disable : 4733)
void __cdecl local_unwind2_autodll(
    LocalUnwindRegistration* registration, std::int32_t stop_index) noexcept {
  const auto selected = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(registration));
#if defined(_M_IX86)
  const auto previous = static_cast<std::uint32_t>(__readfsdword(0));
  const auto local_unwind_handler = static_cast<std::uint32_t>(
      autodll_native_address(kAutoDllLocalUnwindHandlerPreferredAddress));
  std::uint32_t exception_registration[4] = {
      previous, local_unwind_handler, kLocalUnwindScope, selected};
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
      autodll_local_unwind_capture_dependencies()(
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
#pragma warning(pop)

}  // namespace caocao::native
