#include <caocao/native/startup_scene_sequences.hpp>

#include <caocao/native/cd_audio_state.hpp>
#include <caocao/native/configuration_block_access.hpp>
#include <caocao/native/dialog_text.hpp>
#include <caocao/native/display_capability_state.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/mark_resource_loading.hpp>
#include <caocao/native/menu_state.hpp>
#include <caocao/native/micro_wrappers.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/palette_loading.hpp>
#include <caocao/native/palette_transition.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/startup_resource_helpers.hpp>
#include <caocao/native/window_state.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

struct SceneContext {
  std::byte storage[0x110]{};
};

void __fastcall close_fixed_menu_adapter(void* receiver, void*) noexcept {
  (void)stop_cd_audio(receiver);
}

void __fastcall construct_context_adapter(void* receiver, void*) noexcept {
  (void)clear_first_u32_and_return(receiver);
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

void __cdecl queue_scene_adapter(std::uint32_t amount) noexcept {
  run_cursor_hold_scaled_by_thirty(static_cast<std::int32_t>(amount));
}

std::uint32_t __cdecl query_icon_adapter(std::uint32_t index) noexcept {
  return read_configuration_block(index);
}

void __fastcall destruct_context_adapter(void* receiver, void*) noexcept {
  (void)destroy_action_record(static_cast<std::uint32_t*>(receiver));
}

void __fastcall apply_global_mode_adapter(
    void* receiver, void*, std::uint32_t value) noexcept {
  *static_cast<std::uint8_t*>(receiver) = static_cast<std::uint8_t>(value);
}

void __cdecl size_window_adapter(
    std::uint32_t width, std::uint32_t height,
    std::uint32_t flags) noexcept {
  resize_game_window(
      static_cast<std::int32_t>(width), static_cast<std::int32_t>(height),
      flags);
}

void __fastcall initialize_renderer_adapter(void*, void*) noexcept {
  (void)initialize_display_capabilities();
}

void __fastcall reset_message_state_adapter(void* receiver, void*) noexcept {
  (void)initialize_cursor_and_return_one(receiver, nullptr);
}

void __cdecl set_scene_mode_adapter(std::uint32_t value) noexcept {
  (void)set_dialog_action_word(static_cast<std::uint16_t>(value));
}

void __cdecl initialize_menu_adapter(std::uint32_t value) noexcept {
  update_game_window_cursor(static_cast<std::int32_t>(value));
}

void __cdecl prepare_render_adapter(std::uint32_t value) noexcept {
  (void)write_global_main_slot_2(value);
}

constexpr StartupSceneDependencies kDefaultDependencies = {
    &reset_window_layout,
    &close_fixed_menu_adapter,
    &wait_for_cursor_interaction_end,
    &construct_context_adapter,
    &configure_sequence_adapter,
    &load_logo_adapter,
    &query_holder_adapter,
    &bind_context_adapter,
    &finalize_context_adapter,
    &retain_render_frame,
    &select_surface_adapter,
    &refresh_selected_surface,
    &draw_bitmap_adapter,
    &release_render_frame,
    &restore_loaded_palette,
    &queue_scene_adapter,
    &release_and_fade_loaded_palette,
    &fade_palette_to_black,
    &configure_selected_primary_surface,
    &query_icon_adapter,
    &read_logo_loop_adapter,
    &destruct_context_adapter,
    &enable_game_menu,
    &apply_global_mode_adapter,
    &size_window_adapter,
    &initialize_renderer_adapter,
    &drain_renderer_messages_after_delay,
    &initialize_primary_startup_buffers,
    &load_mark_resource,
    &reset_message_state_adapter,
    &set_scene_mode_adapter,
    &initialize_menu_adapter,
    &bind_startup_resources,
    &prepare_render_adapter,
    &rebuild_game_menu,
    &configure_attract_audio,
    &present_scene_logo,
    &configure_startup_audio,
    &present_startup_title,
    0x00000280U,
    0x000001E0U,
};

StartupSceneDependencies dependencies = kDefaultDependencies;

void* native_pointer(std::uint32_t value) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}

const char* native_text(std::uint32_t value) noexcept {
  return reinterpret_cast<const char*>(static_cast<std::uintptr_t>(value));
}

}  // namespace

StartupSceneDependencies& startup_scene_dependencies() noexcept {
  return dependencies;
}

