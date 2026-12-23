#include <caocao/native/startup_runtime_helpers.hpp>

#include <caocao/native/character_glyph.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/runtime_primitives.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kDirectoryCapacity = 0x100U;
constexpr std::uint32_t kMaskedDrawEnableAddress = 0x0048ECF4U;

std::uint32_t __stdcall system_get_current_directory(
    std::uint32_t capacity, char* buffer) noexcept {
  return ::GetCurrentDirectoryA(capacity, buffer);
}

std::uint32_t __cdecl native_abort() noexcept {
  return abort_main_runtime();
}

std::uint32_t __cdecl native_terminate() noexcept {
  return abort_crt_runtime();
}

std::uint32_t __cdecl read_fixed_global_u32(
    const void* address) noexcept {
  if (reinterpret_cast<std::uintptr_t>(address) ==
      kMaskedDrawEnableAddress) {
    return character_glyph_masked_draw_enabled();
  }
  return field_u32_add_available_actions(address);
}

constexpr StartupRuntimeHelperDependencies kDefaultDependencies = {
    &system_get_current_directory,
    &draw_surface_masked_bitmap,
    &read_fixed_global_u32,
    &native_abort,
    &native_terminate,
};

StartupRuntimeHelperDependencies dependencies = kDefaultDependencies;

}  // namespace

StartupRuntimeHelperDependencies&
startup_runtime_helper_dependencies() noexcept {
  return dependencies;
}

void reset_startup_runtime_helper_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl current_drive_from_directory() noexcept {
  char directory[kDirectoryCapacity];
  auto& hooks = startup_runtime_helper_dependencies();
  (void)hooks.get_current_directory(kDirectoryCapacity, directory);
  const auto first = static_cast<std::uint32_t>(
      static_cast<std::uint8_t>(directory[0]) | 0x20U);
  return first - 0x60U;
}

void __stdcall guarded_masked_draw(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* mask) noexcept {
  auto& hooks = startup_runtime_helper_dependencies();
  const auto* const enable =
      reinterpret_cast<const void*>(kMaskedDrawEnableAddress);
  if (hooks.read_global_u32(enable) == 0U) return;
  hooks.draw_masked_bitmap(x, y, width, height, mask);
}

std::uint32_t __cdecl dispatch_exception_or_abort(
    const void* const* exception_pointer) noexcept {
  const auto* const record =
      static_cast<const std::uint32_t*>(*exception_pointer);
  if (record[0] == 0xE06D7363U) {
    (void)startup_runtime_helper_dependencies().abort();
  }
  return 0U;
}

std::uint32_t __cdecl abort_via_run() noexcept {
  return startup_runtime_helper_dependencies().terminate();
}

}  // namespace caocao::native
