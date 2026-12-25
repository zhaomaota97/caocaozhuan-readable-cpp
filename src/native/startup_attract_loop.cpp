#include <caocao/native/startup_attract_loop.hpp>

#include <caocao/native/cd_audio_state.hpp>
#include <caocao/native/dialog_flow.hpp>
#include <caocao/native/dialog_text.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/menu_state.hpp>
#include <caocao/native/micro_wrappers.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/palette_loading.hpp>
#include <caocao/native/palette_transition.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/run_startup_interaction_loop.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/sequence_transition.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/startup_notice_control.hpp>
#include <caocao/native/startup_title_scene.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/window_hide_sequence.hpp>
#include <caocao/native/window_runtime.hpp>
#include <caocao/native/window_state.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

void __fastcall begin_loop_frame_adapter(void* receiver, void* edx) noexcept {
  (void)forward_run_slot_1(receiver, edx);
}

void __fastcall commit_loop_frame_adapter(void* receiver, void* edx) noexcept {
  (void)forward_run_slot_2(receiver, edx);
}

std::uint32_t __cdecl run_dialog_flow_adapter() noexcept {
  return static_cast<std::uint32_t>(run_start_dialog_flow());
}

std::uint32_t __fastcall query_loop_active_adapter(void*, void*) noexcept {
  return refresh_sequence_record();
}

void __fastcall initialize_loop_overlay_adapter(
    void* receiver, void*) noexcept {
  (void)initialize_fields_main(receiver);
}

void __fastcall close_fixed_menu_adapter(void* receiver, void*) noexcept {
  (void)stop_cd_audio(receiver);
}

std::uint32_t __cdecl poll_loop_input_adapter() noexcept {
  return run_startup_interaction_loop();
}

void __fastcall clear_input_adapter(void* receiver, void*) noexcept {
  clear_six_stride_state(receiver);
}

std::uint32_t __cdecl prepare_title_adapter() noexcept {
  return prepare_startup_title();
}

void __cdecl set_scene_mode_adapter(std::uint32_t value) noexcept {
  (void)set_dialog_action_word(static_cast<std::uint16_t>(value));
}

void __cdecl reset_audio_adapter(std::uint32_t value) noexcept {
  enable_game_menu(value);
}

std::uint32_t runtime_game_window() noexcept {
  const auto reconstructed = static_cast<std::uint32_t>(game_window_handle());
  if (reconstructed != 0U) return reconstructed;

  std::uint32_t native_handle = 0U;
  std::memcpy(&native_handle, reinterpret_cast<const void*>(0x004B6A68U),
              sizeof(native_handle));
  return native_handle;
}

constexpr AttractLoopDependencies kDefaultDependencies = {
    &begin_loop_frame_adapter,
    &commit_loop_frame_adapter,
    &hide_fixed_window_sequence,
    &initialize_loop_overlay_adapter,
    &run_dialog_flow_adapter,
    &release_and_fade_loaded_palette,
    &refresh_selected_surface,
    &query_loop_active_adapter,
    &close_fixed_menu_adapter,
    &wait_for_startup_transition,
    &poll_loop_input_adapter,
    &clear_input_adapter,
    &prepare_title_adapter,
    &set_scene_mode_adapter,
    &reset_audio_adapter,
    &present_startup_title,
    0,
};

AttractLoopDependencies dependencies = kDefaultDependencies;
std::uint32_t attract_transition_state_storage = 0;

void __fastcall construct_context_adapter(void* receiver, void*) noexcept {
  (void)clear_first_u32_and_return(receiver);
}

void __fastcall set_configuration_byte_adapter(
    void* receiver, void*, std::uint32_t value) noexcept {
  set_configuration_byte_07(static_cast<std::uint8_t*>(receiver), value);
}

void __fastcall set_status_byte_adapter(
    void* receiver, void*, std::uint32_t value) noexcept {
  store_u8_invoke_slot_10(receiver, value);
}

void __fastcall stop_sound_adapter(void* receiver, void*) noexcept {
  stop_direct_sound_play_direct_sound(
      static_cast<DirectSoundState*>(receiver));
}

