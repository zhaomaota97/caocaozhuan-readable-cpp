#pragma once

#include <cstdint>

namespace caocao::native {

using CallSettingFrameCallback = std::uint32_t(__cdecl*)() noexcept;

// Recover MSVC __CallSettingFrame@12 at 0x00482720. The callback receives no
// arguments and executes with EBP addressing the callback frame at
// frame_object + 0x0C. Its full EAX result is returned. Before and after the
// callback, the selected language value, current EAX accumulator and callback
// frame are published to the native exception-context block. Language value
// 0x100 is changed to 2 only for the second publication.
std::uint32_t __stdcall call_setting_frame_recovered(
    void* callback, void* frame_object, std::int32_t call_type) noexcept;

}  // namespace caocao::native
