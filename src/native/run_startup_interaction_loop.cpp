#include <caocao/native/run_startup_interaction_loop.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/menu_state.hpp>
#include <caocao/native/micro_wrappers.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/scene_state_dispatch.hpp>
#include <caocao/native/session_lifecycle_cleanup.hpp>
#include <caocao/native/small_forwarder_variants.hpp>
#include <caocao/native/small_passthrough_wrappers.hpp>
#include <caocao/native/startup_attract_loop.hpp>
#include <caocao/native/startup_notice_control.hpp>
#include <caocao/native/startup_progress_bar.hpp>
#include <caocao/native/startup_transition.hpp>
#include <caocao/native/window_transition.hpp>

#include <Windows.h>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kOverlayObject = 0x004B6930U;
constexpr std::uintptr_t kConfigurationObject = 0x004AC63CU;
constexpr std::uintptr_t kSessionObject = 0x004B6A98U;
constexpr std::uintptr_t kLoyaltyObject = 0x004B0770U;
constexpr std::uintptr_t kSceneRefreshObject = 0x004B2B98U;
constexpr std::uintptr_t kSceneCleanupObject = 0x004B3D08U;
constexpr std::uintptr_t kFixedSceneObject = 0x00492F90U;
constexpr std::uintptr_t kAttractState = 0x004ABF9CU;
constexpr std::uintptr_t kStartupWaitFlag = 0x004AAB94U;

void* fixed(std::uintptr_t address) noexcept {
  return reinterpret_cast<void*>(address);
}

void __fastcall default_clear_overlay_state(void* object, void*) noexcept {
  store_u8_zero(object);
}

void __cdecl default_update_game_cursor(std::int32_t value) noexcept {
  update_game_window_cursor(value);
}

std::uint8_t __fastcall default_read_configuration_mode(
    const void* object, void*) noexcept {
  return first_byte(static_cast<const std::uint8_t*>(object));
}

void __cdecl default_enable_game_menu(std::uint32_t value) noexcept {
  enable_game_menu(value);
}

std::uint32_t __fastcall default_query_session_content(
    const void* object, void*) noexcept {
  return field_u32_default_surface_field(object);
}

void __fastcall default_set_window_content_visible(
    void* object, void*, std::int32_t selector) noexcept {
  set_window_content_visible(object, nullptr, selector);
}

std::uint32_t __cdecl default_show_compact_text() noexcept {
  return invoke_fixed_default_compact_text();
}

std::uint8_t __fastcall default_read_loyalty_value(
    const void* object, void*) noexcept {
  return configuration_byte_12(static_cast<const std::uint8_t*>(object));
}

void __cdecl default_render_alignment_progress_bar(
    std::uint8_t value) noexcept {
  render_alignment_progress_bar(value);
}

std::uint32_t __cdecl default_wait_for_notice() noexcept {
  return invoke_fixed_default_wait();
}

std::uint32_t __cdecl default_reset_and_wait_startup_display() noexcept {
  return reset_and_wait_startup_display();
}

std::uint32_t __fastcall default_refresh_startup_state(
    void* object, void*) noexcept {
  return refresh_startup_state(object, nullptr);
}

std::uint32_t __cdecl default_dispatch_scene_state() noexcept {
  return dispatch_scene_state();
}

std::uint32_t __cdecl default_tick_count() noexcept {
  return GetTickCount();
}

std::uint32_t __cdecl default_store_random_seed(std::uint32_t value) noexcept {
  return write_global_main_slot_2(value);
}

std::uint8_t __fastcall default_run_session_cleanup(
    void* object, void*) noexcept {
  return run_session_lifecycle_cleanup(object, nullptr);
}

void __fastcall default_store_condition_byte_one(
    void* object, void*, std::uint32_t value) noexcept {
  store_u8_default_store_condition_byte_01(object, value);
}

