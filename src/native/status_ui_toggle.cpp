#include <caocao/native/status_ui_toggle.hpp>

#include <caocao/native/game_globals.hpp>
#include <caocao/native/menu_state.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kStatusObject4b3d08 = 0x004B3D08U;
constexpr std::uintptr_t kStateObject4b5f80 = 0x004B5F80U;

std::uint32_t __fastcall default_read(const void* object, void*) noexcept {
  return field_u32_default_read(object);
}

void __cdecl default_set_border(
    std::uint32_t enabled, std::uint32_t) noexcept {
  set_game_window_border(static_cast<std::int32_t>(enabled));
}

void __cdecl default_set_menu(std::uint32_t value) noexcept {
  enable_game_menu(value);
}

void __fastcall default_store(void* object, void*, std::uint32_t value) noexcept {
  store_u32_default_store_slot_1(object, value);
}

constexpr StatusUiToggleDependencies kDefaultDependencies = {
    &default_read,
    &default_set_border,
    &default_set_menu,
    &default_store,
};

StatusUiToggleDependencies dependencies = kDefaultDependencies;

}  // namespace

StatusUiToggleDependencies& status_ui_toggle_dependencies() noexcept {
  return dependencies;
}

void reset_status_ui_toggle_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl toggle_status_ui(std::uint32_t enabled) noexcept {
  auto& access = status_ui_toggle_dependencies();
  auto* const status_source =
      reinterpret_cast<const void*>(kStatusObject4b3d08);
  auto* const state_store = reinterpret_cast<void*>(kStateObject4b5f80);
  if (enabled != 0U) {
    auto value = access.read_toggle_status_ui(status_source, nullptr);
    access.set_border(value, 0U);
    value = access.read_toggle_status_ui(status_source, nullptr);
    access.set_menu(value);
    value = access.read_toggle_status_ui(status_source, nullptr);
    access.store_toggle_status_ui(state_store, nullptr, value);
    return;
  }

  access.set_border(0U, 0U);
  access.set_menu(0U);
  access.store_toggle_status_ui(state_store, nullptr, 0U);
}

}  // namespace caocao::native
