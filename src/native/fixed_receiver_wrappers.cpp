#include <caocao/native/fixed_receiver_wrappers.hpp>

#include <caocao/native/avi_playback.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/map_picture_overlay.hpp>
#include <caocao/native/menu_state.hpp>
#include <caocao/native/micro_wrappers.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/native_message_dialog.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/native_object.hpp>
#include <caocao/native/object_storage_initialization.hpp>
#include <caocao/native/palette_transition.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/sequence_object_lifecycle.hpp>
#include <caocao/native/small_passthrough_wrappers.hpp>
#include <caocao/native/startup_scene_sequences.hpp>
#include <caocao/native/status_window_setup.hpp>
#include <caocao/native/startup_logo.hpp>
#include <caocao/native/trivial_calls.hpp>
#include <caocao/native/wrapper_helpers.hpp>
#include <caocao/native/window_hide_sequence.hpp>
#include <caocao/native/window_runtime.hpp>
#include <caocao/native/window_state.hpp>
#include <caocao/native/window_transition.hpp>

#include <cstdint>
#include <cstdio>
#include <windows.h>

namespace caocao::native {
void __fastcall release_memory_holder(void* holder) noexcept;

namespace {

void trace_runtime_step(unsigned step) noexcept {
  if (!readable_runtime_trace_enabled()) return;
  std::fputc('|', stderr);
  std::fputc('R', stderr);
  if (step >= 10U) {
    std::fputc(static_cast<int>('0' + step / 10U), stderr);
  }
  std::fputc(static_cast<int>('0' + step % 10U), stderr);
  std::fputc('|', stderr);
  std::fflush(stderr);
}

void run_renderer_finalize_no_op() noexcept {
  empty_cdecl_invoke_slot_1();
}

std::uint32_t exchange_renderer_handoff_value(
    std::uint32_t value) noexcept {
  return exchange_global(value);
}

std::uint32_t acknowledge_renderer_release_request() noexcept {
  return constant_invoke_slot_10();
}

void refresh_renderer_finalize_surface() noexcept {
  refresh_surface_rectangle();
}

void destroy_renderer_finalize_surfaces() noexcept {
  destroy_renderer_surfaces();
}

void terminate_renderer_finalize(std::uint32_t exit_code) noexcept {
  terminate_renderer(exit_code);
}

const FinalizeRendererStateDependencies kDefaultFinalizeRendererDependencies{
    &run_renderer_finalize_no_op,
    &exchange_renderer_handoff_value,
    &acknowledge_renderer_release_request,
    &refresh_renderer_finalize_surface,
    &destroy_renderer_finalize_surfaces,
    &terminate_renderer_finalize,
};

FinalizeRendererStateDependencies finalize_renderer_dependencies =
    kDefaultFinalizeRendererDependencies;

std::uint32_t __fastcall initialize_sequence_storage_adapter(
    void* receiver, void* unused_edx) noexcept {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      initialize_sequence_storage(receiver, unused_edx)));
}

std::uint32_t __fastcall initialize_object_storage_adapter(
    void* receiver, void* unused_edx) noexcept {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      initialize_object_storage(receiver, unused_edx)));
}

std::uint32_t __fastcall draw_map_picture_overlay_adapter(
    void* receiver, void* unused_edx) noexcept {
  draw_map_picture_overlay(receiver, unused_edx);
  return 0U;
}

std::uint32_t __fastcall initialize_text_composite_adapter(
    void* receiver, void*) noexcept {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      initialize_text_composite_run(receiver)));
}

std::uint32_t __fastcall destroy_text_composite_adapter(
    void* receiver, void*) noexcept {
  destroy_text_composite(receiver);
  return 0U;
}

std::uint32_t __cdecl unavailable_no_arg() noexcept {
  return 0;
}

std::uint32_t __cdecl unavailable_message(const char*, std::uint32_t) noexcept {
  return 0;
}

std::uint32_t __fastcall stop_direct_sound_adapter(
    void* receiver, void*) noexcept {
  stop_direct_sound_stop_direct_sound_adapter(static_cast<DirectSoundState*>(receiver));
  return 0;
}

