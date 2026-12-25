#include <caocao/native/render_frame_counter.hpp>

#include <caocao/native/game_globals.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kNativeRenderFrameLock = 0x00497A70U;
std::uint8_t lock_count = 0;

bool __cdecl default_surface_frame_update(std::int32_t adjust) noexcept {
  return update_surface_frame_counter(adjust);
}

SurfaceFrameUpdateEntry surface_frame_update_entry =
    &default_surface_frame_update;

}  // namespace

std::uint8_t render_frame_lock_count() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<volatile const std::uint8_t*>(
        kNativeRenderFrameLock);
  }
  return lock_count;
}

void set_render_frame_lock_count(std::uint8_t value) noexcept {
  if (native_image_is_mapped()) {
    *reinterpret_cast<volatile std::uint8_t*>(kNativeRenderFrameLock) = value;
    return;
  }
  lock_count = value;
}

SurfaceFrameUpdateEntry get_surface_frame_update_entry() noexcept {
  return surface_frame_update_entry;
}

void set_surface_frame_update_entry(SurfaceFrameUpdateEntry entry) noexcept {
  surface_frame_update_entry = entry;
}

void retain_render_frame() noexcept {
  if (native_image_is_mapped()) {
    ++*reinterpret_cast<volatile std::uint8_t*>(kNativeRenderFrameLock);
  } else {
    ++lock_count;
  }
  (void)surface_frame_update_entry(0);
}

void release_render_frame() noexcept {
  if (render_frame_lock_count() == 0U) return;
  (void)surface_frame_update_entry(1);
  if (native_image_is_mapped()) {
    --*reinterpret_cast<volatile std::uint8_t*>(kNativeRenderFrameLock);
  } else {
    --lock_count;
  }
}

}  // namespace caocao::native
