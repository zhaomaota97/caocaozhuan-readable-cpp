#include <caocao/native/window_resource_setup.hpp>

#include <caocao/native/main_window_creation.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/window_class_registration.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

struct WindowLayout {
  std::int32_t x;
  std::int32_t y;
  std::int32_t width;
  std::int32_t height;
};

constexpr std::array<const char*, kRegisteredWindowCount> kWindowClasses = {
    "SoldierFace", "SoldierChar", "SmallMap",     "Weather",
    "Effect",      "Influence",    "ButaiSlct",   "GoButaiSlct",
    "NamePut",     "Practice",     "MgcEffect",   "MgcInfluence",
    "PracMesBox",  "TokugiEff",    "TokugiInf",   "SoldierFace",
    "Effect",      "HexMapName",   "HexTurnName", "HexTurnName",
    "HexTurnName",
};

constexpr std::array<WindowLayout, kRegisteredWindowCount> kWindowLayouts = {
    WindowLayout{0, 0, 0x40, 0x50},
    WindowLayout{0, 0, 0x30, 0x30},
    WindowLayout{0, 0, 0x120, 0xF0},
    WindowLayout{0, 0, 0xD8, 0x32},
    WindowLayout{0, 0, 0x40, 0x40},
    WindowLayout{0, 0, 0x40, 0x40},
    WindowLayout{0, 0, 0x190, 0x128},
    WindowLayout{0, 0, 0x190, 0x80},
    WindowLayout{0, 0, 0x70, 0x14},
    WindowLayout{0, 0, 0x120, 0x90},
    WindowLayout{0, 0, 0x40, 0x40},
    WindowLayout{0, 0, 0x40, 0x40},
    WindowLayout{0, 0, 0x120, 0x70},
    WindowLayout{0, 0, 0x40, 0x40},
    WindowLayout{0, 0, 0x40, 0x40},
    WindowLayout{0, 0, 0x40, 0x50},
    WindowLayout{0, 0, 0x40, 0x40},
    WindowLayout{0x20, 0x22, 0xA0, 0x11},
    WindowLayout{0xF0, 0x22, 0xB0, 0x11},
    WindowLayout{0, 0, 0x1B4, 0x64},
    WindowLayout{0, 0, 0x1, 0x1},
};

// Original GBK bytes at 0x0048E520: "battlefield minimap".
constexpr char kSmallMapTitle[] = "\xD5\xBD\xB3\xA1\xCB\xF5\xD0\xA1\xCD\xBC";
constexpr std::uint32_t kChildWindowStyle = 0x54000000U;
constexpr std::uint32_t kSmallMapStyle = 0x80C80000U;
constexpr std::int32_t kUseDefault = static_cast<std::int32_t>(0x80000000U);
constexpr std::uintptr_t kNativeWindowTable = 0x004B5FD0U;

void* __stdcall system_create_window(
    std::uint32_t extended_style, const char* class_name,
    const char* window_name, std::uint32_t style, std::int32_t x,
    std::int32_t y, std::int32_t width, std::int32_t height,
    void* parent, void* menu, void* instance, void* parameter) noexcept {
  return ::CreateWindowExA(
      extended_style, class_name, window_name, style, x, y, width, height,
      static_cast<HWND>(parent), static_cast<HMENU>(menu),
      static_cast<HINSTANCE>(instance), parameter);
}

std::int32_t __stdcall system_client_to_screen(
    void* window, WindowResourcePoint* point) noexcept {
  POINT native_point{point->x, point->y};
  const auto result = ::ClientToScreen(static_cast<HWND>(window), &native_point);
  point->x = native_point.x;
  point->y = native_point.y;
  return result;
}

constexpr WindowResourceSetupDependencies kDefaultDependencies = {
    {
        &register_soldier_face_class,
        &register_soldier_char_class,
        &register_small_map_class,
        &register_weather_class,
        &register_effect_class,
        &register_influence_class,
        &register_unit_select_class,
        &register_name_input_class,
        &register_practice_class,
        &register_magic_effect_class,
        &register_magic_influence_class,
        &register_practice_message_class,
        &register_skill_effect_class,
        &register_skill_influence_class,
        &register_enemy_unit_select_class,
        &register_hex_map_name_class,
        &register_hex_turn_name_class,
    },
    &system_create_window,
    &system_client_to_screen,
    &register_renderer_surface,
    &select_surface_draw_base,
};

WindowResourceSetupDependencies dependencies = kDefaultDependencies;
WindowResourceSetupState state = {};

std::int32_t wrapping_add(std::int32_t left, std::int32_t right) noexcept {
  return static_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) + static_cast<std::uint32_t>(right));
}

std::int32_t wrapping_negate(std::int32_t value) noexcept {
  return static_cast<std::int32_t>(0U - static_cast<std::uint32_t>(value));
}

}  // namespace

WindowResourceSetupDependencies&
window_resource_setup_dependencies() noexcept {
  return dependencies;
}

void reset_window_resource_setup_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

WindowResourceSetupState& window_resource_setup_state() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<WindowResourceSetupState*>(
        kNativeWindowTable);
  }
  return state;
}

void reset_window_resource_setup_state() noexcept {
  window_resource_setup_state() = {};
}

std::uint32_t __cdecl initialize_window_resources(void* instance) noexcept {
  auto& hooks = dependencies;
  for (const auto register_class : hooks.register_classes) {
    if (register_class(instance) == 0U) return 0U;
  }

  auto* const main_window = application_main_window();
  const auto maximum_width = application_maximum_width();
  const auto maximum_height = application_maximum_height();
  for (std::size_t index = 0; index < kRegisteredWindowCount; ++index) {
    WindowResourcePoint point{kWindowLayouts[index].x, kWindowLayouts[index].y};
    (void)hooks.client_to_screen(main_window, &point);

    const bool is_small_map = index == 2U;
    void* const window = hooks.create_window(
        0U, kWindowClasses[index], is_small_map ? kSmallMapTitle : nullptr,
        is_small_map ? kSmallMapStyle : kChildWindowStyle,
        wrapping_negate(maximum_width),
        wrapping_add(point.y, maximum_height), kUseDefault,
        kUseDefault, main_window, nullptr, instance, nullptr);
    window_resource_setup_state().windows[index] = window;
    if (window == nullptr) {
      hooks.select_surface(0);
      return 0U;
    }
    (void)hooks.register_surface(
        window, kWindowLayouts[index].width, kWindowLayouts[index].height, 0U);
  }

  hooks.select_surface(0);
  return 1U;
}

}  // namespace caocao::native