std::uint32_t __fastcall destroy_native_subobject_adapter(
    void* receiver, void*) noexcept {
  destroy_subobject(receiver);
  return 0;
}

std::uint32_t __fastcall release_fixed_memory_adapter(
    void* receiver, void*) noexcept {
  release_memory_holder(receiver);
  return 0U;
}

std::uint32_t __cdecl show_native_message_adapter(
    const char* format, std::uint32_t value) noexcept {
  show_native_error_message(format, value);
  // 0x0042B540 immediately overwrites EAX after this call, so the native
  // MessageBoxA result is intentionally not observable there.
  return 0;
}

std::uint32_t __cdecl finish_palette_and_input_adapter() noexcept {
  refresh_selected_surface();
  return 0U;
}

std::uint32_t __cdecl release_renderer_surfaces_adapter() noexcept {
  destroy_renderer_surfaces();
  return 0U;
}

std::uint32_t __fastcall finalize_dialog_state(
    void* receiver, void*, std::uint32_t first,
    std::uint32_t second) noexcept {
  return finalize_renderer_state(receiver, nullptr, first, second);
}

std::uint32_t __cdecl exit_process_adapter(std::uint32_t value) noexcept {
  terminate_renderer(value);
  return 0U;
}

std::uint32_t __fastcall update_primary_settings(
    void* receiver, void*, std::uint32_t value) noexcept {
  set_window_content_visible(receiver, nullptr, value);
  return 0U;
}

std::uint32_t __fastcall dispatch_title_window_content_update(
    void* receiver, void*, std::uint32_t value) noexcept {
  update_title_window_content(
      receiver, nullptr, static_cast<std::int32_t>(value));
  return 0U;
}

std::uint32_t __cdecl update_menu_adapter(std::uint32_t value) noexcept {
  enable_game_menu(value);
  return 0U;
}

std::uint32_t __fastcall clear_status_window(
    void* receiver, void*) noexcept {
  set_low_four_bits(receiver, nullptr);
  return 0U;
}

std::uint32_t __cdecl finish_window_palette_adapter() noexcept {
  release_and_fade_loaded_palette();
  return 0U;
}

std::uint32_t __cdecl query_mode_three_adapter() noexcept {
  return configuration_byte_is_three() ? 1U : 0U;
}

std::uint32_t __cdecl restore_normal_window_adapter() noexcept {
  reset_session_window();
  return 0U;
}

std::uint32_t __fastcall close_fixed_dialogs_adapter(
    void* receiver, void*) noexcept {
  close_status_dialogs(receiver, nullptr);
  return 0U;
}

std::uint32_t __cdecl restore_window_layout_adapter() noexcept {
  reset_window_layout();
  return 0U;
}

std::uint32_t __cdecl hide_child_windows_adapter() noexcept {
  hide_fixed_window_sequence();
  return 0U;
}

std::uint32_t __fastcall stop_fixed_sound_adapter(
    void* receiver, void*) noexcept {
  stop_direct_sound_play_direct_sound(
      static_cast<DirectSoundState*>(receiver));
  return 0U;
}

std::uint32_t __cdecl close_fixed_video_adapter(std::uint32_t value) noexcept {
  return close_fixed_avi_player(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(value)));
}

std::uint32_t __cdecl restore_logo_adapter() noexcept {
  present_startup_logo();
  return 0U;
}

std::uint32_t __stdcall kill_timer_adapter(
    void* window, std::uint32_t timer_id) noexcept {
  return static_cast<std::uint32_t>(
      ::KillTimer(static_cast<HWND>(window), timer_id));
}

std::uint32_t __stdcall destroy_window_adapter(void* window) noexcept {
  return static_cast<std::uint32_t>(
      ::DestroyWindow(static_cast<HWND>(window)));
}

std::uint32_t __cdecl exit_game_adapter(std::uint32_t value) noexcept {
  return exit_dispatch_run_slot_1(value);
}

std::uint32_t __cdecl compact_primary_audio() noexcept {
  return invoke_fixed_default_compact_text();
}

std::uint32_t __cdecl compact_secondary_audio() noexcept {
  return invoke_fixed_default_wait();
}

std::uint32_t __cdecl pump_mouse_messages() noexcept {
  wait_for_cursor_interaction_end();
  return 0U;
}

