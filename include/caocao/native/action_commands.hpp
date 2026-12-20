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

ActionCommandDependencies& action_command_dependencies() noexcept;
void reset_action_command_dependencies() noexcept;

// Native function 0x0045AA5C. Resolve the unit by identity, require
// configuration type 2, optionally prepare the visual action, dispatch command
// zero through eight to its native setter or score-cap path, then refresh and
// publish the selected action index.
void __cdecl apply_action_command_45aa5c(
    std::uint32_t unit_identity, std::uint8_t command, std::uint8_t value,
    std::int32_t prepare_visual) noexcept;

}  // namespace caocao::native
