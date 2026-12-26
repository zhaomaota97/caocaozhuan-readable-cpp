#include <caocao/native/render_frame_counter.hpp>

#include <caocao/native/game_globals.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kNativeRenderFrameLock = 0x00497A70U;
std::uint8_t lock_count = 0;
std::uintptr_t mapped_lock_storage = 0;

volatile std::uint8_t* mapped_lock_address() noexcept {
  const auto address = mapped_lock_storage != 0
                           ? mapped_lock_storage
                           : kNativeRenderFrameLock;
  return reinterpret_cast<volatile std::uint8_t*>(address);
}

bool __cdecl default_surface_frame_update(std::int32_t adjust) noexcept {
  return update_surface_frame_counter(adjust);
}

SurfaceFrameUpdateEntry surface_frame_update_entry =
    &default_surface_frame_update;

}  // namespace

std::uint8_t render_frame_lock_count() noexcept {
  if (native_image_is_mapped()) {
    return *mapped_lock_address();
  }
  return lock_count;
}

void set_render_frame_lock_count(std::uint8_t value) noexcept {
  if (native_image_is_mapped()) {
    *mapped_lock_address() = value;
    return;
  }
  lock_count = value;
}

void set_render_frame_lock_storage_for_testing(
    std::uintptr_t storage) noexcept {
  mapped_lock_storage = storage;
}

SurfaceFrameUpdateEntry get_surface_frame_update_entry() noexcept {
  return surface_frame_update_entry;
}

void set_surface_frame_update_entry(SurfaceFrameUpdateEntry entry) noexcept {
  surface_frame_update_entry = entry;
}

void retain_render_frame() noexcept {
  if (native_image_is_mapped()) {
    ++*mapped_lock_address();
  } else {
    ++lock_count;
  }
  (void)surface_frame_update_entry(0);
}

void release_render_frame() noexcept {
  if (render_frame_lock_count() == 0U) return;
  (void)surface_frame_update_entry(1);
  if (native_image_is_mapped()) {
    --*mapped_lock_address();
  } else {
    --lock_count;
  }
}

}  // namespace caocao::native
