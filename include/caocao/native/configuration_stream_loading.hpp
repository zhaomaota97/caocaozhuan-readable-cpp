#pragma once

#include <cstdint>

namespace caocao::native {

using ConfigurationStreamReader = std::uint32_t(__fastcall*)(
    void* stream, void* unused_edx, std::uint32_t selector) noexcept;
using ConfigurationStreamAverageLevel = std::uint8_t(__cdecl*)() noexcept;
using ConfigurationStreamRecordPredicate = std::uint32_t(__cdecl*)(
    std::uintptr_t record) noexcept;
using ConfigurationStreamNoArgPredicate = std::uint32_t(__cdecl*)() noexcept;
using ConfigurationStreamRecordBand = std::uint8_t(__cdecl*)(
    std::uintptr_t record) noexcept;
using ConfigurationStreamRecordEntry = std::uintptr_t(__cdecl*)(
    std::uint32_t identity) noexcept;
using ConfigurationStreamMessage = void(__cdecl*)(
    std::uint32_t mode, std::uintptr_t text, std::uint32_t value) noexcept;
using ConfigurationStreamAdjustRecord = std::uint8_t(__cdecl*)(
    std::uint32_t identity) noexcept;
using ConfigurationStreamInsertRequest = std::uint8_t(__cdecl*)(
    std::uint8_t identity, std::uint8_t selection_x,
    std::uint8_t selection_y) noexcept;
using ConfigurationStreamCommitItem = void(__cdecl*)(
    std::uint32_t identity, std::uint8_t amount, std::uint32_t show_item,
    std::uint32_t target_identity, std::uint32_t play_secondary) noexcept;
using ConfigurationStreamRecordByte = std::uint8_t(__cdecl*)(
    std::uintptr_t record) noexcept;
using ConfigurationStreamWriteBlock = void(__cdecl*)(
    std::uint32_t selector, std::uint8_t value) noexcept;
using ConfigurationStreamActionLevelByte = std::uint8_t(__cdecl*)(
    std::uintptr_t record) noexcept;
using ConfigurationStreamRenderTransition = void(__cdecl*)(
    std::uint32_t reward, const std::uint8_t* slots,
    std::int32_t alternate_path) noexcept;
using ConfigurationStreamSetTransition = void(__cdecl*)(
    std::uint32_t reward) noexcept;

struct ConfigurationStreamLoadingDependencies {
  ConfigurationStreamReader read_packed;
  ConfigurationStreamAverageLevel average_record_level;
  ConfigurationStreamRecordPredicate record_is_available;
  ConfigurationStreamRecordPredicate record_uses_early_value;
  ConfigurationStreamNoArgPredicate editor_mode_is_three;
  ConfigurationStreamRecordEntry record_entry;
  ConfigurationStreamMessage show_unit_message;
  ConfigurationStreamRecordBand record_state_band;
  ConfigurationStreamAdjustRecord adjust_record;
  ConfigurationStreamInsertRequest insert_request;
  ConfigurationStreamCommitItem commit_item;
  ConfigurationStreamRecordByte record_byte_18;
  ConfigurationStreamWriteBlock write_configuration_block;
  ConfigurationStreamActionLevelByte action_level_byte;
  ConfigurationStreamRenderTransition render_transition;
  ConfigurationStreamSetTransition set_transition;
};

ConfigurationStreamLoadingDependencies&
configuration_stream_loading_dependencies() noexcept;
void reset_configuration_stream_loading_dependencies() noexcept;

// Configure one requested unit from selectors 0x17, 0x49, 0x26 and 2. Low-word
// sentinels return five in native read order. Identities 0xFFFF and 0x68 or
// above return zero. The selected statistical band chooses the action amount,
// then either the editor item path or the normal transition/edit path commits
// it. A set record tail writes the corresponding configuration byte.
std::uint32_t __cdecl configure_single_unit_from_stream(void* stream) noexcept;

// Configure a three-unit group from selector 4 followed by alternating 0x17 and
// 0x49 selectors and one 0x26 selector. Selector four uses its full-dword
// sentinel. Identity words 0xFFFF become byte 0xFF and are skipped in the action
// loop; selector-0x49 words 0xFFFF become zero. The first action-record level
// byte seeds the transition reward, and the second chooses each available
// unit's statistical amount before the native commit and configuration writes.
std::uint32_t __cdecl configure_unit_group_from_stream(void* stream) noexcept;

}  // namespace caocao::native
