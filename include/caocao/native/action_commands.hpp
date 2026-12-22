#pragma once

#include <cstdint>

namespace caocao::native {

using ActionCommandPrepareEntry = void(__cdecl*)(
    std::uint8_t unit_index, std::uint8_t command,
    std::uint8_t value) noexcept;
using ActionCommandRefreshEntry = void(__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using ActionCommandPostEntry = void(__cdecl*)(
    std::uint32_t action_index) noexcept;

struct ActionCommandDependencies {
  ActionCommandPrepareEntry prepare;
  ActionCommandRefreshEntry refresh;
  ActionCommandPostEntry post_update;
};

using ActionCommandAreaOccupantEntry = std::uint8_t(__cdecl*)(
    const std::uint8_t* coordinates) noexcept;
using ActionCommandAreaApplyEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t unit_identity,
    std::uint8_t command, std::uint8_t value,
    std::int32_t prepare_visual) noexcept;

struct ActionCommandAreaDependencies {
  ActionCommandAreaOccupantEntry occupant;
  ActionCommandAreaApplyEntry apply;
};

ActionCommandDependencies& action_command_dependencies() noexcept;
void reset_action_command_dependencies() noexcept;

ActionCommandAreaDependencies& action_command_area_dependencies() noexcept;
void reset_action_command_area_dependencies() noexcept;

// Native function 0x0045AA5C. Resolve the unit by identity, require
// configuration type 2, optionally prepare the visual action, dispatch command
// zero through eight to its native setter or score-cap path, then refresh and
// publish the selected action index.
void __fastcall apply_action_command_45aa5c(
    void* receiver, void* unused_edx, std::uint32_t unit_identity,
    std::uint8_t command, std::uint8_t value,
    std::int32_t prepare_visual) noexcept;

// Native function 0x0045ADE5. Visit a byte-coordinate rectangle with X varying
// fastest, resolve each occupied configured unit, compare its action state with
// the requested group, and apply the command to every match.
void __fastcall scan_action_command_area_45ade5(
    void* receiver, void* unused_edx, std::uint8_t x_begin,
    std::uint8_t y_begin, std::uint8_t x_end, std::uint8_t y_end,
    std::uint8_t action_group, std::uint8_t command,
    std::uint8_t value) noexcept;

}  // namespace caocao::native
