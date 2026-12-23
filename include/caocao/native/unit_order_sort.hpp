#pragma once

#include <cstdint>

namespace caocao::native {

using UnitOrderInitializeEntry = std::uintptr_t (__fastcall*)(
    const void*, void*) noexcept;
using UnitOrderCopyEntry = std::uint8_t* (__fastcall*)(
    void*, void*, const std::uint8_t*) noexcept;
using UnitOrderPositionEntry = std::uint8_t* (__fastcall*)(void*, void*) noexcept;

struct UnitOrderSortDependencies {
  UnitOrderInitializeEntry initialize_coordinate;
  UnitOrderCopyEntry copy_coordinate;
  UnitOrderPositionEntry record_position;
};

UnitOrderSortDependencies& unit_order_sort_dependencies() noexcept;
void reset_unit_order_sort_dependencies() noexcept;

// Stable-sort paired unit indices beginning at receiver +0x0D by the two-byte
// position at unit-record +0x06. Receiver +0x0C precedes the first sorted slot
// and is never compared or swapped. The slot after the final pair is 0xFF.
// Rows sort by Y then X in ascending order. Equal coordinates keep their
// incoming order. Every swap also exchanges bytes at +0x254/+0x255, dwords at
// +0x80 + index*4 and dwords at +0x2D4 + index*4.
void __fastcall sort_unit_order_by_position(
    void* receiver, void* unused_edx) noexcept;
void __fastcall sort_unit_order_by_position_with_hooks(
    void* receiver, void* unused_edx,
    const UnitOrderSortDependencies& hooks) noexcept;

}  // namespace caocao::native
