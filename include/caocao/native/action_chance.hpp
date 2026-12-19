#pragma once

#include <cstdint>

namespace caocao::native {

using ActionChanceClassEntry = std::uint32_t(__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using ActionChanceCoordinateEntry = std::uintptr_t(__cdecl*)(
    const void* unit_record) noexcept;
using ActionChanceTileEntry = std::uint8_t(__cdecl*)(
    const std::uint8_t* coordinates) noexcept;

struct ActionChanceDependencies {
  ActionChanceClassEntry unit_class;
  ActionChanceCoordinateEntry coordinates;
  ActionChanceTileEntry tile_action_code;
  const std::uint8_t* class_table;
};

ActionChanceDependencies& action_chance_dependencies() noexcept;
void reset_action_chance_dependencies() noexcept;

// Native function 0x0043F84D. Reads the class once as a gate, then again for
// table selection, and maps the selected table byte 0xFF to zero.
std::uint32_t __fastcall unit_chance_stat_43f84d(
    const void* unit_record, void* unused_edx) noexcept;

}  // namespace caocao::native
