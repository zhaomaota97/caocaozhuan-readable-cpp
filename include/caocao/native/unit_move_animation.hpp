#pragma once

#include <cstdint>

namespace caocao::native {

using UnitMoveAnimationIdentityEntry = std::uint32_t(__fastcall*)(
    const void*, void*) noexcept;
using UnitMoveAnimationClassEntry = std::uint8_t(__fastcall*)(
    const void*, void*) noexcept;

struct UnitMoveAnimationDependencies {
  UnitMoveAnimationIdentityEntry unit_identity;
  UnitMoveAnimationClassEntry unit_class;
};

UnitMoveAnimationDependencies& unit_move_animation_dependencies() noexcept;
void reset_unit_move_animation_dependencies() noexcept;

// Native function 0x004573C1. Select the animated movement path for special
// identities 0xA2..0xA9 or unit classes 0x31/0x32; all other units move directly.
std::uint32_t __cdecl requires_animated_unit_move(
    const void* unit_record) noexcept;

}  // namespace caocao::native
