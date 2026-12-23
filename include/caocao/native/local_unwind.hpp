#pragma once

#include <cstdint>

namespace caocao::native {

using LocalUnwindCleanup = void(__cdecl*)() noexcept;

struct LocalUnwindHandlerEntry {
  std::int32_t next_index;
  std::uint32_t skip_cleanup;
  LocalUnwindCleanup cleanup;
};

static_assert(sizeof(LocalUnwindHandlerEntry) == 0x0C);

struct LocalUnwindRegistration {
  std::uint32_t unknown0;
  std::uint32_t unknown1;
  LocalUnwindHandlerEntry* handlers;
  std::int32_t current_index;
};

using LocalUnwindCaptureEntry = void(__cdecl*)(
    std::uint32_t selected_value, std::uint32_t cleanup_entry) noexcept;

LocalUnwindCaptureEntry& local_unwind_capture_dependencies() noexcept;
void reset_local_unwind_capture_dependencies() noexcept;

// Follow the native local-unwind handler chain until the sentinel or stop
// index. Publish each next index before inspecting its skip flag, pass token
// 0x101 and the cleanup entry to the exception-context capture primitive,
// invoke the parameterless cleanup, and keep the native temporary exception
// registration installed until the loop exits.
void __cdecl local_unwind2(
    LocalUnwindRegistration* registration, std::int32_t stop_index) noexcept;

}  // namespace caocao::native
