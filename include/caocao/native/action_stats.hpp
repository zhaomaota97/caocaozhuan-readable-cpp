#pragma once

#include <cstdint>

namespace caocao::native {

using ActionStatRecordSelectEntry = const void*(__cdecl*)(
    std::uint32_t action_index) noexcept;
using ActionValueScoreEntry = std::uint32_t(__cdecl*)(
    const void* record, void* unused_edx) noexcept;
using ActionValueConditionEntry = std::uint8_t(__cdecl*)(
    const void* entry, void* unused_edx) noexcept;
using ActionValueRandomEntry = std::uint32_t(__cdecl*)(
    std::uint32_t limit) noexcept;

struct ActionStatDependencies {
  ActionStatRecordSelectEntry unit_action_record;
};

struct ActionValueDependencies {
  ActionValueScoreEntry attack_stat;
  ActionValueScoreEntry quality_stat;
  ActionValueScoreEntry score_limit_500;
  ActionValueScoreEntry score_limit_250;
  ActionValueConditionEntry condition_byte;
  ActionValueRandomEntry random_modulo;
};

ActionStatDependencies& action_stat_dependencies() noexcept;
void reset_action_stat_dependencies() noexcept;

ActionValueDependencies& action_value_dependencies() noexcept;
void reset_action_value_dependencies() noexcept;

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

// Native function 0x0043C548. Calculate the displayed action value for the
// receiver's selected action record, including the class-specific random
// bonus and the target-score ceiling selected by the final argument.
std::uint32_t __fastcall action_value_43c548(
    void* unit_record, void*, std::uint8_t action_code,
    std::uint32_t unit_index, std::int32_t final_adjustment) noexcept;

}  // namespace caocao::native
