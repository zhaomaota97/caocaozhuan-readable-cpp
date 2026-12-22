#include <caocao/native/fixed_receiver_wrappers.hpp>

#include <caocao/native/direct_sound.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/micro_wrappers.hpp>
#include <caocao/native/native_message_dialog.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/small_passthrough_wrappers.hpp>
#include <caocao/native/trivial_calls.hpp>
#include <caocao/native/window_runtime.hpp>
#include <caocao/native/window_state.hpp>

#include <cstdint>
#include <windows.h>

namespace caocao::native {
namespace {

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

std::uint32_t __fastcall unavailable_method(void*, void*) noexcept {
  return 0;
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
  using RawEntry = std::uint32_t(__fastcall*)(void*, void*);
  return reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x0047F9B6U))(receiver, nullptr);
}

std::uint32_t __cdecl show_native_message_adapter(
    const char* format, std::uint32_t value) noexcept {
  show_native_error_message(format, value);
  // 0x0042B540 immediately overwrites EAX after this call, so the native
  // MessageBoxA result is intentionally not observable there.
  return 0;
}

std::uint32_t __cdecl finish_palette_and_input_adapter() noexcept {
  using RawEntry = std::uint32_t(__cdecl*)();
  return reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x0041E68FU))();
}

std::uint32_t __cdecl release_renderer_surfaces_adapter() noexcept {
  using RawEntry = std::uint32_t(__cdecl*)();
  return reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x0047D107U))();
}

std::uint32_t __fastcall finalize_fixed_4bcbc4_adapter(
    void* receiver, void*, std::uint32_t first,
    std::uint32_t second) noexcept {
  return finalize_renderer_state(receiver, nullptr, first, second);
}

std::uint32_t __cdecl exit_process_adapter(std::uint32_t value) noexcept {
  using RawEntry = std::uint32_t(__cdecl*)(std::uint32_t);
  return reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x0047F304U))(value);
}

std::uint32_t __fastcall update_fixed_4b6a98_adapter(
    void* receiver, void*, std::uint32_t value) noexcept {
  using RawEntry = std::uint32_t(__thiscall*)(void*, std::uint32_t);
  return reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x00475E67U))(receiver, value);
}

std::uint32_t __fastcall update_fixed_4b6bc0_adapter(
    void* receiver, void*, std::uint32_t value) noexcept {
  update_title_window_content(
      receiver, nullptr, static_cast<std::int32_t>(value));
  return 0U;
}

std::uint32_t __cdecl update_menu_adapter(std::uint32_t value) noexcept {
  using RawEntry = std::uint32_t(__cdecl*)(std::uint32_t);
  return reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x004759BCU))(value);
}

std::uint32_t __fastcall clear_fixed_496f38_adapter(
    void* receiver, void*) noexcept {
  using RawEntry = std::uint32_t(__fastcall*)(void*, void*);
  return reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x0041A0C0U))(receiver, nullptr);
}

std::uint32_t __cdecl finish_window_palette_adapter() noexcept {
  using RawEntry = std::uint32_t(__cdecl*)();
  return reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x0041E5C2U))();
}

std::uint32_t __cdecl query_mode_three_adapter() noexcept {
  using RawEntry = std::uint32_t(__cdecl*)();
  return reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x0040B922U))();
}

std::uint32_t __cdecl restore_normal_window_adapter() noexcept {
  reset_session_window();
  return 0U;
}

std::uint32_t __fastcall close_fixed_dialogs_adapter(
    void* receiver, void*) noexcept {
  using RawEntry = std::uint32_t(__fastcall*)(void*, void*);
  return reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x00419FE2U))(receiver, nullptr);
}

std::uint32_t __cdecl restore_window_layout_adapter() noexcept {
  using RawEntry = std::uint32_t(__cdecl*)();
  return reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x0047B4F7U))();
}

std::uint32_t __cdecl hide_child_windows_adapter() noexcept {
  using RawEntry = std::uint32_t(__cdecl*)();
  return reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x004607FFU))();
}

std::uint32_t __fastcall stop_fixed_sound_adapter(
    void* receiver, void*) noexcept {
  using RawEntry = std::uint32_t(__fastcall*)(void*, void*);
  return reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x00474652U))(receiver, nullptr);
}

std::uint32_t __cdecl close_fixed_video_adapter(std::uint32_t value) noexcept {
  using RawEntry = std::uint32_t(__cdecl*)(std::uint32_t);
  return reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x0041F80DU))(value);
}

