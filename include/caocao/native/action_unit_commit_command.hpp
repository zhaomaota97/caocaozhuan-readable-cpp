#pragma once

#include <cstdint>

namespace caocao::native {

using ActionUnitCommitSelectorEntry = std::uint32_t(__fastcall*)(
    void* command, void* unused_edx, std::uint32_t selector) noexcept;
using ActionUnitCommitModeEntry = std::uint32_t(__cdecl*)() noexcept;
using ActionUnitCommitSingleEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t identity,
    std::uint32_t selector, std::uint32_t configuration_identity,
    std::uint32_t x, std::uint32_t y) noexcept;
using ActionUnitCommitRegionEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t x_start,
    std::uint32_t y_start, std::uint32_t x_end,
    std::uint32_t y_end, std::uint32_t state_selector,
    std::uint32_t commit_selector,
    std::uint32_t configuration_identity, std::uint32_t x,
    std::uint32_t y) noexcept;

struct ActionUnitCommitCommandDependencies {
  ActionUnitCommitSelectorEntry read_selector;
  ActionUnitCommitModeEntry mode_is_three;
  ActionUnitCommitSingleEntry commit_single;
  ActionUnitCommitRegionEntry commit_region;
};

ActionUnitCommitCommandDependencies&
action_unit_commit_command_dependencies() noexcept;
void reset_action_unit_commit_command_dependencies() noexcept;

// Read selectors 0x2C, 2, four selector-four dwords, 3, 7, 2 and two more
// selector-four dwords in native order. Return five at the first word or dword
// sentinel. Normalize a 0xFFFF mode selector to zero. Outside mode three return
// one without committing. A zero mode selector commits the first identity with
// the selector-seven byte and the byte x/y payload; a nonzero selector commits
// the byte-coordinate rectangle through the fixed receiver. Completed paths
// return one.
std::uint32_t __cdecl dispatch_action_unit_commit_command(
    void* command) noexcept;

}  // namespace caocao::native