std::uint32_t __cdecl configure_mci_audio(
    std::uint32_t first, std::uint32_t second, std::uint32_t third,
    std::uint32_t fourth, std::uint32_t fifth) noexcept {
  (void)play_avi(
      fixed_string_state().data(),
      reinterpret_cast<void*>(game_window_handle()),
      static_cast<std::uint16_t>(first), static_cast<std::int32_t>(second),
      static_cast<std::int32_t>(third), static_cast<std::int32_t>(fourth),
      0U, fifth);
  return 0U;
}

std::uint32_t __cdecl initialize_scene_layout(
    std::uint32_t value) noexcept {
  initialize_startup_logo_layout(static_cast<std::uint8_t>(value));
  return 0U;
}

constexpr FixedReceiverWrapperDependencies kDefaultDependencies = {
    &initialize_sequence_storage_adapter,
    &destroy_run_slot_1,
    &initialize_object_storage_adapter,
    &draw_map_picture_overlay_adapter,
    &initialize_text_composite_adapter,
    &destroy_text_composite_adapter,
    &initialize_test_terminate_default_chain,
    &stop_direct_sound_adapter,
    &destroy_native_subobject_adapter,
    &destroy_game_runtime,
    &release_fixed_memory_adapter,
    &release_fixed_memory_adapter,
    &release_fixed_memory_adapter,
    &release_fixed_memory_adapter,
    &release_fixed_memory_adapter,
    &release_fixed_memory_adapter,
    &release_fixed_memory_adapter,
    &release_fixed_memory_adapter,
    &release_fixed_memory_adapter,
    &release_fixed_memory_adapter,
    &show_native_message_adapter,
    &finish_palette_and_input_adapter,
    &release_renderer_surfaces_adapter,
    &finalize_dialog_state,
    &exit_process_adapter,
    &update_primary_settings,
    &dispatch_title_window_content_update,
    &update_menu_adapter,
    &clear_status_window,
    &finish_window_palette_adapter,
    &query_mode_three_adapter,
    &restore_normal_window_adapter,
    &close_fixed_dialogs_adapter,
    &restore_window_layout_adapter,
    &hide_child_windows_adapter,
    &destroy_system_close_audio,
    &terminate_cd_audio,
    &stop_fixed_sound_adapter,
    &close_fixed_video_adapter,
    &restore_logo_adapter,
    &kill_timer_adapter,
    &destroy_window_adapter,
    &exit_game_adapter,
    &compact_primary_audio,
    &compact_secondary_audio,
    &pump_mouse_messages,
    &configure_mci_audio,
    &initialize_scene_layout,
    &destroy_game_runtime,
};

FixedReceiverWrapperDependencies dependencies = kDefaultDependencies;

void* fixed_receiver(std::uintptr_t address) noexcept {
  return reinterpret_cast<void*>(address);
}

}  // namespace

FixedReceiverWrapperDependencies&
fixed_receiver_wrapper_dependencies() noexcept {
  return dependencies;
}

void reset_fixed_receiver_wrapper_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

FinalizeRendererStateDependencies&
finalize_renderer_state_dependencies() noexcept {
  return finalize_renderer_dependencies;
}

void reset_finalize_renderer_state_dependencies() noexcept {
  finalize_renderer_dependencies = kDefaultFinalizeRendererDependencies;
}

std::uint32_t __fastcall finalize_renderer_state(
    void* receiver, void*, std::uint32_t exit_code,
    std::uint32_t release_surfaces) noexcept {
  (void)receiver;
  auto& hooks = finalize_renderer_state_dependencies();
  hooks.run_entry_no_op();
  (void)hooks.exchange_handoff_value(renderer_handoff_value());
  const auto flags = renderer_finalization_flags();
  if ((flags & 4U) != 0U) {
    (void)hooks.acknowledge_release_request();
  }
  if ((flags & 8U) != 0U) {
    hooks.refresh_surface();
    if (release_surfaces != 0U) hooks.release_surfaces();
  }
  hooks.terminate(exit_code);
  return 0;
}

