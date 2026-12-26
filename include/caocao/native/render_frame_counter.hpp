#pragma once

#include <cstdint>

namespace caocao::native {

using SurfaceFrameUpdateEntry = bool (__cdecl*)(std::int32_t adjust) noexcept;

std::uint8_t render_frame_lock_count() noexcept;
void set_render_frame_lock_count(std::uint8_t value) noexcept;
// Redirect the mapped-image counter to isolated storage in differential
// fixtures. Zero restores the original native address.
void set_render_frame_lock_storage_for_testing(
    std::uintptr_t storage) noexcept;
SurfaceFrameUpdateEntry get_surface_frame_update_entry() noexcept;
void set_surface_frame_update_entry(SurfaceFrameUpdateEntry entry) noexcept;

// Increment the byte frame-lock counter before
// issuing the non-decrementing renderer update.
void retain_render_frame() noexcept;

// Issue the decrementing renderer update when the
// frame-lock counter is nonzero, then decrement the byte counter.
void release_render_frame() noexcept;

}  // namespace caocao::native
