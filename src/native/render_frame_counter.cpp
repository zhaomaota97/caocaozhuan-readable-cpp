#include <caocao/native/render_frame_counter.hpp>

#include <caocao/native/game_globals.hpp>

namespace caocao::native {
namespace {

std::uint8_t lock_count_497a70 = 0;

bool __cdecl default_surface_frame_update(std::int32_t adjust) noexcept {
  return update_surface_frame_counter_47eba5(adjust);
}

SurfaceFrameUpdateEntry surface_frame_update_entry =
    &default_surface_frame_update;

}  // namespace

std::uint8_t render_frame_lock_count_497a70() noexcept {
  return lock_count_497a70;
}

void set_render_frame_lock_count_497a70(std::uint8_t value) noexcept {
  lock_count_497a70 = value;
}

SurfaceFrameUpdateEntry get_surface_frame_update_entry() noexcept {
  return surface_frame_update_entry;
}

void set_surface_frame_update_entry(SurfaceFrameUpdateEntry entry) noexcept {
  surface_frame_update_entry = entry;
}

void retain_render_frame_41e5db() noexcept {
  ++lock_count_497a70;
  (void)surface_frame_update_entry(0);
}

void release_render_frame_41e5f6() noexcept {
  if (lock_count_497a70 == 0U) return;
  (void)surface_frame_update_entry(1);
  --lock_count_497a70;
}

}  // namespace caocao::native
