#pragma once

#include <cstdint>

namespace caocao::native {

using MapCursorValueEntry = void(__cdecl*)(std::int32_t value) noexcept;
using MapCursorStoreEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t value) noexcept;
using MapCursorQueryEntry = std::uint32_t(__cdecl*)() noexcept;
using MapCursorTimingEntry = std::uint32_t(__fastcall*)(
    const void* timing, void* unused_edx) noexcept;
using MapCursorRefreshEntry = void(__fastcall*)(
    void* object, void* unused_edx) noexcept;
using MapCursorIncrementEntry = void(__fastcall*)(
    std::uint8_t* record) noexcept;

struct MapCursorScrollDependencies {
  MapCursorValueEntry select_cursor;
  MapCursorStoreEntry store_state;
  MapCursorValueEntry start_delay;
  MapCursorQueryEntry interaction_code_select_map_interaction;
  MapCursorTimingEntry timing_ready;
  MapCursorRefreshEntry refresh_cursor;
  MapCursorIncrementEntry increment_record_05;
  MapCursorRefreshEntry refresh_map_select_unit_action;
};

MapCursorScrollDependencies& map_cursor_scroll_dependencies() noexcept;
void reset_map_cursor_scroll_dependencies() noexcept;

// Native function 0x00455CB2. Select cursor ten and mark the map active, then
// poll four-tick delays until interaction ends. Each ready deadline toggles
// cursors ten/eleven, refreshes the cursor and map, advances the fixed record
// byte modulo eight, and starts another delay. Finish by clearing map activity
// and selecting cursor zero.
void __fastcall scroll_map_cursor(
    void* object, void* unused_edx) noexcept;

}  // namespace caocao::native