std::uint32_t __fastcall default_service_fixed_scene(
    void* object, void*) noexcept {
  return forward_run_slot_2(object, nullptr);
}

const StartupInteractionLoopDependencies kDefaultDependencies = {
    &default_clear_overlay_state,
    &default_update_game_cursor,
    &default_read_configuration_mode,
    &default_enable_game_menu,
    &default_query_session_content,
    &default_set_window_content_visible,
    &default_show_compact_text,
    &default_read_loyalty_value,
    &default_render_alignment_progress_bar,
    &default_wait_for_notice,
    &default_reset_and_wait_startup_display,
    &default_refresh_startup_state,
    &default_dispatch_scene_state,
    &default_tick_count,
    &default_store_random_seed,
    &default_run_session_cleanup,
    &default_store_condition_byte_one,
    &reset_window_layout,
    &default_service_fixed_scene,
    &wait_for_startup_transition,
    reinterpret_cast<std::uint32_t*>(kAttractState),
    reinterpret_cast<std::uint8_t*>(kStartupWaitFlag),
};

StartupInteractionLoopDependencies dependencies = kDefaultDependencies;

}  // namespace

StartupInteractionLoopDependencies&
startup_interaction_loop_dependencies() noexcept {
  return dependencies;
}

void reset_startup_interaction_loop_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl run_startup_interaction_loop() noexcept {
  auto& hooks = dependencies;
  for (;;) {
    hooks.clear_overlay_state(fixed(kOverlayObject), nullptr);
    std::uint32_t result = 0U;
    hooks.update_game_cursor(0U);
    const auto mode = hooks.read_configuration_mode(
        fixed(kConfigurationObject), nullptr);
    hooks.enable_game_menu(0U);

    if (mode != 3U) {
      if (hooks.query_session_content(fixed(kSessionObject), nullptr) == 0U) {
        hooks.set_window_content_visible(fixed(kSessionObject), nullptr, 1);
        (void)hooks.show_compact_text();
        const auto loyalty = hooks.read_loyalty_value(
            fixed(kLoyaltyObject), nullptr);
        hooks.render_alignment_progress_bar(loyalty);
      }
      (void)hooks.wait_for_notice();
    }

    switch (mode) {
      case 0U:
        result = hooks.reset_and_wait_startup_display();
        break;
      case 1U:
        result = hooks.refresh_startup_state(
            fixed(kSceneRefreshObject), nullptr);
        break;
      case 2U:
        result = hooks.dispatch_scene_state() & 0xFFFFU;
        break;
      case 3U: {
        *hooks.attract_transition_state = 0U;
        for (;;) {
          bool repeat = false;
          const auto tick = hooks.tick_count();
          (void)hooks.store_random_seed(tick % 0x7FFFFFFFU);
          const auto action = hooks.run_session_cleanup(
              fixed(kSceneCleanupObject), nullptr);
          switch (action) {
            case 1U:
              repeat = true;
              hooks.store_condition_byte_one(
                  fixed(kSceneCleanupObject), nullptr, 0U);
              break;
            case 3U:
              result |= 0x20U;
              break;
            case 4U:
              result |= 0x40U;
              break;
            case 5U:
              hooks.reset_window_layout();
              result = (result & 0xFFFFFF00U) | ((result | 8U) & 0xFFU);
              break;
            default:
              hooks.enable_game_menu(0U);
              break;
          }
          if (repeat) continue;
          (void)hooks.service_fixed_scene(fixed(kFixedSceneObject), nullptr);
          break;
        }
        break;
      }
      case 4U:
        *hooks.attract_transition_state = 0U;
        *hooks.startup_wait_flag = 0U;
        hooks.wait_for_startup_transition();
        break;
      default:
        break;
    }

    if ((result & 0x6CU) != 0U) {
      hooks.set_window_content_visible(fixed(kSessionObject), nullptr, 0);
      return result;
    }
  }
}

}  // namespace caocao::native