void __fastcall configure_sound_adapter(
    void* receiver, void*, std::uint32_t first,
    std::uint32_t second) noexcept {
  play_sound_reset(static_cast<DirectSoundState*>(receiver),
                   static_cast<std::int32_t>(first),
                   static_cast<std::int32_t>(second));
}

void __cdecl configure_sequence_adapter(
    std::uint32_t index, std::uint32_t mode) noexcept {
  load_palette_resource(index, static_cast<std::uint8_t>(mode));
}

void __fastcall load_logo_adapter(
    void* receiver, void*, const char* name) noexcept {
  (void)read_lzss_resource(receiver, name);
}

std::uint32_t __fastcall query_holder_adapter(
    void* receiver, void*, std::uint32_t first,
    std::uint32_t second, std::uint32_t third) noexcept {
  return container_extent_pointer(receiver, first, second, third);
}

void __fastcall bind_context_adapter(
    void* receiver, void*, std::uint32_t index,
    std::uint32_t output) noexcept {
  (void)decompress_lzss_resource(
      receiver, static_cast<std::int32_t>(index),
      reinterpret_cast<std::uint8_t*>(
          static_cast<std::uintptr_t>(output)));
}

void __fastcall finalize_context_adapter(void* receiver, void*) noexcept {
  (void)close_owned_handle(static_cast<std::uint32_t*>(receiver));
}

void __cdecl select_surface_adapter(std::uint32_t surface) noexcept {
  select_surface_draw_base(static_cast<std::int32_t>(surface));
}

void __cdecl present_frame_adapter() noexcept {
  retain_render_frame();
}

void __cdecl draw_bitmap_adapter(
    std::uint32_t x, std::uint32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t data) noexcept {
  draw_surface_bitmap(
      static_cast<std::int32_t>(x), static_cast<std::int32_t>(y),
      static_cast<std::int32_t>(width), static_cast<std::int32_t>(height),
      reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(data)));
}

std::uint32_t __cdecl read_logo_loop_adapter() noexcept {
  return *reinterpret_cast<volatile const std::uint8_t*>(0x00497A70U);
}

void __cdecl wait_tick_adapter() noexcept {
  release_render_frame();
}

void __cdecl flush_input_adapter() noexcept {
  restore_loaded_palette();
}

void __fastcall set_deadline_adapter(
    void* receiver, void*, std::uint32_t value) noexcept {
  set_timing_deadline_default_set_deadline(receiver, nullptr, value);
}

std::uint32_t __cdecl run_title_scene_adapter(
    std::uint32_t first, std::uint32_t second) noexcept {
  return execute_title_menu_action(
      first, reinterpret_cast<const std::uint32_t*>(
                 static_cast<std::uintptr_t>(second)));
}

void __fastcall destruct_context_adapter(void* receiver, void*) noexcept {
  (void)destroy_action_record(static_cast<std::uint32_t*>(receiver));
}

constexpr TitlePrepareDependencies kDefaultTitleDependencies = {
    &construct_context_adapter,
    &set_configuration_byte_adapter,
    &set_status_byte_adapter,
    &close_fixed_menu_adapter,
    &stop_sound_adapter,
    &configure_sound_adapter,
    &release_and_fade_loaded_palette,
    &refresh_selected_surface,
    &reset_window_layout,
    &reset_session_window,
    &wait_for_cursor_interaction_end,
    &configure_sequence_adapter,
    &load_logo_adapter,
    &query_holder_adapter,
    &bind_context_adapter,
    &finalize_context_adapter,
    &select_surface_adapter,
    &present_frame_adapter,
    &draw_bitmap_adapter,
    &read_logo_loop_adapter,
    &wait_tick_adapter,
    &flush_input_adapter,
    &set_deadline_adapter,
    &wait_for_timing,
    &run_title_scene_adapter,
    &destruct_context_adapter,
};

TitlePrepareDependencies title_dependencies = kDefaultTitleDependencies;

struct SceneContext {
  std::byte storage[0x110]{};
};

void* native_pointer(std::uint32_t value) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}

const char* native_text(std::uint32_t value) noexcept {
  return reinterpret_cast<const char*>(static_cast<std::uintptr_t>(value));
}

}  // namespace

