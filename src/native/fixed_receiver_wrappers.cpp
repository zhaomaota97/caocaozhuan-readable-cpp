#include <caocao/native/fixed_receiver_wrappers.hpp>

#include <caocao/native/direct_sound.hpp>
#include <caocao/native/native_message_dialog.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/window_state.hpp>

#include <cstdint>
#include <windows.h>

namespace caocao::native {
namespace {

std::uint32_t __fastcall unavailable_method(void*, void*) noexcept {
  return 0;
}

std::uint32_t __cdecl unavailable_value(std::uint32_t) noexcept {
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
  stop_direct_sound_47463f(static_cast<DirectSoundState*>(receiver));
  return 0;
}

std::uint32_t __fastcall destroy_native_subobject_adapter(
    void* receiver, void*) noexcept {
  destroy_subobject_40e1f0(receiver);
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
  show_native_error_message_474bd7(format, value);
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
  using RawEntry = std::uint32_t(__thiscall*)(
      void*, std::uint32_t, std::uint32_t);
  return reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x00480538U))(receiver, first, second);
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
  using RawEntry = std::uint32_t(__thiscall*)(void*, std::uint32_t);
  return reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x00476176U))(receiver, value);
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
  using RawEntry = std::uint32_t(__cdecl*)();
  return reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x004764B8U))();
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

std::uint32_t __fastcall close_fixed_4b69b8_adapter(
    void* receiver, void*) noexcept {
  using RawEntry = std::uint32_t(__fastcall*)(void*, void*);
  return reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x00474619U))(receiver, nullptr);
}

std::uint32_t __fastcall close_cd_fixed_4b69b8_adapter(
    void* receiver, void*) noexcept {
  using RawEntry = std::uint32_t(__fastcall*)(void*, void*);
  return reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x0047443FU))(receiver, nullptr);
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
    &unavailable_method,
    &stop_direct_sound_adapter,
    &destroy_native_subobject_adapter,
    &unavailable_value,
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
    &close_fixed_4b69b8_adapter,
    &close_cd_fixed_4b69b8_adapter,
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
    &destroy_game_runtime_42b5f0,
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

std::uint32_t __cdecl initialize_fixed_492f90_4109bf() noexcept {
  return fixed_receiver_wrapper_dependencies().initialize_492f90_418a30(
      fixed_receiver(0x00492F90U), nullptr);
}

std::uint32_t __cdecl destroy_fixed_492f90_4109e0() noexcept {
  return fixed_receiver_wrapper_dependencies().destroy_492f90_418a10(
      fixed_receiver(0x00492F90U), nullptr);
}

std::uint32_t __cdecl initialize_fixed_4b3d08_449a9f() noexcept {
  return fixed_receiver_wrapper_dependencies().initialize_4b3d08_44f8a0(
      fixed_receiver(0x004B3D08U), nullptr);
}

std::uint32_t __cdecl destroy_fixed_4b3d08_449c9f() noexcept {
  return fixed_receiver_wrapper_dependencies().destroy_4b3d08_44a2fc(
      fixed_receiver(0x004B3D08U), nullptr);
}

std::uint32_t __cdecl initialize_fixed_4b5e98_45e66a() noexcept {
  return fixed_receiver_wrapper_dependencies().initialize_4b5e98_45f6b0(
      fixed_receiver(0x004B5E98U), nullptr);
}

std::uint32_t __cdecl destroy_fixed_4b5e98_45e68b() noexcept {
  return fixed_receiver_wrapper_dependencies().destroy_4b5e98_45f720(
      fixed_receiver(0x004B5E98U), nullptr);
}

std::uint32_t __cdecl initialize_fixed_4b69b8_474380() noexcept {
  return fixed_receiver_wrapper_dependencies().initialize_4b69b8_4743ce(
      fixed_receiver(0x004B69B8U), nullptr);
}

std::uint32_t __cdecl destroy_fixed_4b69b0_4743bf() noexcept {
  return fixed_receiver_wrapper_dependencies().destroy_4b69b0_47463f(
      fixed_receiver(0x004B69B0U), nullptr);
}

std::uint32_t __cdecl destroy_fixed_4b6cc8_479155() noexcept {
  return fixed_receiver_wrapper_dependencies().destroy_4b6cc8_40e1f0(
      fixed_receiver(0x004B6CC8U), nullptr);
}

std::uint32_t __cdecl invoke_fixed_one_42b7b7() noexcept {
  return fixed_receiver_wrapper_dependencies().invoke_42b5f0(1U);
}

