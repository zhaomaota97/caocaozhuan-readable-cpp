#pragma once

#include <cstdint>

namespace caocao::native {

using ActionWindowRefreshEntry = void (__fastcall*)(
    void* record, void* unused_edx, void* window) noexcept;
using ActionWindowShowEntry = int (__stdcall*)(void* window, int command) noexcept;
using ActionWindowSetParentEntry = void* (__stdcall*)(
    void* child, void* parent) noexcept;
using ActionWindowDrawEntry = void (__cdecl*)(
    void* device_context, void* window, std::int32_t mode,
    std::int32_t* rectangle) noexcept;
using ActionWindowDispatchEntry = std::uint32_t (__fastcall*)(
    void* object, void* unused_edx, void* window, std::uint32_t message,
    std::uintptr_t wparam, std::uintptr_t lparam) noexcept;

struct ActionWindowProcedureState {
  std::uint32_t* selected_record_index;
  std::uint32_t* record_index_table;
  std::uint8_t* records;
  void* terrain_companion;
  void* unit_companion;
  void* main_window;
  void* action_panel;
};

struct ActionWindowProcedureDependencies {
  ActionWindowRefreshEntry refresh_terrain;
  ActionWindowRefreshEntry refresh_unit;
  ActionWindowShowEntry show_window;
  ActionWindowSetParentEntry set_parent;
  ActionWindowDrawEntry draw_default_border;
  ActionWindowDrawEntry draw_styled_border;
  ActionWindowDispatchEntry dispatch_action_panel;
};

ActionWindowProcedureState& action_window_procedure_state() noexcept;
ActionWindowProcedureDependencies&
action_window_procedure_dependencies() noexcept;
void reset_action_window_procedure_state() noexcept;
void reset_action_window_procedure_dependencies() noexcept;

// Native function 0x004782E6. Terrain-panel dialog procedure.
std::uint32_t __stdcall refresh_action_terrain_window_4782e6(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept;

// Native function 0x00478553. Unit-panel dialog procedure.
std::uint32_t __stdcall refresh_action_unit_window_478553(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept;

// Native function 0x00478641. Action-panel child dialog procedure.
std::uint32_t __stdcall dispatch_action_panel_dialog_478641(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept;

}  // namespace caocao::native