AttractLoopDependencies& attract_loop_dependencies() noexcept {
  return dependencies;
}

void reset_attract_loop_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

TitlePrepareDependencies& title_prepare_dependencies() noexcept {
  return title_dependencies;
}

void reset_title_prepare_dependencies() noexcept {
  title_dependencies = kDefaultTitleDependencies;
}

std::uint32_t& attract_transition_state() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(0x004ABF9CU);
  }
  return attract_transition_state_storage;
}

void __cdecl run_startup_attract_loop() noexcept {
  auto& access = attract_loop_dependencies();
  if (access.game_window == 0U) {
    access.game_window = runtime_game_window();
  }
  for (;;) {
    access.begin_loop_frame(
        native_pointer(0x00492F90U), nullptr);
    access.commit_loop_frame(
        native_pointer(0x00492F90U), nullptr);
    access.render_loop_background();
    access.layout_loop_overlay(
        native_pointer(0x00492F90U), nullptr);

    const auto dialog_result = access.run_dialog_flow();
    attract_transition_state() = 0U;
    if (dialog_result == 0xFFFFU) {
      attract_transition_state() = 0U;
      return;
    }

    access.prepare_scene();
    access.finish_scene();
    if (access.query_loop_active(
            native_pointer(0x00492F90U), nullptr) == 0U) {
      return;
    }

    (void)get_set_active_window_entry()(
        native_pointer(access.game_window));
    if (dialog_result == 0U) {
      access.close_fixed_menu(
          native_pointer(0x004B69B8U), nullptr);
      access.layout_loop_overlay(
          native_pointer(0x00492F90U), nullptr);
      access.initialize_start_menu();
    }

    std::uint32_t flags = 0;
    for (;;) {
      flags = access.poll_loop_input();
      if ((flags & 0x44U) != 0U || (flags & 0x20U) != 0U) break;
      if ((flags & 0x08U) == 0U) continue;
      if (access.query_loop_active(
              native_pointer(0x00492F90U), nullptr) == 0U) {
        break;
      }
      access.clear_input(
          native_pointer(0x004B6930U), nullptr);
    }

    if ((flags & 0x60U) == 0U) return;
    if (access.prepare_title() == 0U) return;
    access.set_scene_mode(1U);
    access.reset_audio(0U);
    access.present_title();
  }
}

std::uint32_t __cdecl prepare_startup_title() noexcept {
  auto& access = title_prepare_dependencies();
  SceneContext context{};

  access.construct_context(&context, nullptr);
  access.set_configuration_byte(
      native_pointer(0x004B0770U), nullptr, 0U);
  access.set_status_byte(
      native_pointer(0x004B0770U), nullptr, 0U);
  access.close_fixed_menu(
      native_pointer(0x004B69B8U), nullptr);
  access.stop_sound(
      native_pointer(0x004B69B0U), nullptr);
  access.configure_sound(
      native_pointer(0x004B69B0U), nullptr, 0x28U, 1U);
  access.prepare_scene();
  access.finish_scene();
  access.renderer_reset();
  access.resume_audio();
  access.pump_mouse();
  access.configure_sequence(2U, 2U);
  access.load_logo(
      &context, nullptr, native_text(0x0048BAF0U));

  auto holder = access.query_holder(
      native_pointer(0x004AAB68U), nullptr, 0U, 0U, 4U);
  access.bind_context(&context, nullptr, 7U, holder);
  access.finalize_context(&context, nullptr);
  access.select_surface(0U);
  access.present_frame();

  holder = access.query_holder(
      native_pointer(0x004AAB68U), nullptr, 0U, 0U, 4U);
  access.draw_bitmap_draw_map_viewport_border(0U, 0x28U, 0x280U, 400U, holder);
  while (access.read_logo_loop() > 0U) {
    access.wait_tick();
  }

  access.flush_input();
  access.set_deadline(
      native_pointer(0x004B1B18U), nullptr, 0x32U);
  access.wait_for_deadline();
  const auto result = access.run_title_scene(
      1U, 0x0048C808U);
  access.prepare_scene();
  access.finish_scene();
  access.destruct_context(&context, nullptr);
  return result;
}

}  // namespace caocao::native
