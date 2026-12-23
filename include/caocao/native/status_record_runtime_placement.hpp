#pragma once

#include <cstdint>

namespace caocao::native {

using StatusIdentifierLookup = std::uint32_t(__cdecl*)(std::int16_t) noexcept;
using StatusRecordLookup = void*(__cdecl*)(std::uint32_t) noexcept;
using StatusRecordWordRead = std::uint32_t(__fastcall*)(void*) noexcept;
using StatusPathPlacement = std::uint32_t(__cdecl*)(
    std::uint32_t, std::uint32_t, std::uint16_t, std::uint16_t,
    std::uint16_t, std::uint16_t, std::uint32_t, std::uint32_t) noexcept;
using StatusPayloadInitialization =
    std::uint32_t(__cdecl*)(void*, std::uint16_t, std::uint32_t) noexcept;
using StatusRecordWordWrite =
    void(__fastcall*)(void*, std::uint16_t) noexcept;

struct StatusRecordRuntimePlacementDependencies {
  StatusIdentifierLookup find_identifier;
  StatusRecordLookup look_up_record;
  StatusRecordWordRead read_state;
  StatusRecordWordRead read_field_4;
  StatusRecordWordRead read_field_6;
  StatusRecordWordRead read_field_a;
  StatusRecordWordRead read_field_c;
  StatusPathPlacement place_path;
  StatusPayloadInitialization initialize_payload;
  StatusRecordWordWrite write_state;
  StatusRecordWordWrite write_field_2c;
  StatusRecordWordWrite update_payload_marker;
  StatusRecordWordWrite write_first_word;
};

StatusRecordRuntimePlacementDependencies&
status_record_runtime_placement_dependencies() noexcept;
void reset_status_record_runtime_placement_dependencies() noexcept;

// Resolve an existing identifier to one of 128 status records, require state
// four, place the record's 4/6/A/C fields on the map, initialize the payload and
// publish state two. The template selector is zero-extended before its native
// signed comparison, so every word above three becomes zero, including 0x8000
// and 0xFFFF. All failures return exactly 0xFFFF and success returns zero.
std::uint32_t __cdecl place_status_record_at_runtime_location(
    std::int16_t identifier, std::uint16_t destination_x,
    std::uint16_t destination_y, std::uint16_t payload_selector) noexcept;

}  // namespace caocao::native
