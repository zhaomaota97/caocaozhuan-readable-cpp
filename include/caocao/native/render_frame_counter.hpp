#pragma once

#include <cstdint>

namespace caocao::native {

using SurfaceFrameUpdateEntry = bool (__cdecl*)(std::int32_t adjust) noexcept;

std::uint8_t render_frame_lock_count_497a70() noexcept;
void set_render_frame_lock_count_497a70(std::uint8_t value) noexcept;
SurfaceFrameUpdateEntry get_surface_frame_update_entry() noexcept;
void set_surface_frame_update_entry(SurfaceFrameUpdateEntry entry) noexcept;

// Native function 0x0041E5DB. Increment the byte frame-lock counter before
// issuing the non-decrementing renderer update.
void retain_render_frame_41e5db() noexcept;

// Native function 0x0041E5F6. Issue the decrementing renderer update when the
// frame-lock counter is nonzero, then decrement the byte counter.
void release_render_frame_41e5f6() noexcept;

}  // namespace caocao::native
