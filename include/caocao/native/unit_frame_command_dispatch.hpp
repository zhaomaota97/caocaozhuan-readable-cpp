#pragma once

#include <cstdint>

namespace caocao::native {

using UnitFrameCommandSelectorEntry = std::uint32_t(__fastcall*)(
    void* command_stream, void* unused_edx, std::uint32_t selector) noexcept;
using UnitFrameCommandShowEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t identity,
    std::uint32_t x, std::int32_t y) noexcept;
using UnitFrameCommandMoveEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t identity,
    std::int32_t target_x, std::int32_t target_y) noexcept;

struct UnitFrameCommandDependencies {
  UnitFrameCommandSelectorEntry select_value;
  UnitFrameCommandShowEntry show_frame;
  UnitFrameCommandMoveEntry move_frame;
};

UnitFrameCommandDependencies& unit_frame_command_dependencies() noexcept;
void reset_unit_frame_command_dependencies() noexcept;

// Native function 0x00417143. Parse identity selector 2 then X and Y selector
// 4 words; reject low-word 0x8000 and identities at or above 0x200, otherwise
// show the corresponding frame through the fixed 0x004B2B98 container.
std::uint32_t __cdecl show_selected_unit_frame(
    void* command_stream) noexcept;

// Native function 0x004171FF. Parse identity selector 2 then target X and Y
// selector 4 words; reject low-word 0x8000 and identities at or above 0x200,
// otherwise move the corresponding frame through the fixed container.
std::uint32_t __cdecl move_selected_unit_frame(
    void* command_stream) noexcept;

}  // namespace caocao::native