std::uint32_t __cdecl release_final_memory_holders_42b5cd() noexcept {
  auto& hooks = fixed_receiver_wrapper_dependencies();
  auto result = hooks.release_4ae4a8_47f9b6(
      fixed_receiver(0x004AE4A8U), nullptr);
  result = hooks.release_4aab80_47f9b6(
      fixed_receiver(0x004AAB80U), nullptr);
  return hooks.release_4aeb38_47f9b6(
      fixed_receiver(0x004AEB38U), nullptr);
}

std::uint32_t __cdecl release_memory_holders_42b57d() noexcept {
  auto& hooks = fixed_receiver_wrapper_dependencies();
  auto result = hooks.release_4af478_47f9b6(
      fixed_receiver(0x004AF478U), nullptr);
  result = hooks.release_4a1110_47f9b6(
      fixed_receiver(0x004A1110U), nullptr);
  result = hooks.release_4aab68_47f9b6(
      fixed_receiver(0x004AAB68U), nullptr);
  result = hooks.release_4af4a8_47f9b6(
      fixed_receiver(0x004AF4A8U), nullptr);
  result = hooks.release_4ae4c8_47f9b6(
      fixed_receiver(0x004AE4C8U), nullptr);
  result = hooks.release_4af490_47f9b6(
      fixed_receiver(0x004AF490U), nullptr);
  result = hooks.release_4aeb50_47f9b6(
      fixed_receiver(0x004AEB50U), nullptr);
  return release_final_memory_holders_42b5cd();
}

std::uint32_t __cdecl release_renderer_state_42b540(
    std::uint32_t message_value) noexcept {
  auto& hooks = fixed_receiver_wrapper_dependencies();
  auto result = hooks.show_message_474bd7(
      reinterpret_cast<const char*>(
          static_cast<std::uintptr_t>(0x0048C778U)),
      message_value);
  result = hooks.finish_palette_and_input_41e68f();
  result = release_memory_holders_42b57d();
  result = hooks.finalize_fixed_4bcbc4_480538(
      fixed_receiver(0x004BCBC4U), nullptr, 0U, 1U);
  result = hooks.release_renderer_surfaces_47d107();
  return hooks.exit_process_47f304(0U);
}

std::uint32_t __cdecl destroy_game_runtime_42b5f0(
    std::uint32_t mode) noexcept {
  auto& hooks = fixed_receiver_wrapper_dependencies();
  const auto window = static_cast<std::uint32_t>(game_window_handle_4b6a68());

  auto result = hooks.update_4b6a98_475e67(
      fixed_receiver(0x004B6A98U), nullptr, 0U);
  result = hooks.update_4b6bc0_476176(
      fixed_receiver(0x004B6BC0U), nullptr, 0U);
  result = hooks.update_menu_4759bc(0U);
  result = hooks.clear_fixed_496f38_41a0c0(
      fixed_receiver(0x00496F38U), nullptr);
  result = hooks.finish_window_palette_41e5c2();
  result = hooks.query_mode_three_40b922();
  if (result != 0U) {
    result = hooks.restore_normal_window_4764b8();
  }
  result = hooks.close_fixed_dialogs_496f38_419fe2(
      fixed_receiver(0x00496F38U), nullptr);
  result = hooks.restore_window_layout_47b4f7();
  result = hooks.hide_child_windows_4607ff();
  result = hooks.close_fixed_4b69b8_474619(
      fixed_receiver(0x004B69B8U), nullptr);
  result = hooks.close_cd_fixed_4b69b8_47443f(
      fixed_receiver(0x004B69B8U), nullptr);
  result = hooks.stop_fixed_sound_4b69b0_474652(
      fixed_receiver(0x004B69B0U), nullptr);
  result = hooks.close_fixed_video_41f80d(window);
  if (mode != 0U) {
    result = hooks.restore_logo_42b6b2();
  }
  result = release_memory_holders_42b57d();
  result = hooks.kill_timer(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(window)), 999U);
  result = hooks.release_renderer_surfaces_47d107();
  result = hooks.destroy_window(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(window)));
  return hooks.exit_game_481630(0U);
}

std::uint32_t __cdecl select_startup_scene_42b7c6(
    std::uint32_t mode) noexcept {
  auto& hooks = fixed_receiver_wrapper_dependencies();

  auto result = hooks.compact_fixed_476870();
  result = hooks.compact_fixed_476882();
  result = hooks.stop_fixed_sound_4b69b0_474652(
      fixed_receiver(0x004B69B0U), nullptr);
  result = hooks.close_fixed_4b69b8_474619(
      fixed_receiver(0x004B69B8U), nullptr);
  result = hooks.pump_mouse_42c600();
  result = hooks.finish_palette_and_input_41e68f();
  result = hooks.configure_fixed_mci_41f862(2U, 0U, 0U, 0U, 0U);
  result = hooks.initialize_scene_431290(mode & 0xFFU);
  return hooks.destroy_runtime_42b5f0(0U);
}

}  // namespace caocao::native
