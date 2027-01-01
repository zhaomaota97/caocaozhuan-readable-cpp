#include <caocao/native/action_window_procedures.hpp>

#include <caocao/native/action_panel_message.hpp>
#include <caocao/native/action_terrain_panel.hpp>
#include <caocao/native/action_unit_panel.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/window_paint_forwarders.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kSelectedRecordIndex = 0x004B7504U;
constexpr std::uintptr_t kRecordIndexTable = 0x004B6CF0U;
constexpr std::uintptr_t kRecords = 0x004A1B68U;
constexpr std::uintptr_t kTerrainCompanion = 0x004B5FD4U;
constexpr std::uintptr_t kUnitCompanion = 0x004B6010U;
constexpr std::uintptr_t kMainWindow = 0x004B6A68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;

void* resolved_fixed_window(void* stored, std::uintptr_t address) noexcept {
  if (stored != reinterpret_cast<void*>(address)) return stored;
  std::uintptr_t value = 0U;
  std::memcpy(&value, reinterpret_cast<const void*>(address), sizeof(value));
  return reinterpret_cast<void*>(value);
}

void* fixed_action_panel_object() noexcept {
  std::size_t byte_count = 0;
  return differential_global_object_default_refresh_fixed_object(byte_count);
}

void __fastcall default_refresh_terrain(
    void* record, void* unused_edx, void* window) noexcept {
  refresh_action_terrain_panel(record, unused_edx, window);
}

void __fastcall default_refresh_unit(
    void* record, void* unused_edx, void* window) noexcept {
  refresh_action_unit_panel(record, unused_edx, window);
}

int __stdcall system_show_window(void* window, int command) noexcept {
  return ::ShowWindow(static_cast<HWND>(window), command);
}

void* __stdcall system_set_parent(void* child, void* parent) noexcept {
  return ::SetParent(static_cast<HWND>(child), static_cast<HWND>(parent));
}

void __cdecl default_draw_border(
    void* device_context, void* window, std::int32_t mode,
    std::int32_t* rectangle) noexcept {
  draw_window_border_default(
      device_context, window, mode, rectangle);
}

void __cdecl default_draw_styled_border(
    void* device_context, void* window, std::int32_t mode,
    std::int32_t* rectangle) noexcept {
  draw_window_styled_border_default(
      device_context, window, mode, rectangle);
}

std::uint32_t __fastcall default_dispatch_action_panel(
    void* object, void* unused_edx, void* window, std::uint32_t message,
    std::uintptr_t wparam, std::uintptr_t lparam) noexcept {
  return dispatch_action_panel_message(
      object, unused_edx, window, message, wparam, lparam);
}

ActionWindowProcedureState current_state = {
    reinterpret_cast<std::uint32_t*>(kSelectedRecordIndex),
    reinterpret_cast<std::uint32_t*>(kRecordIndexTable),
    reinterpret_cast<std::uint8_t*>(kRecords),
    reinterpret_cast<void*>(kTerrainCompanion),
    reinterpret_cast<void*>(kUnitCompanion),
    reinterpret_cast<void*>(kMainWindow),
    nullptr,
};

ActionWindowProcedureDependencies current_dependencies = {
    &default_refresh_terrain,
    &default_refresh_unit,
    &system_show_window,
    &system_set_parent,
    &default_draw_border,
    &default_draw_styled_border,
    &default_dispatch_action_panel,
};

void* selected_record(const ActionWindowProcedureState& state) noexcept {
  const auto selected = *state.selected_record_index;
  const auto index = state.record_index_table[selected];
  return state.records + index * kActionRecordStride;
}

void __cdecl paint_default_border(
    const ActionWindowProcedureDependencies& hooks,
    std::uintptr_t wparam, std::uintptr_t lparam) noexcept {
  hooks.draw_default_border(
      reinterpret_cast<void*>(wparam), reinterpret_cast<void*>(lparam),
      1, nullptr);
}

void __cdecl paint_styled_border(
    const ActionWindowProcedureDependencies& hooks,
    std::uintptr_t wparam, std::uintptr_t lparam) noexcept {
  hooks.draw_styled_border(
      reinterpret_cast<void*>(wparam), reinterpret_cast<void*>(lparam),
      1, nullptr);
}

}  // namespace

ActionWindowProcedureState& action_window_procedure_state() noexcept {
  return current_state;
}

ActionWindowProcedureDependencies&
action_window_procedure_dependencies() noexcept {
  return current_dependencies;
}

void reset_action_window_procedure_state() noexcept {
  current_state = {
      reinterpret_cast<std::uint32_t*>(kSelectedRecordIndex),
      reinterpret_cast<std::uint32_t*>(kRecordIndexTable),
      reinterpret_cast<std::uint8_t*>(kRecords),
      reinterpret_cast<void*>(kTerrainCompanion),
      reinterpret_cast<void*>(kUnitCompanion),
      reinterpret_cast<void*>(kMainWindow),
      nullptr,
  };
}

void reset_action_window_procedure_dependencies() noexcept {
  current_dependencies = {
      &default_refresh_terrain,
      &default_refresh_unit,
      &system_show_window,
      &system_set_parent,
      &default_draw_border,
      &default_draw_styled_border,
      &default_dispatch_action_panel,
  };
}

std::uint32_t __stdcall refresh_action_terrain_window(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept {
  auto& hooks = current_dependencies;
  auto& state = current_state;
  switch (message) {
    case 0x110U:
      hooks.refresh_terrain(selected_record(state), nullptr, window);
      break;
    case 2U:
      (void)hooks.show_window(
          resolved_fixed_window(state.terrain_companion, kTerrainCompanion), 0);
      (void)hooks.show_window(
          resolved_fixed_window(state.unit_companion, kUnitCompanion), 0);
      (void)hooks.set_parent(
          resolved_fixed_window(state.terrain_companion, kTerrainCompanion),
          resolved_fixed_window(state.main_window, kMainWindow));
      (void)hooks.set_parent(
          resolved_fixed_window(state.unit_companion, kUnitCompanion),
          resolved_fixed_window(state.main_window, kMainWindow));
      break;
    case 0x136U:
      paint_default_border(hooks, wparam, lparam);
      break;
    case 0x138U:
      paint_styled_border(hooks, wparam, lparam);
      break;
    default:
      break;
  }
  return 0;
}

std::uint32_t __stdcall refresh_action_unit_window(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept {
  auto& hooks = current_dependencies;
  auto& state = current_state;
  switch (message) {
    case 0x110U:
      hooks.refresh_unit(selected_record(state), nullptr, window);
      return 1;
    case 0x136U:
      paint_default_border(hooks, wparam, lparam);
      return 1;
    case 0x138U:
      paint_styled_border(hooks, wparam, lparam);
      return 1;
    default:
      return 0;
  }
}

std::uint32_t __stdcall dispatch_action_panel_dialog(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept {
  auto& hooks = current_dependencies;
  auto& state = current_state;
  void* const action_panel = state.action_panel != nullptr
      ? state.action_panel : fixed_action_panel_object();
  if (message == 0x110U) {
    return hooks.dispatch_action_panel(
        action_panel, nullptr, window, message, wparam, 0x521U);
  }
  return hooks.dispatch_action_panel(
      action_panel, nullptr, window, message, wparam, lparam);
}

}  // namespace caocao::native
