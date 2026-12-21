#pragma once

#include <cstdint>

namespace caocao::native {

using SuspendNoArgEntry = void(__cdecl*)() noexcept;
using SuspendFixedEntry = void(__fastcall*)(void* object, void* unused_edx) noexcept;
using SuspendGetEntry = std::uint32_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using SuspendSetEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t value) noexcept;
using SuspendResumeEntry = std::uint32_t(__cdecl*)() noexcept;
using SuspendDirectResumeEntry = std::int32_t(__fastcall*)(
    void* state, void* unused_edx) noexcept;
using SuspendCdEntry = std::uint32_t(__fastcall*)(
    void* holder, void* unused_edx) noexcept;

struct SuspendResumeDependencies {
  SuspendNoArgEntry pause_mci;
  SuspendFixedEntry pause_cd;
  SuspendFixedEntry stop_direct_sound;
  SuspendGetEntry get_field_14;
  SuspendSetEntry set_field_14;
  SuspendGetEntry get_field_18;
  SuspendSetEntry set_field_18;
  SuspendGetEntry get_field_1c;
  SuspendSetEntry set_field_1c;
  SuspendGetEntry get_field_20;
  SuspendSetEntry set_field_20;
  SuspendDirectResumeEntry resume_direct_sound;
  SuspendCdEntry resume_cd;
  SuspendResumeEntry resume_mci;
};

SuspendResumeDependencies& suspend_resume_dependencies() noexcept;
void reset_suspend_resume_dependencies() noexcept;

// Native function 0x0047BD26. Pause MCI, CD and direct sound, then preserve the
// fixed 0x004B4250 object fields 0x14 and 0x18 through their native accessors.
void __cdecl suspend_audio_and_preserve_layout_47bd26() noexcept;

// Native function 0x0047BD9D. Preserve fixed object fields 0x1C and 0x20, then
// resume direct sound, CD and MCI audio in that exact native order.
void __cdecl resume_audio_and_preserve_layout_47bd9d() noexcept;

}  // namespace caocao::native