void reset_startup_scene_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl present_startup_logo() noexcept {
  auto& access = startup_scene_dependencies();
  SceneContext context{};

  access.renderer_reset();
  access.close_fixed_menu(
      native_pointer(0x004B69B8U), nullptr);
  access.pump_mouse();
  access.construct_context(&context, nullptr);
  access.configure_sequence(1U, 2U);
  access.load_logo(
      &context, nullptr, native_text(0x0048BAF0U));

  auto holder = access.query_holder(
      native_pointer(0x004AAB68U), nullptr, 0U, 0U, 4U);
  access.bind_context(&context, nullptr, 6U, holder);
  access.finalize_context(&context, nullptr);
  access.present_frame();
  access.select_surface(0U);
  access.finish_frame();

  holder = access.query_holder(
      native_pointer(0x004AAB68U), nullptr, 0U, 0U, 4U);
  access.draw_bitmap_draw_map_viewport_border(0U, 0x28U, 0x280U, 400U, holder);
  while (access.read_logo_loop() > 0U) {
    access.wait_tick();
  }
  access.flush_input();
  access.queue_scene(3U);
  access.destruct_context(&context, nullptr);
}

void __cdecl present_scene_logo() noexcept {
  auto& access = startup_scene_dependencies();
  SceneContext context{};

  access.construct_context(&context, nullptr);
  access.configure_sequence(3U, 2U);
  access.finish_frame();
  access.initialize_text();
  access.load_logo(
      &context, nullptr, native_text(0x0048BAF0U));

  const auto holder = access.query_holder(
      native_pointer(0x004AAB68U), nullptr, 0U, 0U, 4U);
  access.bind_context(&context, nullptr, 0x0CU, holder);
  access.finalize_context(&context, nullptr);
  access.select_surface(0U);
  access.size_surface(4U, 0x1FU, 0U);
  access.present_frame();

  const auto draw_data = access.query_holder(
      native_pointer(0x004AAB68U), nullptr, 0U, 0U, 4U);
  access.draw_bitmap_draw_map_viewport_border(0U, 0U, 0x280U, 0x1E0U, draw_data);
  access.wait_tick();
  access.flush_input();
  access.queue_scene(1U);
  access.prepare_scene();
  access.finish_frame();
  access.destruct_context(&context, nullptr);
}

void __cdecl present_startup_title() noexcept {
  auto& access = startup_scene_dependencies();
  SceneContext context{};

  access.construct_context(&context, nullptr);
  access.configure_sequence(0U, 2U);
  access.finish_frame();
  access.initialize_text();
  access.load_logo(
      &context, nullptr, native_text(0x0048BAF0U));

  auto holder = access.query_holder(
      native_pointer(0x004AAB68U), nullptr, 0U, 0U, 4U);
  access.bind_context(&context, nullptr, 0U, holder);
  for (std::uint32_t index = 0; index < 3U; ++index) {
    holder = access.query_holder(
        native_pointer(0x004AE4C8U), nullptr, index << 12U, 0U, 4U);
    access.bind_context(
        &context, nullptr, index + 1U, holder);
  }

  access.finalize_context(&context, nullptr);
  access.select_surface(0U);
  access.size_surface(4U, 0x1FU, 0U);
  access.present_frame();

  holder = access.query_holder(
      native_pointer(0x004AAB68U), nullptr, 0U, 0U, 4U);
  access.draw_bitmap_draw_map_viewport_border(0U, 0x28U, 0x280U, 400U, holder);
  for (std::uint32_t index = 0; index < 3U; ++index) {
    if (access.query_icon(index) == 0U) continue;
    holder = access.query_holder(
        native_pointer(0x004AE4C8U), nullptr, index << 12U, 0U, 4U);
    access.draw_bitmap_draw_map_viewport_border(
        0xBCU + index * 100U, 0x154U, 0x40U, 0x40U, holder);
  }

  access.wait_tick();
  access.flush_input();
  access.destruct_context(&context, nullptr);
}

std::uint32_t __cdecl initialize_startup_scene_run() noexcept {
  auto& access = startup_scene_dependencies();

  access.control_audio(0U);
  access.apply_global_mode(
      native_pointer(0x004AC63CU), nullptr, 0U);
  access.size_window_startup_scene_dependencies(
      access.screen_first, access.screen_second - 0x28U, 1U);
  access.renderer_reset();
  access.initialize_renderer(
      native_pointer(0x004BCBC4U), nullptr);
  access.initialize_scene_startup_scene_dependencies();
  access.initialize_buffers();
  access.configure_sequence(0U, 2U);
  access.finish_frame();
  access.load_marker_resource();
  access.reset_message_state(
      native_pointer(0x00497FB0U), nullptr);
  access.set_scene_mode(1U);
  access.initialize_menu(0U);
  access.bind_resources();
  access.prepare_render(0U);
  access.start_audio();
  access.control_audio(0U);
  access.configure_attract_audio();
  access.present_logo();
  access.configure_startup_audio();
  access.present_title();
  return 1U;
}

}  // namespace caocao::native
