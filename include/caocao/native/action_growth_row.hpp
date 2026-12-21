#pragma once

#include <cstdint>

namespace caocao::native {

using ActionGrowthRowIndexedByteEntry = std::uint8_t(__fastcall*)(
    const void* class_row, void* unused_edx, std::int32_t index) noexcept;
using ActionGrowthRowSubtractEntry = std::uint8_t(__cdecl*)(
    std::uint32_t value, std::uint32_t amount) noexcept;

struct ActionGrowthRowDependencies {
  ActionGrowthRowIndexedByteEntry indexed_byte;
  ActionGrowthRowSubtractEntry subtract;
};

ActionGrowthRowDependencies& action_growth_row_dependencies() noexcept;
void reset_action_growth_row_dependencies() noexcept;

// Native function 0x00407FE7. Select the first unlocked class-row slot in the
// low or middle band and write the progress-derived three-byte growth lane.
// The optional decrement rewrites the group and tier before the row scan.
void __fastcall prepare_action_growth_row_407fe7(
    void* action_record, void* unused_edx, std::uint32_t selector,
    std::int32_t decrement) noexcept;

void __fastcall prepare_action_growth_row_407fe7_with_dependencies(
    void* action_record, void* unused_edx, std::uint32_t selector,
    std::int32_t decrement,
    const ActionGrowthRowDependencies& dependencies) noexcept;

}  // namespace caocao::native