std::uint32_t __cdecl initialize_fixed_run_slot_1() noexcept {
  return fixed_receiver_wrapper_dependencies().initialize_fixed_receiver_wrapper_dependencies_slot_1(
      fixed_receiver(0x00492F90U), nullptr);
}

std::uint32_t __cdecl destroy_fixed_run_slot_1() noexcept {
  return fixed_receiver_wrapper_dependencies().destroy_fixed_receiver_wrapper_dependencies_slot_1(
      fixed_receiver(0x00492F90U), nullptr);
}

std::uint32_t __cdecl initialize_fixed_run_slot_2() noexcept {
  return fixed_receiver_wrapper_dependencies().initialize_fixed_receiver_wrapper_dependencies_slot_2(
      fixed_receiver(0x004B3D08U), nullptr);
}

std::uint32_t __cdecl destroy_fixed_run_slot_2() noexcept {
  return fixed_receiver_wrapper_dependencies().destroy_fixed_receiver_wrapper_dependencies_slot_2(
      fixed_receiver(0x004B3D08U), nullptr);
}

std::uint32_t __cdecl initialize_fixed_run_slot_3() noexcept {
  return fixed_receiver_wrapper_dependencies().initialize_fixed_receiver_wrapper_dependencies_slot_3(
      fixed_receiver(0x004B5E98U), nullptr);
}

std::uint32_t __cdecl destroy_fixed_run_slot_3() noexcept {
  return fixed_receiver_wrapper_dependencies().destroy_fixed_receiver_wrapper_dependencies_slot_3(
      fixed_receiver(0x004B5E98U), nullptr);
}

std::uint32_t __cdecl initialize_fixed_run_slot_4() noexcept {
  return fixed_receiver_wrapper_dependencies().initialize_fixed_receiver_wrapper_dependencies_slot_4(
      fixed_receiver(0x004B69B8U), nullptr);
}

std::uint32_t __cdecl destroy_fixed_run_slot_4() noexcept {
  return fixed_receiver_wrapper_dependencies().destroy_fixed_receiver_wrapper_dependencies_slot_4(
      fixed_receiver(0x004B69B0U), nullptr);
}

std::uint32_t __cdecl destroy_fixed_run_slot_5() noexcept {
  return fixed_receiver_wrapper_dependencies().destroy_fixed_receiver_wrapper_dependencies_slot_5(
      fixed_receiver(0x004B6CC8U), nullptr);
}

std::uint32_t __cdecl invoke_fixed_one() noexcept {
  return fixed_receiver_wrapper_dependencies().invoke(1U);
}

std::uint32_t __cdecl release_final_memory_holders() noexcept {
  auto& hooks = fixed_receiver_wrapper_dependencies();
  auto result = hooks.release_fixed_receiver_wrapper_dependencies_slot_8(
      fixed_receiver(0x004AE4A8U), nullptr);
  result = hooks.release_fixed_receiver_wrapper_dependencies_slot_9(
      fixed_receiver(0x004AAB80U), nullptr);
  return hooks.release_fixed_receiver_wrapper_dependencies_slot_10(
      fixed_receiver(0x004AEB38U), nullptr);
}

std::uint32_t __cdecl release_memory_holders() noexcept {
  auto& hooks = fixed_receiver_wrapper_dependencies();
  trace_runtime_step(20U);
  auto result = hooks.release_fixed_receiver_wrapper_dependencies_slot_1(
      fixed_receiver(0x004AF478U), nullptr);
  trace_runtime_step(21U);
  result = hooks.release_fixed_receiver_wrapper_dependencies_slot_2(
      fixed_receiver(0x004A1110U), nullptr);
  trace_runtime_step(22U);
  result = hooks.release_fixed_receiver_wrapper_dependencies_slot_3(
      fixed_receiver(0x004AAB68U), nullptr);
  trace_runtime_step(23U);
  result = hooks.release_fixed_receiver_wrapper_dependencies_slot_4(
      fixed_receiver(0x004AF4A8U), nullptr);
  trace_runtime_step(24U);
  result = hooks.release_fixed_receiver_wrapper_dependencies_slot_5(
      fixed_receiver(0x004AE4C8U), nullptr);
  trace_runtime_step(25U);
  result = hooks.release_fixed_receiver_wrapper_dependencies_slot_6(
      fixed_receiver(0x004AF490U), nullptr);
  trace_runtime_step(26U);
  result = hooks.release_fixed_receiver_wrapper_dependencies_slot_7(
      fixed_receiver(0x004AEB50U), nullptr);
  trace_runtime_step(27U);
  result = release_final_memory_holders();
  trace_runtime_step(28U);
  return result;
}

