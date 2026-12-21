#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/win32_image_wrappers.hpp>

namespace caocao::native {

using RuntimeWorldResetEntry = void(__cdecl*)() noexcept;

struct RuntimeWorldResetDependencies {
  LoadCursorEntry load_cursor_4863b0;
  SetCursorEntry set_cursor_486294;
  RuntimeWorldResetEntry reset_map_grid_state_4297ca;
  RuntimeWorldResetEntry generate_triangle_table_427b5c;
  RuntimeWorldResetEntry load_map_resource_428857;
  RuntimeWorldResetEntry clear_initialization_globals_4297a8;
  RuntimeWorldResetEntry finish_status_transition_42a054;
};

RuntimeWorldResetDependencies& runtime_world_reset_dependencies() noexcept;
void reset_runtime_world_reset_dependencies() noexcept;

// Native function 0x00429FF6. Save the cursor, load cursor resource 0x7F02,
// clear the action mask and status selection globals, rebuild the map and
// status state through the five native stages, then restore the saved cursor.
void __cdecl reset_runtime_world_429ff6() noexcept;

}  // namespace caocao::native
