#pragma once

#include <cstdint>

namespace caocao::native {

using StatusCursorTimeEntry = std::uint32_t (__cdecl*)() noexcept;
using StatusCursorTimeStoreEntry =
    void (__cdecl*)(std::uint32_t) noexcept;
using StatusCursorCoordinateEntry =
    std::uint16_t (__fastcall*)(const void*, void*) noexcept;
using StatusCursorGateEntry = std::uint32_t (__cdecl*)() noexcept;
using StatusCursorCountEntry = std::uint16_t (__cdecl*)() noexcept;
using StatusCursorRecordEntry =
    void* (__cdecl*)(std::uint16_t) noexcept;
using StatusCursorWordEntry =
    std::uint16_t (__fastcall*)(const void*, void*) noexcept;
using StatusCursorClassifyEntry =
    std::uint32_t (__cdecl*)(std::uint16_t) noexcept;
using StatusCursorCoordinatesEntry = void (__fastcall*)(
    const void*, void*, std::uint16_t*, std::uint16_t*) noexcept;
using StatusCursorLookupEntry =
    std::uint16_t (__cdecl*)(std::int16_t) noexcept;
using StatusCursorReleaseEntry =
    std::uint32_t (__cdecl*)(std::uint16_t) noexcept;
using StatusCursorStoreEntry =
    void (__cdecl*)(std::uint16_t) noexcept;
using StatusCursorSourceStoreEntry =
    void (__cdecl*)(std::uint32_t) noexcept;

struct StatusRecordCursorSelectionDependencies {
  StatusCursorTimeEntry read_time;
  StatusCursorTimeStoreEntry store_time;
  StatusCursorCoordinateEntry read_cursor_x;
  StatusCursorCoordinateEntry read_cursor_y;
  StatusCursorGateEntry scene_gate_is_zero;
  StatusCursorCountEntry read_record_count;
  StatusCursorRecordEntry resolve_selected_record;
  StatusCursorWordEntry read_record_flag;
  StatusCursorWordEntry read_record_status;
  StatusCursorClassifyEntry classify_status;
  StatusCursorCoordinatesEntry read_coordinates;
  StatusCursorLookupEntry lookup_status_record;
  StatusCursorReleaseEntry release_status_source;
  StatusCursorStoreEntry store_cursor_record;
  StatusCursorSourceStoreEntry store_resource_source;
};

StatusRecordCursorSelectionDependencies&
status_record_cursor_selection_dependencies() noexcept;
void reset_status_record_cursor_selection_dependencies() noexcept;

// Select the top-most selected status record whose native 0x30-by-0x40
// rectangle contains the fixed cursor coordinate. The selected-record count is
// read twice and scanned backwards from that word down to one. Records with a
// high status nibble of 0x3000 or the coordinate sentinel pair are skipped.
// Signed 16-bit rectangle comparisons and word-wrapped right/bottom edges are
// intentional. A missing identifier exits without replacing the initial
// sentinel, while a hit publishes the released source and cursor record index.
void __cdecl refresh_status_record_under_cursor() noexcept;

}  // namespace caocao::native
