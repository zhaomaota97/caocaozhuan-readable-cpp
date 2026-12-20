#include <caocao/native/startup_scene_sequences.hpp>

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
    &unavailable_no_arg,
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

void __cdecl present_startup_logo_42b6b2() noexcept {
  auto& access = startup_scene_dependencies();
  SceneContext context{};

  access.renderer_reset_47b4f7();
  access.close_fixed_menu_474619(
      native_pointer(0x004B69B8U), nullptr);
  access.pump_mouse_42c600();
  access.construct_context_4032b0(&context, nullptr);
  access.configure_sequence_41e050(1U, 2U);
  access.load_logo_41fb35(
      &context, nullptr, native_text(0x0048BAF0U));

  auto holder = access.query_holder_47fa40(
      native_pointer(0x004AAB68U), nullptr, 0U, 0U, 4U);
  access.bind_context_41fc89(&context, nullptr, 6U, holder);
  access.finalize_context_4192c5(&context, nullptr);
  access.present_frame_41e5db();
  access.select_surface_47cae3(0U);
  access.finish_frame_41e68f();

  holder = access.query_holder_47fa40(
      native_pointer(0x004AAB68U), nullptr, 0U, 0U, 4U);
  access.draw_bitmap_47e09b(0U, 0x28U, 0x280U, 400U, holder);
  while (access.read_logo_loop_497a70() > 0U) {
    access.wait_tick_41e5f6();
  }
  access.flush_input_41e405();
  access.queue_scene_42c540(3U);
  access.destruct_context_4032d0(&context, nullptr);
}

void __cdecl present_scene_logo_42bc5f() noexcept {
  auto& access = startup_scene_dependencies();
  SceneContext context{};

  access.construct_context_4032b0(&context, nullptr);
  access.configure_sequence_41e050(3U, 2U);
  access.finish_frame_41e68f();
  access.initialize_text_41e222();
  access.load_logo_41fb35(
      &context, nullptr, native_text(0x0048BAF0U));

  const auto holder = access.query_holder_47fa40(
      native_pointer(0x004AAB68U), nullptr, 0U, 0U, 4U);
  access.bind_context_41fc89(&context, nullptr, 0x0CU, holder);
  access.finalize_context_4192c5(&context, nullptr);
  access.select_surface_47cae3(0U);
  access.size_surface_47d1f1(4U, 0x1FU, 0U);
  access.present_frame_41e5db();

  const auto draw_data = access.query_holder_47fa40(
      native_pointer(0x004AAB68U), nullptr, 0U, 0U, 4U);
  access.draw_bitmap_47e09b(0U, 0U, 0x280U, 0x1E0U, draw_data);
  access.wait_tick_41e5f6();
  access.flush_input_41e405();
  access.queue_scene_42c540(1U);
  access.prepare_scene_41e5c2();
  access.finish_frame_41e68f();
  access.destruct_context_4032d0(&context, nullptr);
}

void __cdecl present_startup_title_42bd60() noexcept {
  auto& access = startup_scene_dependencies();
  SceneContext context{};

  access.construct_context_4032b0(&context, nullptr);
  access.configure_sequence_41e050(0U, 2U);
  access.finish_frame_41e68f();
  access.initialize_text_41e222();
  access.load_logo_41fb35(
      &context, nullptr, native_text(0x0048BAF0U));

  auto holder = access.query_holder_47fa40(
      native_pointer(0x004AAB68U), nullptr, 0U, 0U, 4U);
  access.bind_context_41fc89(&context, nullptr, 0U, holder);
  for (std::uint32_t index = 0; index < 3U; ++index) {
    holder = access.query_holder_47fa40(
        native_pointer(0x004AE4C8U), nullptr, index << 12U, 0U, 4U);
    access.bind_context_41fc89(
        &context, nullptr, index + 1U, holder);
  }

  access.finalize_context_4192c5(&context, nullptr);
  access.select_surface_47cae3(0U);
  access.size_surface_47d1f1(4U, 0x1FU, 0U);
  access.present_frame_41e5db();

  holder = access.query_holder_47fa40(
      native_pointer(0x004AAB68U), nullptr, 0U, 0U, 4U);
  access.draw_bitmap_47e09b(0U, 0x28U, 0x280U, 400U, holder);
  for (std::uint32_t index = 0; index < 3U; ++index) {
    if (access.query_icon_41a284(index) == 0U) continue;
    holder = access.query_holder_47fa40(
        native_pointer(0x004AE4C8U), nullptr, index << 12U, 0U, 4U);
    access.draw_bitmap_47e09b(
        0xBCU + index * 100U, 0x154U, 0x40U, 0x40U, holder);
  }

  access.wait_tick_41e5f6();
  access.flush_input_41e405();
  access.destruct_context_4032d0(&context, nullptr);
}

std::uint32_t __cdecl initialize_startup_scene_42b95e() noexcept {
  auto& access = startup_scene_dependencies();

  access.control_audio_4759bc(0U);
  access.apply_global_mode_40be00(
      native_pointer(0x004AC63CU), nullptr, 0U);
  access.size_window_47ec82(
      access.screen_first, access.screen_second - 0x28U, 1U);
  access.renderer_reset_47b4f7();
  access.initialize_renderer_48044d(
      native_pointer(0x004BCBC4U), nullptr);
  access.initialize_scene_42c89c();
  access.initialize_buffers_42bac8();
  access.configure_sequence_41e050(0U, 2U);
  access.finish_frame_41e68f();
  access.initialize_status_42ba29();
  access.reset_message_state_425c48(
      native_pointer(0x00497FB0U), nullptr);
  access.set_scene_mode_42c858(1U);
  access.initialize_menu_42b81b(0U);
  access.bind_resources_42bc2b();
  access.prepare_render_47fb05(0U);
  access.start_audio_475967();
  access.control_audio_4759bc(0U);
  access.configure_attract_audio_42bf54();
  access.present_logo_42bc5f();
  access.configure_startup_audio_42bf1e();
  access.present_title_42bd60();
  return 1U;
}

}  // namespace caocao::native
