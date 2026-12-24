#include <caocao/native/scene_render_loop.hpp>

#include <caocao/native/direct_sound.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/runtime_primitives.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/scene_character_overlay.hpp>
#include <caocao/native/scene_layer_presentation.hpp>
#include <caocao/native/scene_lifecycle_members.hpp>
#include <caocao/native/scene_record_collisions.hpp>
#include <caocao/native/scene_record_presentation.hpp>
#include <caocao/native/scene_record_sort.hpp>
#include <caocao/native/scene_surface_composition.hpp>
#include <caocao/native/session_dialog_ui.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/window_state.hpp>

#include <Windows.h>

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

void __fastcall default_stop_fixed_sound(void* object, void*) noexcept {
  stop_direct_sound_play_direct_sound(static_cast<DirectSoundState*>(object));
}

void __cdecl default_play_fixed_sound(
    void* object, std::int32_t sound, std::int32_t restart) noexcept {
  play_sound_reset(static_cast<DirectSoundState*>(object), sound, restart);
}

void __cdecl default_draw_scene_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, void* bitmap) noexcept {
  draw_surface_bitmap(
      x, y, width, height, static_cast<const std::uint8_t*>(bitmap));
}

void __cdecl default_capture_scene_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, void* bitmap) noexcept {
  capture_surface_bitmap(x, y, width, height,
                         static_cast<std::uint8_t*>(bitmap));
}

void __cdecl default_render_shaded_scene_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, void* image, void* pixels, void* target,
    std::uint32_t state, std::uint8_t selector, std::int32_t mode,
    void* overlay, std::uint8_t variant) noexcept {
  render_shaded_bitmap(
      x, y, width, height, static_cast<const std::uint8_t*>(image),
      static_cast<std::uint8_t*>(pixels), static_cast<std::uint8_t*>(target),
      state, selector, mode, static_cast<std::uint8_t*>(overlay), variant);
}

void __cdecl default_render_combined_scene_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, void* image, void* second_image, void* pixels,
    void* target, std::uint32_t state, void* overlay,
    std::uint8_t variant) noexcept {
  draw_layered_bitmap(
      x, y, width, height, static_cast<const std::uint8_t*>(image),
      static_cast<const std::uint8_t*>(second_image),
      static_cast<const std::uint8_t*>(pixels), static_cast<std::uint8_t*>(target),
      state, static_cast<const std::uint8_t*>(overlay), variant);
}

constexpr SceneLayerPresentationDependencies kLayerDependencies = {
    &default_stop_fixed_sound,
    &default_play_fixed_sound,
    &configure_selected_primary_surface,
    &retain_render_frame,
    &default_draw_scene_bitmap,
    &release_render_frame,
    &default_capture_scene_bitmap,
};

constexpr SceneRecordPresentationDependencies kRecordDependencies = {
    &retain_render_frame,
    &release_render_frame,
    &configure_selected_primary_surface,
    &default_draw_scene_bitmap,
    &default_render_shaded_scene_bitmap,
    &default_render_combined_scene_bitmap,
};

std::intptr_t __stdcall default_send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return ::SendMessageA(static_cast<HWND>(window), message, wparam, lparam);
}

std::uint32_t __fastcall default_present_layer(
    void* scene, void*, std::uint32_t layer,
    std::uint32_t capture_only) noexcept {
  return present_scene_layer(scene, layer, capture_only, kLayerDependencies);
}

void __fastcall default_refresh_character(
    void* context, void*, std::int32_t character, void* frame,
    std::int32_t frame_selector) noexcept {
  render_scene_character_overlay(
      context, nullptr, character, frame, frame_selector,
      scene_character_overlay_dependencies());
}

void __fastcall default_capture_record(
    void* scene, void*, std::uint32_t index) noexcept {
  capture_scene_record(scene, index, kLayerDependencies);
}

void __fastcall default_render_record(
    void* scene, void*, std::uint32_t layer, std::uint32_t record) noexcept {
  render_scene_record(scene, layer, record, kRecordDependencies);
}

std::uint32_t __fastcall default_record_available(
    const void* scene, void*, std::uint32_t index) noexcept {
  return selection_state_allowed(scene, index);
}

void __fastcall default_update_sound(void* scene, void*) noexcept {
  update_scene_sound(scene, kLayerDependencies);
}

constexpr SceneRenderLoopDependencies kDefaultDependencies = {
    &sort_scene_records,
    &mark_scene_record_collisions,
    &default_send_message,
    &retain_render_frame,
    &default_present_layer,
    &default_refresh_character,
    &default_capture_record,
    &default_render_record,
    &cursor_interaction_code,
    &wait_for_timing,
    &default_record_available,
    &default_update_sound,
    &release_render_frame,
    &set_timing_deadline_default_set_deadline,
    &destroy_scene_members,
    &raise_cpp_exception,
};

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
    finalize_scene_render_loop(scene_, enabled_, dependencies_);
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

void __cdecl scene_render_exception_cleanup(
    void* scene, const SceneRenderLoopDependencies& dependencies) noexcept {
  dependencies.destroy_scene_members(scene, nullptr);
  dependencies.raise_cpp_exception(0, 0);
}

void __cdecl finalize_scene_render_loop(
    void* scene, std::uint32_t enabled,
    const SceneRenderLoopDependencies& dependencies) noexcept {
  if (enabled == 0U) return;
  dependencies.wait_for_timing();
  (void)dependencies.present_layer(scene, nullptr, 0, 0);
}

void __fastcall run_scene_render_loop(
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
            game_window_handle())),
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
          const auto frame_selector = static_cast<std::int32_t>(
              load_u32(scene, 0x29CU) - load_u32(scene, 0x294U));
          dependencies.refresh_character(
              render_context, nullptr, character,
              load_pointer(scene, kFrameTargetOffset), frame_selector);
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
    scene_render_exception_cleanup(scene, dependencies);
  }
}

void __cdecl present_scene_render_loop(
    void* scene, void* render_context,
    std::uint32_t finalize_presentation) noexcept {
  run_scene_render_loop(
      scene, nullptr, render_context, finalize_presentation,
      kDefaultDependencies);
}

}  // namespace caocao::native
