#include <caocao/native/session_lifecycle_cleanup.hpp>

#include <caocao/native/centered_fullscreen_text.hpp>
#include <caocao/native/battle_phase_state_machine.hpp>
#include <caocao/native/fresh_game_session.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/input_queue.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/map_picture_overlay.hpp>
#include <caocao/native/map_window_geometry.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/saved_game_session.hpp>
#include <caocao/native/sequence_control_flow.hpp>
#include <caocao/native/small_forwarder_variants.hpp>
#include <caocao/native/weather_resource_text.hpp>
#include <caocao/native/window_runtime.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kDismissedFlagAddress = 0x004AAB94U;
constexpr std::uintptr_t kFixedWindowAddress = 0x004B5FD8U;
constexpr std::uintptr_t kFixedStatusAddress = 0x004B0770U;
constexpr std::uintptr_t kFixedSceneAddress = 0x00492F90U;
constexpr std::uintptr_t kFixedTitleObjectAddress = 0x004B6BC0U;
constexpr std::size_t kViewportOffset = 0x51CU;

template <typename T>
T* native_pointer(std::uintptr_t address) noexcept {
  return reinterpret_cast<T*>(address);
}

std::uint32_t load_u32(const void* address) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, address, sizeof(value));
  return value;
}

void store_u32(void* address, std::uint32_t value) noexcept {
  std::memcpy(address, &value, sizeof(value));
}

void __fastcall unavailable_state_entry(void*, void*) noexcept {}

std::uint32_t __fastcall unavailable_query(void*, void*) noexcept {
  return 0;
}

std::uint32_t __fastcall unavailable_sequence(
    void*, void*, std::uint32_t) noexcept {
  return 0;
}

std::uint8_t __fastcall default_final_state(
    void* state, void* unused_edx, std::uint32_t saved_mode) noexcept {
  return run_battle_phase_state_machine(state, unused_edx, saved_mode);
}

std::uint32_t __stdcall default_read_saved_mode() noexcept {
  // 0x00497738 is represented by the host-wide state accessor when the
  // protected native image is not mapped. Reading the absolute address here
  // loses the value written by the load dialog in code-only mode.
  return state_flag();
}

void __stdcall default_write_saved_mode(std::uint32_t value) noexcept {
  set_state_flag(value);
}

void __stdcall default_clear_dismissed_flag() noexcept {
  *reinterpret_cast<std::uint8_t*>(kDismissedFlagAddress) = 0;
}

void* __stdcall default_fixed_window() noexcept {
  return *reinterpret_cast<void**>(kFixedWindowAddress);
}

void __fastcall default_enable_map_overlay(void* state, void* edx) noexcept {
  enable_map_picture_overlay(state, edx);
}

void __fastcall default_resume_active_session(void* state, void* edx) noexcept {
  (void)restore_saved_game_session(state, edx);
}

void __fastcall default_initialize_map_window(void* state, void* edx) noexcept {
  initialize_map_window(state, edx);
}

void __fastcall default_reset_session(void* state, void* edx) noexcept {
  initialize_fresh_game_session(state, edx);
}

std::uint32_t __fastcall default_query_pending_work(
    void* state, void*) noexcept {
  return load_u32(static_cast<const std::uint8_t*>(state) + 8U);
}

std::uint32_t __fastcall default_service_sequence(
    void* state, void* edx, std::uint32_t selector) noexcept {
  (void)selector;
  return process_sequence_control(state, edx);
}

void __fastcall default_load_weather(void* state, void* edx) noexcept {
  load_weather_resource(state);
  (void)edx;
}

void __fastcall default_draw_overlay(void* state, void* edx) noexcept {
  draw_map_picture_overlay(state, edx);
}

void __fastcall default_forward_receiver_pair(void* state, void* edx) noexcept {
  (void)forward_receiver_pair(state, edx);
}

void __fastcall default_render_notice(void* state, void* edx) noexcept {
  render_fixed_centered_fullscreen_text(state, edx);
}

