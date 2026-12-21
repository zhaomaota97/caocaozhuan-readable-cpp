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
  MapCursorValueEntry select_cursor_42b81b;
  MapCursorStoreEntry store_state_453e81;
  MapCursorValueEntry start_delay_42c4cb;
  MapCursorQueryEntry interaction_code_42c56b;
  MapCursorTimingEntry timing_ready_42f7f0;
  MapCursorRefreshEntry refresh_cursor_453ea8;
  MapCursorIncrementEntry increment_record_05_406730;
  MapCursorRefreshEntry refresh_map_453b13;
};

MapCursorScrollDependencies& map_cursor_scroll_dependencies() noexcept;
void reset_map_cursor_scroll_dependencies() noexcept;

// Native function 0x00455CB2. Select cursor ten and mark the map active, then
// poll four-tick delays until interaction ends. Each ready deadline toggles
// cursors ten/eleven, refreshes the cursor and map, advances the fixed record
// byte modulo eight, and starts another delay. Finish by clearing map activity
// and selecting cursor zero.
void __fastcall scroll_map_cursor_455cb2(
    void* object, void* unused_edx) noexcept;

}  // namespace caocao::native
