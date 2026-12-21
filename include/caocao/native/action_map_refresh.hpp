#pragma once

#include <cstdint>

namespace caocao::native {

using ActionMapStateEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionMapCameraEntry = std::uint32_t(__fastcall*)(
    const void* camera, void* unused_edx) noexcept;
using ActionMapRenderEntry = void(__fastcall*)(
    void* camera, void* unused_edx, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height) noexcept;

struct ActionMapRefreshDependencies {
  ActionMapStateEntry record_state;
  ActionMapCameraEntry camera_x;
  ActionMapCameraEntry camera_y;
  ActionMapRenderEntry render_region;
};

ActionMapRefreshDependencies& action_map_refresh_dependencies() noexcept;
void reset_action_map_refresh_dependencies() noexcept;

// Native function 0x0043FCC9. For record state two, subtract the signed
// camera pixel quotient from bytes +6/+7 and render a one-cell map region.
void __fastcall refresh_action_map_43fcc9(
    const void* record, void* unused_edx) noexcept;

}  // namespace caocao::native
