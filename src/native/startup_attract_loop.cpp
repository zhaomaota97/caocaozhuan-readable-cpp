#include <caocao/native/startup_attract_loop.hpp>

#include <caocao/native/game_globals.hpp>

#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

void __fastcall unavailable_method(void*, void*) noexcept {}

void __fastcall unavailable_method_value(
    void*, void*, std::uint32_t) noexcept {}

void __cdecl unavailable_no_arg() noexcept {}

void __cdecl unavailable_value(std::uint32_t) noexcept {}

void __cdecl unavailable_two_values(
    std::uint32_t, std::uint32_t) noexcept {}

std::uint32_t __cdecl unavailable_query() noexcept {
  return 0;
}

std::uint32_t __fastcall unavailable_method_query(void*, void*) noexcept {
  return 0;
}

void __fastcall unavailable_method_two_values(
    void*, void*, std::uint32_t, std::uint32_t) noexcept {}

std::uint32_t __cdecl unavailable_result(
    std::uint32_t, std::uint32_t) noexcept {
  return 0;
}

std::uint32_t __cdecl unavailable_flag() noexcept {
  return 0;
}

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

constexpr AttractLoopDependencies kDefaultDependencies = {
    &unavailable_method,
    &unavailable_method,
    &unavailable_no_arg,
    &unavailable_method,
    &unavailable_query,
    &unavailable_no_arg,
    &unavailable_no_arg,
    &unavailable_method_query,
    &unavailable_method,
    &unavailable_no_arg,
    &unavailable_query,
    &unavailable_method,
    &unavailable_query,
    &unavailable_value,
    &unavailable_value,
    &unavailable_no_arg,
    0,
};

AttractLoopDependencies dependencies = kDefaultDependencies;
std::uint32_t attract_transition_state = 0;

constexpr TitlePrepareDependencies kDefaultTitleDependencies = {
    &unavailable_method,
    &unavailable_method_value,
    &unavailable_method_value,
    &unavailable_method,
    &unavailable_method,
    &unavailable_method_two_values,
    &unavailable_no_arg,
    &unavailable_no_arg,
    &unavailable_no_arg,
    &unavailable_no_arg,
    &unavailable_no_arg,
    &unavailable_two_values,
    &unavailable_resource,
    &unavailable_holder,
    &unavailable_bind,
    &unavailable_method,
    &unavailable_value,
    &unavailable_no_arg,
    &unavailable_bitmap,
    &unavailable_flag,
    &unavailable_no_arg,
    &unavailable_no_arg,
    &unavailable_method_value,
    &unavailable_no_arg,
    &unavailable_result,
    &unavailable_method,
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

std::uint32_t& attract_transition_state_4abf9c() noexcept {
  return attract_transition_state;
}

void __cdecl run_startup_attract_loop_42bf8a() noexcept {
  auto& access = attract_loop_dependencies();
  attract_transition_state = 0;

  for (;;) {
    access.begin_loop_frame_417966(
        native_pointer(0x00492F90U), nullptr);
    access.commit_loop_frame_417980(
        native_pointer(0x00492F90U), nullptr);
    access.render_loop_background_4607ff();
    access.layout_loop_overlay_41023c(
        native_pointer(0x00492F90U), nullptr);

    const auto dialog_result = access.run_dialog_flow_41bf67();
    attract_transition_state = 0;
    if (dialog_result == 0xFFFFU) return;

    access.prepare_scene_41e5c2();
    access.finish_scene_41e68f();
    if (access.query_loop_active_417ed2(
            native_pointer(0x00492F90U), nullptr) == 0U) {
      return;
    }

    (void)get_set_active_window_entry()(
        native_pointer(access.game_window));
    if (dialog_result == 0U) {
      access.close_fixed_menu_474619(
          native_pointer(0x004B69B8U), nullptr);
      access.layout_loop_overlay_41023c(
          native_pointer(0x00492F90U), nullptr);
      access.initialize_start_menu_40bba8();
    }

    std::uint32_t flags = 0;
    for (;;) {
      flags = access.poll_loop_input_42c223();
      if ((flags & 0x44U) != 0U || (flags & 0x20U) != 0U) break;
      if ((flags & 0x08U) == 0U) continue;
      if (access.query_loop_active_417ed2(
              native_pointer(0x00492F90U), nullptr) == 0U) {
        break;
      }
      access.clear_input_473179(
          native_pointer(0x004B6930U), nullptr);
    }

    if ((flags & 0x60U) == 0U) return;
    if (access.prepare_title_42c0a2() == 0U) return;
    access.set_scene_mode_42c858(1U);
    access.reset_audio_4759bc(0U);
    access.present_title_42bd60();
  }
}

std::uint32_t __cdecl prepare_startup_title_42c0a2() noexcept {
  auto& access = title_prepare_dependencies();
  SceneContext context{};

  access.construct_context_4032b0(&context, nullptr);
  access.set_configuration_byte_418d60(
      native_pointer(0x004B0770U), nullptr, 0U);
  access.set_status_byte_42c410(
      native_pointer(0x004B0770U), nullptr, 0U);
  access.close_fixed_menu_474619(
      native_pointer(0x004B69B8U), nullptr);
  access.stop_sound_474652(
      native_pointer(0x004B69B0U), nullptr);
  access.configure_sound_47467a(
      native_pointer(0x004B69B0U), nullptr, 0x28U, 1U);
  access.prepare_scene_41e5c2();
  access.finish_scene_41e68f();
  access.renderer_reset_47b4f7();
  access.resume_audio_4764b8();
  access.pump_mouse_42c600();
  access.configure_sequence_41e050(2U, 2U);
  access.load_logo_41fb35(
      &context, nullptr, native_text(0x0048BAF0U));

  auto holder = access.query_holder_47fa40(
      native_pointer(0x004AAB68U), nullptr, 0U, 0U, 4U);
  access.bind_context_41fc89(&context, nullptr, 7U, holder);
  access.finalize_context_4192c5(&context, nullptr);
  access.select_surface_47cae3(0U);
  access.present_frame_41e5db();

  holder = access.query_holder_47fa40(
      native_pointer(0x004AAB68U), nullptr, 0U, 0U, 4U);
  access.draw_bitmap_47e09b(0U, 0x28U, 0x280U, 400U, holder);
  while (access.read_logo_loop_497a70() > 0U) {
    access.wait_tick_41e5f6();
  }

  access.flush_input_41e405();
  access.set_deadline_403340(
      native_pointer(0x004B1B18U), nullptr, 0x32U);
  access.wait_for_deadline_42c4e0();
  const auto result = access.run_title_scene_42f699(
      1U, 0x0048C808U);
  access.prepare_scene_41e5c2();
  access.finish_scene_41e68f();
  access.destruct_context_4032d0(&context, nullptr);
  return result;
}

}  // namespace caocao::native
