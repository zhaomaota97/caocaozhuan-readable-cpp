#pragma once

#include <cstdint>

namespace caocao::native {

using ActionTileBonusTileEntry = std::uint8_t(__cdecl*)(
    const std::uint8_t* coordinates) noexcept;
using ActionTileBonusChanceEntry = std::uint32_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;

struct ActionTileBonusDependencies {
  ActionTileBonusTileEntry tile_code;
  ActionTileBonusChanceEntry chance_stat;
};

ActionTileBonusDependencies& action_tile_bonus_dependencies() noexcept;
void reset_action_tile_bonus_dependencies() noexcept;

// Native function 0x0043A4BF. Award eight for map action codes 0x12 through
// 0x16; otherwise read the chance stat twice only when its first byte exceeds
// ten and return the second byte minus ten.
std::int32_t __fastcall action_tile_bonus_43a4bf(
    const void* object, void* unused_edx,
    const std::uint8_t* coordinates) noexcept;

}  // namespace caocao::native
