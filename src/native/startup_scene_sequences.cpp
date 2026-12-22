#include <caocao/native/startup_scene_sequences.hpp>

#include <caocao/native/mark_resource_loading.hpp>

#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

struct SceneContext {
  std::byte storage[0x110]{};
};

void __cdecl unavailable_no_arg() noexcept {}

void __cdecl unavailable_value(std::uint32_t) noexcept {}

void __cdecl unavailable_two_values(
    std::uint32_t, std::uint32_t) noexcept {}

void __cdecl unavailable_three_values(
    std::uint32_t, std::uint32_t, std::uint32_t) noexcept {}

void __fastcall unavailable_method(void*, void*) noexcept {}

void __fastcall unavailable_method_value(void*, void*, std::uint32_t) noexcept {}

void __fastcall unavailable_resource(
    void*, void*, const char*) noexcept {}

std::uint32_t __fastcall unavailable_holder(
    void*, void*, std::uint32_t, std::uint32_t,
    std::uint32_t) noexcept {
  return 0;
}

void __fastcall unavailable_bind(
    void*, void*, std::uint32_t, std::uint32_t) noexcept {}

void __cdecl unavailable_bitmap(
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t) noexcept {}

std::uint32_t __cdecl unavailable_query(std::uint32_t) noexcept {
  return 0;
}

std::uint32_t __cdecl unavailable_flag() noexcept {
  return 0;
}

constexpr StartupSceneDependencies kDefaultDependencies = {
    &unavailable_no_arg,
    &unavailable_method,
    &unavailable_no_arg,
    &unavailable_method,
    &unavailable_two_values,
    &unavailable_resource,
    &unavailable_holder,
    &unavailable_bind,
    &unavailable_method,
    &unavailable_no_arg,
    &unavailable_value,
    &unavailable_no_arg,
    &unavailable_bitmap,
    &unavailable_no_arg,
    &unavailable_no_arg,
    &unavailable_value,
    &unavailable_no_arg,
    &unavailable_no_arg,
    &unavailable_three_values,
    &unavailable_query,
    &unavailable_flag,
    &unavailable_method,
    &unavailable_value,
    &unavailable_method_value,
    &unavailable_three_values,
    &unavailable_method,
    &unavailable_no_arg,
    &unavailable_no_arg,
    &load_mark_resource,
    &unavailable_method,
    &unavailable_value,
    &unavailable_value,
    &unavailable_no_arg,
    &unavailable_value,
    &unavailable_no_arg,
    &unavailable_no_arg,
    &unavailable_no_arg,
    &unavailable_no_arg,
    &unavailable_no_arg,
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
