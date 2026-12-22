#pragma once

#include <cstdint>

namespace caocao::native {

using SelectionCommitLookupEntry = std::uint8_t* (__cdecl*)(
    std::uint32_t identity) noexcept;
using SelectionCommitRecordTestEntry = bool (__cdecl*)(
    std::uint32_t identity) noexcept;
using SelectionCommitBitsEntry = void (__fastcall*)(
    void* record, void* unused_edx, std::uint32_t bits) noexcept;
using SelectionCommitModeEntry = std::uint8_t (__cdecl*)(
    std::uint32_t selector) noexcept;
using SelectionCommitStoreModeEntry = void (__fastcall*)(
    void* record, void* unused_edx, std::uint32_t value) noexcept;
using SelectionCommitCopyEntry = std::uint32_t (__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t first_identity,
    std::uint32_t second_identity) noexcept;
using SelectionCommitPositionEntry = std::uint32_t (__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t identity,
    std::uint32_t x, std::uint32_t y) noexcept;

struct ActionUnitSelectionCommitDependencies {
  SelectionCommitLookupEntry find_unit;
  SelectionCommitRecordTestEntry record_clear;
  SelectionCommitBitsEntry clear_bits;
  SelectionCommitModeEntry mode_value;
  SelectionCommitStoreModeEntry store_mode;
  SelectionCommitCopyEntry copy_configuration;
  SelectionCommitPositionEntry configure_position;
};

ActionUnitSelectionCommitDependencies&
action_unit_selection_commit_dependencies() noexcept;
void reset_action_unit_selection_commit_dependencies() noexcept;

// Native function 0x00459D8B. Resolve one unit and selector, require the action
// record to be clear, then store the selector's table byte at record +0x0E.
// Selectors 3/5 copy another unit's configuration; selectors 4/6 apply a byte
// coordinate pair. Every accepted selector returns one.
std::uint32_t __fastcall commit_action_unit_selection(
    void* receiver, void* unused_edx, std::uint32_t identity,
    std::uint32_t selector, std::uint32_t configuration_identity,
    std::uint32_t x, std::uint32_t y) noexcept;

}  // namespace caocao::native
