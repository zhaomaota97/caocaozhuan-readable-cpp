#pragma once

#include <cstdint>

namespace caocao::native {

using OutcomeUnitClassEntry = std::uint8_t(__cdecl*)(const void*) noexcept;
using OutcomeActionCodeEntry = std::uint8_t(__cdecl*)(const std::uint8_t*) noexcept;
using OutcomeActionRangeEntry = std::uint32_t(__cdecl*)(const std::uint8_t*) noexcept;
using OutcomeScoreEntry = std::uint32_t(__fastcall*)(const void*, void*) noexcept;
using OutcomeWeightEntry = std::uint32_t(__cdecl*)(std::uint32_t) noexcept;
using OutcomeMarkerEntry = std::uint32_t(__fastcall*)(void*, void*, std::int32_t) noexcept;
using OutcomeMarkerValueEntry = std::uint8_t(__fastcall*)(void*, void*, std::int32_t) noexcept;
using OutcomeFloorScoreEntry = std::uint8_t(__fastcall*)(const void*, void*) noexcept;
using OutcomeActiveEntry = std::uint32_t(__fastcall*)(const void*, void*) noexcept;
using OutcomeMapOriginEntry = void(__fastcall*)(void*, void*, std::uint8_t, std::uint8_t) noexcept;
using OutcomeCardEntry = void(__cdecl*)(std::uint32_t, std::uint32_t, std::int32_t,
                                        std::int32_t, std::uint32_t, std::uint32_t,
                                        std::uint32_t, std::int32_t) noexcept;
using OutcomeRecordByteEntry = std::uint8_t(__fastcall*)(const void*, void*) noexcept;
using OutcomeDigitEntry = void(__fastcall*)(void*, void*, std::uint32_t, std::int32_t) noexcept;
using OutcomeSecondaryDigitEntry = void(__fastcall*)(void*, void*, std::uint32_t,
                                                     std::int32_t) noexcept;

struct ActionUnitOutcomeDeltaDependencies {
  OutcomeUnitClassEntry unit_class;
  OutcomeActionCodeEntry action_code;
  OutcomeActionRangeEntry action_range;
  OutcomeScoreEntry score_500;
  OutcomeWeightEntry weight;
  OutcomeMarkerEntry marker_present;
  OutcomeMarkerValueEntry marker_value;
  OutcomeScoreEntry score_250;
  OutcomeActiveEntry is_active;
  OutcomeFloorScoreEntry score_with_floor;
  OutcomeMapOriginEntry set_map_origin;
  OutcomeCardEntry draw_card;
  OutcomeRecordByteEntry record_digit;
  OutcomeDigitEntry set_action_digit;
  OutcomeSecondaryDigitEntry set_secondary_digit;
};

ActionUnitOutcomeDeltaDependencies&
action_unit_outcome_delta_dependencies() noexcept;
void reset_action_unit_outcome_delta_dependencies() noexcept;

// Apply the post-action deltas to a class-two unit record. The tile-action
// range seeds the 500-point attack contribution; carried markers 0x12 and
// 0x13 add their divisors; active records also consume markers 0x15..0x17 as
// floored scores. Any nonzero contribution centers the map and draws the unit
// card before publishing dword 0x10/0x14 and the three action digit lanes.
void __fastcall apply_action_unit_outcome_delta(void* unit, void*) noexcept;

}  // namespace caocao::native
