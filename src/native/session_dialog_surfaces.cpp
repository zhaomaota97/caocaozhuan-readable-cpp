#include <caocao/native/session_dialog_surfaces.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <cstddef>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::array<std::uintptr_t, 3> kWindows = {{
    0x004b5fe8U, 0x004b5fecU, 0x004b600cU}};
constexpr std::array<std::int32_t, 3> kSurfaces = {{7, 8, 0x10}};
constexpr std::uintptr_t kGameWindow = 0x004b6a68U;
constexpr std::uintptr_t kMapObject = 0x004b4250U;

void* resolved_fixed_window(void* stored, std::uintptr_t address) noexcept {
  if (stored != reinterpret_cast<void*>(address)) return stored;
  std::uintptr_t value = 0U;
  std::memcpy(&value, reinterpret_cast<const void*>(address), sizeof(value));
  return reinterpret_cast<void*>(value);
}

std::int32_t __stdcall default_show_window(
    void* window, std::int32_t command) noexcept {
  return ::ShowWindow(static_cast<HWND>(window), command);
}

void* __stdcall default_set_parent(
    void* child, void* parent) noexcept {
  return ::SetParent(static_cast<HWND>(child), static_cast<HWND>(parent));
}

void __cdecl default_select_surface(std::int32_t surface) noexcept {
  select_surface_draw_base(surface);
}

void __cdecl default_refresh_surface_rectangle() noexcept {
  refresh_surface_rectangle();
}

void __cdecl default_configure_primary_surface(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  configure_selected_primary_surface(state, color, tail_color);
}

void __cdecl default_calculate_surface_clip(
    std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height) noexcept {
  calculate_selected_surface_clip(x, y, width, height);
}

std::uint32_t __fastcall default_read_width(
    const void* object, void*) noexcept {
  return field_u32_default_width(object);
}

std::uint32_t __fastcall default_read_height(
    const void* object, void*) noexcept {
  return field_u32_default_height(object);
}

const SessionDialogSurfaceDependencies kDefaultDependencies = {
    &default_show_window,
    &default_set_parent,
    &default_select_surface,
    &default_refresh_surface_rectangle,
    &default_configure_primary_surface,
    &default_calculate_surface_clip,
    &default_read_width,
    &default_read_height,
    kWindows.data(),
    kSurfaces.data(),
    reinterpret_cast<void*>(kGameWindow),
    reinterpret_cast<const void*>(kMapObject),
};

SessionDialogSurfaceDependencies dependencies = kDefaultDependencies;

std::int32_t signed_value(std::uint32_t value) noexcept {
  std::int32_t result = 0;
  std::memcpy(&result, &value, sizeof(result));
  return result;
}

std::uint32_t wrapping_add(std::uint32_t left,
                           std::uint32_t right) noexcept {
  return left + right;
}

std::int32_t round_up_grid(std::uint32_t value,
                           std::uint32_t bias) noexcept {
  const auto biased = signed_value(wrapping_add(value, bias));
  const auto quotient = biased / 0x30;
  return signed_value(static_cast<std::uint32_t>(quotient) * 0x30U);
}

}  // namespace

SessionDialogSurfaceDependencies&
session_dialog_surface_dependencies() noexcept {
  return dependencies;
}

void reset_session_dialog_surface_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl restore_session_dialog_surfaces() noexcept {
  for (std::size_t index = 0; index < kWindows.size(); ++index) {
    void* const window = resolved_fixed_window(
        reinterpret_cast<void*>(dependencies.windows[index]),
        kWindows[index]);
    void* const game_window = resolved_fixed_window(
        dependencies.game_window, kGameWindow);
    (void)dependencies.show_window(window, 0);
    dependencies.select_surface(dependencies.surfaces[index]);
    dependencies.refresh_surface_rectangle();
    dependencies.configure_primary_surface(0U, 0x1fU, 0U);
    dependencies.select_surface(0);
    (void)dependencies.set_parent(window, game_window);
  }

  const auto height = wrapping_add(
      static_cast<std::uint32_t>(
          round_up_grid(dependencies.read_height(
                            dependencies.map_object, nullptr), 7U)),
      0x28U);
  const auto width = round_up_grid(
      dependencies.read_width(dependencies.map_object, nullptr), 0x2fU);
  dependencies.calculate_surface_clip(
      0, 0x28, width, signed_value(height));
}

}  // namespace caocao::native
