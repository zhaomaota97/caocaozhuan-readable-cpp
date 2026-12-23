#include <caocao/native/scene_composition_render.hpp>

#include <caocao/native/game_globals.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/runtime_primitives.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/scene_layer_load.hpp>
#include <caocao/native/scene_lifecycle_reset.hpp>
#include <caocao/native/scene_surface_composition.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/window_startup_forwarders.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::size_t kSceneStateOffset = 0;
constexpr std::size_t kLayerCountOffset = 0x1c;
constexpr std::size_t kDeadlineAmountOffset = 0x20;
constexpr std::size_t kWidthOffset = 0x24;
constexpr std::size_t kHeightOffset = 0x28;
constexpr std::size_t kBitmapOffset = 0x50;
constexpr std::size_t kXOffset = 0x5c;
constexpr std::size_t kYOffset = 0x60;
constexpr std::uint32_t kActiveState = 2U;
constexpr std::uint32_t kTimingObject = 0x004b1b18U;

std::uint8_t load_u8(const void* object, std::size_t offset) noexcept {
  return static_cast<const std::uint8_t*>(object)[offset];
}

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

const std::uint8_t* load_bitmap(const void* object,
                                std::size_t offset) noexcept {
  return reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(load_u32(object, offset)));
}

constexpr SceneCompositionRenderDependencies kDefaultDependencies = {
    &wait_for_scene_thread,
    &retain_render_frame,
    &load_scene_layer,
    &render_scene_surface,
    &wait_for_timing,
    &state_allows_action,
    &restart_unit_sound,
    &release_render_frame,
    &set_timing_deadline_default_set_deadline,
    &draw_surface_bitmap,
    &reset_scene_lifecycle,
    &raise_cpp_exception,
};

}  // namespace

const SceneCompositionRenderDependencies&
scene_composition_render_dependencies() noexcept {
  return kDefaultDependencies;
}

std::uintptr_t __cdecl scene_composition_exception_cleanup(
    void* object,
    const SceneCompositionRenderDependencies& dependencies) noexcept {
  dependencies.reset_scene(object, nullptr, 1U);
  dependencies.raise_exception(0U, 0U);
  return 0x00403123U;
}

void __fastcall finalize_scene_composition(
    void* object, void* unused_edx,
    const SceneCompositionRenderDependencies& dependencies) noexcept {
  (void)unused_edx;
  dependencies.reset_scene(object, nullptr, 1U);
}

void __fastcall render_scene_composition(
    void* object, void* unused_edx, std::int32_t center_x,
    std::int32_t center_y,
    const SceneCompositionRenderDependencies& dependencies) noexcept {
  (void)unused_edx;
  try {
    (void)dependencies.wait_for_thread(object, nullptr);
    if (load_u32(object, kSceneStateOffset) != kActiveState) {
      finalize_scene_composition(object, nullptr, dependencies);
      return;
    }

    const auto layer_count = load_u8(object, kLayerCountOffset);
    for (std::uint32_t layer = 0U; layer < layer_count; ++layer) {
      dependencies.retain_frame();
      (void)dependencies.load_layer(object, nullptr, layer);
      dependencies.render_surface(object, nullptr, center_x, center_y,
                                  layer == 0U ? 1U : 0U);
      dependencies.wait_for_timing();
      if (dependencies.state_allows_action(object) != 0U) {
        dependencies.restart_sound(object);
      }
      dependencies.release_frame();
      dependencies.set_deadline(
          reinterpret_cast<void*>(static_cast<std::uintptr_t>(kTimingObject)),
          nullptr, load_u32(object, kDeadlineAmountOffset));
    }

    dependencies.wait_for_timing();
    dependencies.draw_bitmap(
        static_cast<std::int32_t>(load_u32(object, kXOffset)),
        static_cast<std::int32_t>(load_u32(object, kYOffset)),
        load_u32(object, kWidthOffset),
        static_cast<std::int32_t>(load_u32(object, kHeightOffset)),
        load_bitmap(object, kBitmapOffset));
  } catch (...) {
    scene_composition_exception_cleanup(object, dependencies);
  }

  finalize_scene_composition(object, nullptr, dependencies);
}

}  // namespace caocao::native
