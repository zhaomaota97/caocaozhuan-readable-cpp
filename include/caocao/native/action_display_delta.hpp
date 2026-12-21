#pragma once

#include <cstdint>

namespace caocao::native {

using ActionDisplayRecordEntry = const void* (__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using ActionDisplayByteEntry = std::uint8_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionDisplayLimitEntry = std::uint32_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;

struct ActionDisplayDeltaDependencies {
  ActionDisplayRecordEntry select_action_record;
  ActionDisplayByteEntry item_condition_409540;
  ActionDisplayByteEntry item_value_41dd70;
  ActionDisplayLimitEntry limit_500_40721b;
  ActionDisplayLimitEntry limit_250_40724a;
};

ActionDisplayDeltaDependencies& action_display_delta_dependencies() noexcept;
void reset_action_display_delta_dependencies() noexcept;

// Native function 0x0043C42E. Resolve item entry 0x004A1140 + index * 0x19,
// read its condition byte at +0x11 and value at +0x15, then clamp the value to
// the size left below the object's attack or spirit maximum. Conditions 0x3F
// and 0x40 use the 500 and 250 action limits respectively; all other item
// conditions return the unclamped value. Every subtraction and comparison is
// 32-bit unsigned.
std::uint32_t __fastcall action_display_delta_43c42e(
    const void* object, void* unused_edx, std::uint32_t item_index) noexcept;

}  // namespace caocao::native
