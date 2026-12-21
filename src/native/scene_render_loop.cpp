#include <caocao/native/scene_render_loop.hpp>

#include <caocao/native/scene_lifecycle_members.hpp>
#include <caocao/native/window_state.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::size_t kLayerCountOffset = 0;
constexpr std::size_t kDeadlineAmountOffset = 4;
constexpr std::size_t kLayerDescriptorOffset = 0x14;
constexpr std::size_t kRecordCountOffset = 0x2a4;
constexpr std::size_t kCollisionOffset = 0xa5c;
constexpr std::size_t kFrameTargetOffset = 0xfd0;
constexpr std::uint32_t kLeftButtonUpMessage = 0x202;

std::uint8_t load_u8(const void* object, std::size_t offset) noexcept {
  return static_cast<const std::uint8_t*>(object)[offset];
}

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

class SceneRenderLoopFinalizer {
 public:
  SceneRenderLoopFinalizer(
      void* scene, std::uint32_t enabled,
      const SceneRenderLoopDependencies& dependencies) noexcept
      : scene_(scene), enabled_(enabled), dependencies_(dependencies) {}

  ~SceneRenderLoopFinalizer() noexcept {
    finalize_scene_render_loop_40202d(scene_, enabled_, dependencies_);
  }

  SceneRenderLoopFinalizer(const SceneRenderLoopFinalizer&) = delete;
  SceneRenderLoopFinalizer& operator=(const SceneRenderLoopFinalizer&) = delete;

 private:
  void* scene_;
  std::uint32_t enabled_;
  const SceneRenderLoopDependencies& dependencies_;
};

void* load_pointer(const void* object, std::size_t offset) noexcept {
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(load_u32(object, offset)));
}

}  // namespace

void __cdecl scene_render_exception_cleanup_402016(
    void* scene, const SceneRenderLoopDependencies& dependencies) noexcept {
  dependencies.destroy_scene_members(scene, nullptr);
  dependencies.raise_cpp_exception(0, 0);
}

void __cdecl finalize_scene_render_loop_40202d(
    void* scene, std::uint32_t enabled,
    const SceneRenderLoopDependencies& dependencies) noexcept {
  if (enabled == 0U) return;
  dependencies.wait_for_timing();
  (void)dependencies.present_layer(scene, nullptr, 0, 0);
}

void __fastcall run_scene_render_loop_401e5c(
    void* scene, void* unused_edx, void* render_context,
    std::uint32_t finalize_presentation,
    const SceneRenderLoopDependencies& dependencies) noexcept {
  (void)unused_edx;
  if (load_u32(scene, kFrameTargetOffset) == 0U) return;

  const SceneRenderLoopFinalizer finalizer(
      scene, finalize_presentation, dependencies);

  try {
    dependencies.sort_records(scene, nullptr);
    dependencies.mark_collisions(scene, nullptr);

    bool wait_for_each_layer = true;
    (void)dependencies.send_message(
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(
            game_window_handle_4b6a68())),
        kLeftButtonUpMessage, 0, 0);

    for (std::uint32_t layer = 0U; layer < load_u8(scene, kLayerCountOffset);
         ++layer) {
      dependencies.retain_frame();
      const auto move_all = dependencies.present_layer(
          scene, nullptr, layer, layer == 0U);

      if (render_context != nullptr) {
        const auto descriptor = load_pointer(
            scene, kLayerDescriptorOffset +
                       static_cast<std::size_t>(layer) * sizeof(std::uint32_t));
        const auto character = static_cast<std::int32_t>(load_u8(descriptor, 0x10));
        if (character != 0) {
          dependencies.refresh_character(
              render_context, nullptr, character,
              load_pointer(scene, kFrameTargetOffset));
        }
      }

      const auto record_count = load_u8(scene, kRecordCountOffset);
      for (std::uint32_t record = 0U; record < record_count; ++record) {
        if (move_all != 0U ||
            load_u32(scene, kCollisionOffset +
                               static_cast<std::size_t>(record) * 4U) != 0U) {
          dependencies.capture_record(scene, nullptr, record);
        }
        dependencies.render_record(scene, nullptr, layer, record);
      }

      if (dependencies.cursor_interaction_code() != 0U) {
        wait_for_each_layer = false;
      }
      if (wait_for_each_layer) dependencies.wait_for_timing();
      if (dependencies.record_available(scene, nullptr, layer) != 0U) {
        dependencies.update_sound(scene, nullptr);
      }
      dependencies.release_frame();
      dependencies.set_deadline(
          reinterpret_cast<void*>(0x004b1b18U), nullptr,
          load_u32(scene, kDeadlineAmountOffset));
    }
  } catch (...) {
    scene_render_exception_cleanup_402016(scene, dependencies);
  }
}

}  // namespace caocao::native