std::uint32_t __fastcall default_activate_title_content(
    void* state, void* edx, std::uint32_t selector) noexcept {
  update_title_window_content(
      state, edx, static_cast<std::int32_t>(selector));
  return 0;
}

std::uint16_t __fastcall default_read_status_word(
    const void* state, void*) noexcept {
  return field_u16_compare_session_mode0(state);
}

void __fastcall default_initialize_map_render(void* state, void* edx) noexcept {
  initialize_map_render(state, edx);
}

void __fastcall default_refresh_map_viewport(void* state, void* edx) noexcept {
  refresh_map_viewport(state, edx);
}

std::int32_t __stdcall default_show_window(
    void* window, std::int32_t command) noexcept {
  return ::ShowWindow(static_cast<HWND>(window), command);
}

constexpr SessionLifecycleCleanupDependencies kDefaultDependencies = {
    &default_resume_active_session,
    &default_reset_session,
    &default_read_saved_mode,
    &default_write_saved_mode,
    &default_clear_dismissed_flag,
    &default_enable_map_overlay,
    &default_initialize_map_window,
    &default_query_pending_work,
    &default_service_sequence,
    &pump_window_message,
    &default_load_weather,
    &default_draw_overlay,
    &default_forward_receiver_pair,
    &default_render_notice,
    &default_activate_title_content,
    &default_read_status_word,
    &default_initialize_map_render,
    &default_show_window,
    &default_refresh_map_viewport,
    &default_final_state,
    &default_fixed_window,
};

SessionLifecycleCleanupDependencies dependencies = kDefaultDependencies;

}  // namespace

SessionLifecycleCleanupDependencies&
session_lifecycle_cleanup_dependencies() noexcept {
  return dependencies;
}

void reset_session_lifecycle_cleanup_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint8_t __fastcall run_session_lifecycle_cleanup(
    void* state, void*) noexcept {
  auto& hooks = dependencies;
  auto* const bytes = static_cast<std::uint8_t*>(state);
  const auto saved_mode = hooks.read_saved_mode();

  if (saved_mode != 0U) {
    hooks.resume_active_session(state, nullptr);
  } else {
    hooks.reset_session(state, nullptr);
  }

  hooks.clear_dismissed_flag();
  hooks.write_saved_mode(0U);
  hooks.enable_map_overlay(state, nullptr);
  hooks.initialize_map_window(state, nullptr);

  if (bytes[1] == 0U && saved_mode == 0U) {
    auto* const fixed_scene = native_pointer<void>(kFixedSceneAddress);
    for (;;) {
      const auto pending = hooks.query_pending_work(fixed_scene, nullptr);
      if (readable_runtime_trace_enabled()) {
        static std::uint32_t previous_pending = 0xffffffffU;
        static bool initialized = false;
        if (!initialized || pending != previous_pending) {
          std::fprintf(stderr, "sequence-pending-work value=%lu\n",
                       static_cast<unsigned long>(pending));
          std::fflush(stderr);
          previous_pending = pending;
          initialized = true;
        }
      }
      if (pending == 0U) break;
      (void)hooks.service_sequence(fixed_scene, nullptr, 0U);
      hooks.pump_message();
    }
  }

  hooks.load_weather(state, nullptr);
  hooks.draw_overlay(state, nullptr);
  hooks.forward_receiver_pair(state, nullptr);
  hooks.render_notice(state, nullptr);
  (void)hooks.activate_title_content(
      native_pointer<void>(kFixedTitleObjectAddress), nullptr, 1U);

  const auto status = hooks.read_status_word(
      native_pointer<const void>(kFixedStatusAddress), nullptr);
  if ((status & 0x8000U) != 0U) {
    hooks.initialize_map_render(state, nullptr);
    (void)hooks.show_window(hooks.fixed_window(), 8);
    store_u32(bytes + kViewportOffset, 0U);
    hooks.refresh_map_viewport(state, nullptr);
  }

  (void)hooks.finish_cleanup(state, nullptr, saved_mode);
  return bytes[1];
}

}  // namespace caocao::native