std::uint32_t __cdecl restore_logo_adapter() noexcept {
  using RawEntry = std::uint32_t(__cdecl*)();
  return reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x0042B6B2U))();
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
  using RawEntry = std::uint32_t(__cdecl*)(std::uint32_t);
  return reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x00481630U))(value);
}

std::uint32_t __cdecl compact_fixed_476870_adapter() noexcept {
  using RawEntry = std::uint32_t(__cdecl*)();
  return reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x00476870U))();
}

std::uint32_t __cdecl compact_fixed_476882_adapter() noexcept {
  using RawEntry = std::uint32_t(__cdecl*)();
  return reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x00476882U))();
}

std::uint32_t __cdecl pump_mouse_42c600_adapter() noexcept {
  using RawEntry = std::uint32_t(__cdecl*)();
  return reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x0042C600U))();
}

std::uint32_t __cdecl configure_fixed_mci_41f862_adapter(
    std::uint32_t first, std::uint32_t second, std::uint32_t third,
    std::uint32_t fourth, std::uint32_t fifth) noexcept {
  using RawEntry = std::uint32_t(__cdecl*)(
      std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
      std::uint32_t);
  return reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x0041F862U))(
          first, second, third, fourth, fifth);
}

std::uint32_t __cdecl initialize_scene_431290_adapter(
    std::uint32_t value) noexcept {
  using RawEntry = std::uint32_t(__cdecl*)(std::uint32_t);
  return reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x00431290U))(value);
}

constexpr FixedReceiverWrapperDependencies kDefaultDependencies = {
    &unavailable_method,
    &unavailable_method,
    &unavailable_method,
    &unavailable_method,
    &unavailable_method,
    &unavailable_method,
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
    &finalize_fixed_4bcbc4_adapter,
    &exit_process_adapter,
    &update_fixed_4b6a98_adapter,
    &update_fixed_4b6bc0_adapter,
    &update_menu_adapter,
    &clear_fixed_496f38_adapter,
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
    &compact_fixed_476870_adapter,
    &compact_fixed_476882_adapter,
    &pump_mouse_42c600_adapter,
    &configure_fixed_mci_41f862_adapter,
    &initialize_scene_431290_adapter,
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
  auto result = hooks.release_fixed_receiver_wrapper_dependencies_slot_1(
      fixed_receiver(0x004AF478U), nullptr);
  result = hooks.release_fixed_receiver_wrapper_dependencies_slot_2(
      fixed_receiver(0x004A1110U), nullptr);
  result = hooks.release_fixed_receiver_wrapper_dependencies_slot_3(
      fixed_receiver(0x004AAB68U), nullptr);
  result = hooks.release_fixed_receiver_wrapper_dependencies_slot_4(
      fixed_receiver(0x004AF4A8U), nullptr);
  result = hooks.release_fixed_receiver_wrapper_dependencies_slot_5(
      fixed_receiver(0x004AE4C8U), nullptr);
  result = hooks.release_fixed_receiver_wrapper_dependencies_slot_6(
      fixed_receiver(0x004AF490U), nullptr);
  result = hooks.release_fixed_receiver_wrapper_dependencies_slot_7(
      fixed_receiver(0x004AEB50U), nullptr);
  return release_final_memory_holders();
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

  auto result = hooks.update_fixed_receiver_wrapper_dependencies_slot_1(
      fixed_receiver(0x004B6A98U), nullptr, 0U);
  result = hooks.update_fixed_receiver_wrapper_dependencies_slot_2(
      fixed_receiver(0x004B6BC0U), nullptr, 0U);
  result = hooks.update_menu(0U);
  result = hooks.clear_fixed_fixed_receiver_wrapper_dependencies(
      fixed_receiver(0x00496F38U), nullptr);
  result = hooks.finish_window_palette();
  result = hooks.query_mode_three();
  if (result != 0U) {
    result = hooks.restore_normal_window();
  }
  result = hooks.close_fixed_dialogs(
      fixed_receiver(0x00496F38U), nullptr);
  result = hooks.restore_window_layout();
  result = hooks.hide_child_windows();
  result = hooks.close_fixed_fixed_receiver_wrapper_dependencies(
      fixed_receiver(0x004B69B8U), nullptr);
  result = hooks.close_cd_fixed(
      fixed_receiver(0x004B69B8U), nullptr);
  result = hooks.stop_fixed_sound(
      fixed_receiver(0x004B69B0U), nullptr);
  result = hooks.close_fixed_video(window);
  if (mode != 0U) {
    result = hooks.restore_logo();
  }
  result = release_memory_holders();
  result = hooks.kill_timer(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(window)), 999U);
  result = hooks.release_renderer_surfaces();
  result = hooks.destroy_window(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(window)));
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
