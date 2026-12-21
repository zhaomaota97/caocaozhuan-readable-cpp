#include <caocao/native/action_window_procedures.hpp>

#include <caocao/native/action_panel_message.hpp>
#include <caocao/native/action_terrain_panel.hpp>
#include <caocao/native/action_unit_panel.hpp>
#include <caocao/native/window_paint_forwarders.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kSelectedRecordIndex4b7504 = 0x004B7504U;
constexpr std::uintptr_t kRecordIndexTable4b6cf0 = 0x004B6CF0U;
constexpr std::uintptr_t kRecords4a1b68 = 0x004A1B68U;
constexpr std::uintptr_t kTerrainCompanion4b5fd4 = 0x004B5FD4U;
constexpr std::uintptr_t kUnitCompanion4b6010 = 0x004B6010U;
constexpr std::uintptr_t kMainWindow4b6a68 = 0x004B6A68U;
constexpr std::uintptr_t kActionPanel4b6c78 = 0x004B6C78U;
constexpr std::uint32_t kActionRecordStride = 0x48U;

void __fastcall default_refresh_terrain(
    void* record, void* unused_edx, void* window) noexcept {
  refresh_action_terrain_panel_477b62(record, unused_edx, window);
}

void __fastcall default_refresh_unit(
    void* record, void* unused_edx, void* window) noexcept {
  refresh_action_unit_panel_4783c1(record, unused_edx, window);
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
  draw_window_border_default_47128b(
      device_context, window, mode, rectangle);
}

void __cdecl default_draw_styled_border(
    void* device_context, void* window, std::int32_t mode,
    std::int32_t* rectangle) noexcept {
  draw_window_styled_border_default_47158b(
      device_context, window, mode, rectangle);
}

std::uint32_t __fastcall default_dispatch_action_panel(
    void* object, void* unused_edx, void* window, std::uint32_t message,
    std::uintptr_t wparam, std::uintptr_t lparam) noexcept {
  return dispatch_action_panel_message_464a97(
      object, unused_edx, window, message, wparam, lparam);
}

ActionWindowProcedureState current_state = {
    reinterpret_cast<std::uint32_t*>(kSelectedRecordIndex4b7504),
    reinterpret_cast<std::uint32_t*>(kRecordIndexTable4b6cf0),
    reinterpret_cast<std::uint8_t*>(kRecords4a1b68),
    reinterpret_cast<void*>(kTerrainCompanion4b5fd4),
    reinterpret_cast<void*>(kUnitCompanion4b6010),
    reinterpret_cast<void*>(kMainWindow4b6a68),
    reinterpret_cast<void*>(kActionPanel4b6c78),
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
      reinterpret_cast<std::uint32_t*>(kSelectedRecordIndex4b7504),
      reinterpret_cast<std::uint32_t*>(kRecordIndexTable4b6cf0),
      reinterpret_cast<std::uint8_t*>(kRecords4a1b68),
      reinterpret_cast<void*>(kTerrainCompanion4b5fd4),
      reinterpret_cast<void*>(kUnitCompanion4b6010),
      reinterpret_cast<void*>(kMainWindow4b6a68),
      reinterpret_cast<void*>(kActionPanel4b6c78),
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

std::uint32_t __stdcall refresh_action_terrain_window_4782e6(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept {
  auto& hooks = current_dependencies;
  auto& state = current_state;
  switch (message) {
    case 0x110U:
      hooks.refresh_terrain(selected_record(state), nullptr, window);
      break;
    case 2U:
      (void)hooks.show_window(state.terrain_companion, 0);
      (void)hooks.show_window(state.unit_companion, 0);
      (void)hooks.set_parent(state.terrain_companion, state.main_window);
      (void)hooks.set_parent(state.unit_companion, state.main_window);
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

std::uint32_t __stdcall refresh_action_unit_window_478553(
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

std::uint32_t __stdcall dispatch_action_panel_dialog_478641(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept {
  auto& hooks = current_dependencies;
  auto& state = current_state;
  if (message == 0x110U) {
    return hooks.dispatch_action_panel(
        state.action_panel, nullptr, window, message, wparam, 0x521U);
  }
  return hooks.dispatch_action_panel(
      state.action_panel, nullptr, window, message, wparam, lparam);
}

}  // namespace caocao::native
