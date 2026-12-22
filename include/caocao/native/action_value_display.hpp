#pragma once

#include <cstdint>

namespace caocao::native {

using ActionValueSaturatingSumEntry = std::uint32_t(__cdecl*)(
    std::uint32_t first, std::uint32_t second,
    std::uint32_t limit) noexcept;
using ActionValueRecordWordEntry = std::uint16_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionValueIndexedByteEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx, std::int32_t index) noexcept;
using ActionValueTierEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx, std::uint32_t index) noexcept;
using ActionValueIncrementEntry = void(__fastcall*)(
    void* record, void* unused_edx, std::uint8_t field,
    std::int32_t amount) noexcept;
using ActionValueAddProgressEntry = std::uint8_t(__fastcall*)(
    void* record, void* unused_edx, std::uint8_t amount,
    std::int32_t rebuild) noexcept;
using ActionValueModeEntry = bool(__cdecl*)() noexcept;
using ActionValueProgressEventEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t value,
    std::uint32_t event, std::uint32_t first,
    std::uint32_t second) noexcept;
using ActionValueSoundEntry = void(__fastcall*)(
    void* state, std::int32_t sound, std::int32_t restart) noexcept;
using ActionValueTitleFourEntry = std::uint32_t(__cdecl*)(
    std::uint32_t mode, const void* text, const void* format_argument,
    std::uint32_t value) noexcept;
using ActionValueTitleThreeEntry = std::uint32_t(__cdecl*)(
    std::uint32_t mode, const void* text,
    const void* format_argument) noexcept;
using ActionValueSelfEntry = void*(__fastcall*)(
    void* record, void* unused_edx) noexcept;
using ActionValueTripleEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx, std::uint32_t index) noexcept;
using ActionValueTripleStoreEntry = void(__fastcall*)(
    void* record, void* unused_edx, std::uint32_t index,
    std::uint32_t value) noexcept;
using ActionValueRecordByteEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionValueActiveEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionValueActionEntry = void(__cdecl*)(std::uint32_t action) noexcept;
using ActionValueRenderEntry = void(__cdecl*)(
    std::uint32_t value, std::uint32_t mode) noexcept;
using ActionValueDrawEntry = void(__cdecl*)(
    std::uint32_t unit, std::uint32_t mode,
    std::int32_t attack, std::int32_t movement,
    std::uint32_t secondary, std::uint32_t first,
    std::uint32_t second, std::int32_t delayed) noexcept;

struct ActionValueDisplayDependencies {
  ActionValueSaturatingSumEntry saturating_sum_action_value_display_dependencies;
  ActionValueRecordWordEntry record_word;
  ActionValueIndexedByteEntry indexed_byte_action_growth_accumulator_dependencies;
  ActionValueTierEntry tier;
  ActionValueIncrementEntry increment_action_value_display_dependencies;
  ActionValueAddProgressEntry add_progress;
  ActionValueModeEntry mode_three;
  ActionValueProgressEventEntry progress_event;
  ActionValueSoundEntry sound_render_campaign_transition_third_page;
  ActionValueTitleFourEntry title_action_four;
  ActionValueTitleThreeEntry title_action_three;
  ActionValueIndexedByteEntry indexed_byte_action_value_display_dependencies;
  ActionValueSelfEntry self;
  ActionValueTripleEntry triple_action_value_display_dependencies_slot_1;
  ActionValueTripleEntry triple_action_value_display_dependencies_slot_2;
  ActionValueTripleStoreEntry store_triple_action_value_display_dependencies;
  ActionValueTripleStoreEntry store_triple_set_action_secondary_digit_4082d6_with_dependencies;
  ActionValueTripleEntry indexed_byte_2e;
  ActionValueRecordByteEntry record_byte_2d;
  ActionValueActiveEntry active;
  ActionValueActionEntry action;
  ActionValueRenderEntry render_action_value_display_dependencies;
  ActionValueDrawEntry draw_action_panel_secondary_dependencies;
};

ActionValueDisplayDependencies& action_value_display_dependencies() noexcept;
void reset_action_value_display_dependencies() noexcept;

// Native function 0x00406E17. Add a signed amount to one of the six
// record-backed statistic fields and clamp it with the field-specific native
// limits 0xFF, 500 and 250.
void __fastcall increment_action_value(
    void* record, void* unused_edx, std::uint8_t field,
    std::int32_t amount) noexcept;

// Native function 0x004073B8. Grow seven statistic lanes from the selected
// unit table row, cap the displayed total at 50, and optionally rebuild the
// item rows and issue the fixed progress/event/sound sequence.
std::uint8_t __fastcall add_action_progress(
    void* record, void* unused_edx, std::uint8_t amount,
    std::int32_t rebuild) noexcept;

// Native function 0x00408950. Store a capped digit byte and refresh the
// selected record word through 0x00479A01.
void __fastcall set_action_digit(
    void* record, void* unused_edx, std::uint32_t value,
    std::int32_t refresh) noexcept;

// Native function 0x004082D6. Carry hundred-valued units into consecutive
// triples, saturate the final triple or digit at the native lane limit, and
// invoke the fixed render callback for every carry step.
void __fastcall set_action_secondary_digit(
    void* record, void* unused_edx, std::uint32_t mode,
    std::int32_t value) noexcept;

// Native function 0x00405C6C. Refresh the primary action-value draw and its
// two digit lanes from the receiver fields at +0x428 and +0x42C.
void __fastcall refresh_action_value_display(
    void* receiver, void* unused_edx) noexcept;

void __fastcall increment_action_value_406e17_with_dependencies(
    void* record, void* unused_edx, std::uint8_t field,
    std::int32_t amount,
    const ActionValueDisplayDependencies& dependencies) noexcept;
std::uint8_t __fastcall add_action_progress_4073b8_with_dependencies(
    void* record, void* unused_edx, std::uint8_t amount,
    std::int32_t rebuild,
    const ActionValueDisplayDependencies& dependencies) noexcept;
void __fastcall set_action_digit_408950_with_dependencies(
    void* record, void* unused_edx, std::uint32_t value,
    std::int32_t refresh,
    const ActionValueDisplayDependencies& dependencies) noexcept;
void __fastcall set_action_secondary_digit_4082d6_with_dependencies(
    void* record, void* unused_edx, std::uint32_t mode,
    std::int32_t value,
    const ActionValueDisplayDependencies& dependencies) noexcept;
void __fastcall refresh_action_value_display_405c6c_with_dependencies(
    void* receiver, void* unused_edx,
    const ActionValueDisplayDependencies& dependencies) noexcept;

}  // namespace caocao::native
