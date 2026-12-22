#pragma once

#include <cstdint>

namespace caocao::native {

using ActionDeltaDisplayTripleEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx, std::uint32_t index) noexcept;
using ActionDeltaDisplayValidationEntry = std::uint32_t(__cdecl*)(
    const void* source, std::uint8_t action) noexcept;
using ActionDeltaDisplayBandEntry = std::uint32_t(__fastcall*)(
    const void* entry, void* unused_edx) noexcept;
using ActionDeltaDisplayByteEntry = std::uint8_t(__fastcall*)(
    const void* source, void* unused_edx) noexcept;
using ActionDeltaDisplayValueEntry = std::uint32_t(__cdecl*)(
    std::int32_t action, std::uint8_t unit,
    std::uint32_t class_code) noexcept;
using ActionDeltaDisplayStatEntry = std::uint32_t(__fastcall*)(
    const void* source, void* unused_edx) noexcept;
using ActionDeltaDisplayFormatEntry = char*(__fastcall*)(
    const void* receiver, void* unused_edx, char* output,
    std::int32_t difference) noexcept;
using ActionDeltaDisplayGetItemEntry = void*(__stdcall*)(
    void* dialog, std::int32_t control) noexcept;
using ActionDeltaDisplaySyncIntEntry = std::int32_t(__cdecl*)(
    void* dialog, std::int32_t control, std::uint32_t value,
    std::int32_t signed_value) noexcept;
using ActionDeltaDisplaySyncTextEntry = std::int32_t(__cdecl*)(
    void* window, const std::uint8_t* text) noexcept;
using ActionDeltaSelectionResolveEntry = const std::uint8_t*(__fastcall*)(
    void* receiver, void* unused_edx, std::int32_t index) noexcept;
using ActionDeltaSelectionDisplayEntry = std::uint32_t(__fastcall*)(
    void* controller, void* unused_edx, const std::uint8_t* record) noexcept;

struct ActionDeltaDisplayDependencies {
  ActionDeltaDisplayTripleEntry triple_first_4065f0;
  ActionDeltaDisplayTripleEntry triple_second_4095e0;
  ActionDeltaDisplayValidationEntry validate_407907;
  ActionDeltaDisplayBandEntry band_40c6ea;
  ActionDeltaDisplayByteEntry byte_2c_4065d0;
  ActionDeltaDisplayValueEntry value_461e1b;
  ActionDeltaDisplayStatEntry stat_495_40721b;
  ActionDeltaDisplayStatEntry stat_496_40724a;
  ActionDeltaDisplayStatEntry stat_49b_407126;
  ActionDeltaDisplayStatEntry stat_49d_407188;
  ActionDeltaDisplayStatEntry stat_49c_407157;
  ActionDeltaDisplayStatEntry stat_487_4071b9;
  ActionDeltaDisplayStatEntry stat_49e_4071ea;
  ActionDeltaDisplayStatEntry stat_49f_40727b;
  ActionDeltaDisplayFormatEntry format_4693cd;
  ActionDeltaDisplayGetItemEntry get_dialog_item;
  ActionDeltaDisplaySyncIntEntry sync_int_468e1a;
  ActionDeltaDisplaySyncTextEntry sync_text_468e67;
};

struct ActionDeltaSelectionDependencies {
  ActionDeltaSelectionResolveEntry resolve_selected_record;
  ActionDeltaSelectionDisplayEntry display_delta;
};

ActionDeltaDisplayDependencies&
action_delta_display_dependencies() noexcept;
void reset_action_delta_display_dependencies() noexcept;
ActionDeltaSelectionDependencies&
action_delta_selection_dependencies() noexcept;
void reset_action_delta_selection_dependencies() noexcept;

// Native function 0x00468EBE. Resolve the current and candidate action/unit
// pair, calculate all eight class differences, synchronize the nine numeric
// fields, then format and synchronize the eight explanation fields.
std::uint32_t __fastcall display_action_record_delta_468ebe(
    void* receiver, void* unused_edx,
    const std::uint8_t* record) noexcept;

// Native function 0x004683EF. A negative index displays the fixed
// FF/00/00/01/00/00/00/00 record; otherwise resolve the selected record and
// display its deltas through the receiver's +0x50 controller.
void __fastcall display_selected_action_record_delta(
    void* receiver, void* unused_edx, std::int32_t index) noexcept;

}  // namespace caocao::native