std::uint32_t __cdecl release_renderer_state(
    std::uint32_t message_value) noexcept {
  auto& hooks = fixed_receiver_wrapper_dependencies();
  auto result = hooks.show_message(
      reinterpret_cast<const char*>(
          static_cast<std::uintptr_t>(0x0048C778U)),
      message_value);
  result = hooks.finish_palette_and_input();
  result = release_memory_holders();
  result = hooks.finalize_fixed_fixed_receiver_wrapper_dependencies(
      fixed_receiver(0x004BCBC4U), nullptr, 0U, 1U);
  result = hooks.release_renderer_surfaces();
  return hooks.exit_process(0U);
}

std::uint32_t __cdecl destroy_game_runtime(
    std::uint32_t mode) noexcept {
  auto& hooks = fixed_receiver_wrapper_dependencies();
  const auto window = static_cast<std::uint32_t>(game_window_handle());

  trace_runtime_step(1U);
  auto result = hooks.update_fixed_receiver_wrapper_dependencies_slot_1(
      fixed_receiver(0x004B6A98U), nullptr, 0U);
  trace_runtime_step(2U);
  result = hooks.update_fixed_receiver_wrapper_dependencies_slot_2(
      fixed_receiver(0x004B6BC0U), nullptr, 0U);
  trace_runtime_step(3U);
  result = hooks.update_menu(0U);
  trace_runtime_step(4U);
  result = hooks.clear_fixed_fixed_receiver_wrapper_dependencies(
      fixed_receiver(0x00496F38U), nullptr);
  trace_runtime_step(5U);
  result = hooks.finish_window_palette();
  trace_runtime_step(6U);
  result = hooks.query_mode_three();
  if (result != 0U) {
    result = hooks.restore_normal_window();
  }
  result = hooks.close_fixed_dialogs(
      fixed_receiver(0x00496F38U), nullptr);
  trace_runtime_step(7U);
  result = hooks.restore_window_layout();
  result = hooks.hide_child_windows();
  trace_runtime_step(8U);
  result = hooks.close_fixed_fixed_receiver_wrapper_dependencies(
      fixed_receiver(0x004B69B8U), nullptr);
  result = hooks.close_cd_fixed(
      fixed_receiver(0x004B69B8U), nullptr);
  result = hooks.stop_fixed_sound(
      fixed_receiver(0x004B69B0U), nullptr);
  result = hooks.close_fixed_video(window);
  trace_runtime_step(9U);
  if (mode != 0U) {
    result = hooks.restore_logo();
  }
  trace_runtime_step(10U);
  result = release_memory_holders();
  trace_runtime_step(11U);
  result = hooks.kill_timer(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(window)), 999U);
  result = hooks.release_renderer_surfaces();
  result = hooks.destroy_window(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(window)));
  trace_runtime_step(12U);
  return hooks.exit_game(0U);
}

std::uint32_t __cdecl select_startup_scene(
    std::uint32_t mode) noexcept {
  auto& hooks = fixed_receiver_wrapper_dependencies();

  auto result = hooks.compact_fixed_fixed_receiver_wrapper_dependencies_slot_1();
  result = hooks.compact_fixed_fixed_receiver_wrapper_dependencies_slot_2();
  result = hooks.stop_fixed_sound(
      fixed_receiver(0x004B69B0U), nullptr);
  result = hooks.close_fixed_fixed_receiver_wrapper_dependencies(
      fixed_receiver(0x004B69B8U), nullptr);
  result = hooks.pump_mouse();
  result = hooks.finish_palette_and_input();
  result = hooks.configure_fixed_mci(2U, 0U, 0U, 0U, 0U);
  result = hooks.initialize_scene_fixed_receiver_wrapper_dependencies(mode & 0xFFU);
  return hooks.destroy_runtime(0U);
}

}  // namespace caocao::native
