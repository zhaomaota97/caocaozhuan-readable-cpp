#pragma once

#include <cstdint>

namespace caocao::native {

// Shared storage for the native campaign-transition globals at 0x004B2C08,
// 0x004B2C0C, 0x004B2C10, 0x004B2C14, 0x004B2C18 and 0x004B2C04. The native
// transition pages and follow-up branches are one state machine and must not
// keep private copies of these values.
std::uint16_t& campaign_transition_coordinate() noexcept;
std::uint32_t& campaign_transition_object_main_slot_1() noexcept;
std::uint32_t& campaign_transition_object_main_slot_2() noexcept;
std::uint32_t& campaign_transition_record() noexcept;
std::uint8_t& campaign_transition_flag() noexcept;
std::uint32_t& campaign_transition_value() noexcept;

void reset_campaign_transition_state() noexcept;

}  // namespace caocao::native
