#pragma once

#include <cstdint>

namespace caocao::native {

using ActionRangeByteEntry = std::uint8_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using ActionRangeWordEntry = std::uint32_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;

struct ActionRangeDependencies {
  ActionRangeWordEntry action_record_class;
  ActionRangeWordEntry branch_from_unit;
  ActionRangeByteEntry byte_18;
  ActionRangeByteEntry byte_19;
  ActionRangeByteEntry byte_1a;
  ActionRangeByteEntry byte_1b;
  ActionRangeByteEntry byte_1c;
  ActionRangeByteEntry byte_1d;
};

ActionRangeDependencies& action_range_dependencies() noexcept;
void reset_action_range_dependencies() noexcept;

std::uint32_t __fastcall action_class_43b470(
    const void* unit_record, void* unused_edx) noexcept;
std::uint32_t __fastcall range_branch_43ffed(
    const void* unit_record, void* unused_edx) noexcept;
std::uint8_t __cdecl action_target_range_420bbd(
    std::uint8_t action, std::uint32_t target) noexcept;

}  // namespace caocao::native
