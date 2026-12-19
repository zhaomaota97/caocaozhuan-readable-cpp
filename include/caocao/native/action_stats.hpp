#pragma once

#include <cstdint>

namespace caocao::native {

using ActionStatRecordSelectEntry = const void*(__cdecl*)(
    std::uint32_t action_index) noexcept;

struct ActionStatDependencies {
  ActionStatRecordSelectEntry unit_action_record;
};

ActionStatDependencies& action_stat_dependencies() noexcept;
void reset_action_stat_dependencies() noexcept;

// Native functions 0x00407126, 0x00407157, 0x00407188, 0x004071B9 and
// 0x004071EA. Each adds one class score to a record byte with the native
// signed saturating limit and returns the resulting EAX value.
std::uint32_t __fastcall action_stat_407126(
    const void* record, void* unused_edx) noexcept;
std::uint32_t __fastcall action_stat_407157(
    const void* record, void* unused_edx) noexcept;
std::uint32_t __fastcall action_stat_407188(
    const void* record, void* unused_edx) noexcept;
std::uint32_t __fastcall action_stat_4071b9(
    const void* record, void* unused_edx) noexcept;
std::uint32_t __fastcall action_stat_4071ea(
    const void* record, void* unused_edx) noexcept;

// Native functions 0x0043F4FE, 0x0043F595, 0x0043F5E3, 0x0043F631 and
// 0x0043F67F. Select the unit action record, score the matching class byte,
// apply the quality-band adjustment and clamp the result to 400.
std::uint32_t __fastcall unit_stat_43f4fe(
    const void* unit_record, void* unused_edx) noexcept;
std::uint32_t __fastcall unit_stat_43f595(
    const void* unit_record, void* unused_edx) noexcept;
std::uint32_t __fastcall unit_stat_43f5e3(
    const void* unit_record, void* unused_edx) noexcept;
std::uint32_t __fastcall unit_stat_43f631(
    const void* unit_record, void* unused_edx) noexcept;
std::uint32_t __fastcall unit_stat_43f67f(
    const void* unit_record, void* unused_edx) noexcept;

}  // namespace caocao::native
