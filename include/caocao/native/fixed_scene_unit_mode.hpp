#pragma once

#include <cstdint>

namespace caocao::native {

using FixedSceneUnitQueryEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t identity) noexcept;
using FixedSceneUnitSetEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t value) noexcept;
using FixedSceneAreaModeEntry = std::uint8_t(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t mode,
    std::uint32_t second, std::uint32_t third, std::uint32_t fourth,
    std::uint32_t maximum_x, std::uint32_t maximum_y) noexcept;

struct FixedSceneUnitModeDependencies {
  FixedSceneUnitQueryEntry query_unit_identity_44f7d0;
  FixedSceneUnitSetEntry set_mode_five_44f840;
  FixedSceneUnitQueryEntry query_secondary_identity_44f860;
  FixedSceneUnitSetEntry set_mode_six_44f880;
  FixedSceneAreaModeEntry evaluate_area_mode_44c8e6;
};

FixedSceneUnitModeDependencies&
fixed_scene_unit_mode_dependencies() noexcept;
void reset_fixed_scene_unit_mode_dependencies() noexcept;

// Native function 0x0044C658. Unless receiver byte +1 is nonzero, scan unit
// records 0x23 through 0x73 inclusive for configuration type 3 or 4. For each
// candidate, query fixed scene identity word 0x00492F90+0x3D04 through
// 0x0044F7D0 using the untouched 32-bit unit identity. A hit stores one through
// 0x0044F840. Absence evaluates area mode five; only a zero result stores one.
std::uint32_t __fastcall evaluate_fixed_scene_unit_mode_44c658(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x0044C74D. Unless receiver byte +1 is nonzero, scan records
// 0..0x23 inclusive for type 3/4 and query fixed scene word 0x00492F90+0x3D08;
// a hit stores one through 0x0044F880. With no hit, a zero record-zero identity
// stores one only when records 0..0x0F contain no type 1/2 unit. A nonzero
// record-zero identity instead evaluates area mode zero; only a zero result
// stores one.
std::uint32_t __fastcall evaluate_fixed_scene_secondary_mode_44c74d(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
