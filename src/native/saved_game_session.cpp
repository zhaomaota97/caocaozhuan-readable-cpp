#include <caocao/native/saved_game_session.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/micro_wrappers.hpp>
#include <caocao/native/session_initialization.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kTextSurface = 0x00492F38U;
constexpr std::uintptr_t kFixedScene = 0x00492F90U;
constexpr std::uintptr_t kLogoResource = 0x004AAB68U;
constexpr std::uintptr_t kFixedMenuText = 0x004B0758U;
constexpr std::uintptr_t kGameWindowSlot = 0x004B6A68U;
constexpr std::uintptr_t kDirectSoundReceiver = 0x004B69B0U;
constexpr std::uintptr_t kDirectSoundState = 0x004B69B8U;
constexpr std::uintptr_t kFixedStatus = 0x004B0770U;
constexpr std::uintptr_t kFixedMap = 0x004B4250U;
constexpr std::uintptr_t kFixedTiming = 0x004B1B18U;
constexpr std::uintptr_t kBattleStateMarker = 0x004B4234U;
constexpr std::uintptr_t kMapStateMarker = 0x004B4230U;
constexpr std::uintptr_t kUnitBase = 0x004B2C50U;
constexpr std::size_t kUnitStride = 0x24U;
constexpr std::size_t kUnitCount = 0x73U;
constexpr const char* kLogoPath = "LOGO.E5";

template <typename T>
T* native_pointer(std::uintptr_t address) noexcept {
  return reinterpret_cast<T*>(address);
}

const void* native_const_pointer(std::uintptr_t address) noexcept {
  return reinterpret_cast<const void*>(address);
}

std::uint32_t load_u32(const void* address) noexcept {
  std::uint32_t value = 0U;
  std::memcpy(&value, address, sizeof(value));
  return value;
}

void store_u32(void* address, std::uint32_t value) noexcept {
  std::memcpy(address, &value, sizeof(value));
}

void* unit_record(std::size_t index) noexcept {
  return native_pointer<void>(kUnitBase + index * kUnitStride);
}

void __fastcall default_object_entry(void*, void*) noexcept {}

void __fastcall default_object_value_entry(
    void*, void*, std::uint32_t) noexcept {}

void __cdecl default_cdecl_value_entry(std::uint32_t) noexcept {}
void __cdecl default_void_entry() noexcept {}

void __cdecl default_clear_battle_state_marker() noexcept {
  *native_pointer<std::uint8_t>(kBattleStateMarker) = 0U;
}

void __cdecl default_clear_map_state_marker() noexcept {
  *native_pointer<std::uint8_t>(kMapStateMarker) = 0U;
}

std::uint16_t __fastcall default_status_word(
    const void* object, void*) noexcept {
  std::uint16_t value = 0U;
  std::memcpy(&value, object, sizeof(value));
  return value;
}

std::uint8_t __fastcall default_read_configuration(
    const void* record, void*) noexcept {
  return static_cast<const std::uint8_t*>(record)[0x0CU];
}

std::uint8_t __fastcall default_read_direct_sound_state(
    const void* object, void*) noexcept {
  return static_cast<const std::uint8_t*>(object)[4U];
}

std::uint32_t __cdecl default_read_session_mode_marker() noexcept {
  std::uint32_t value = 0U;
  std::memcpy(&value, reinterpret_cast<const void*>(0x0048BAECU),
              sizeof(value));
  return value;
}

void* __stdcall default_fixed_game_window() noexcept {
  return *reinterpret_cast<void**>(kGameWindowSlot);
}

std::int32_t __stdcall default_get_client_rect(
    void*, SessionRect* rectangle) noexcept {
  *rectangle = {};
  return 1;
}

void* __fastcall default_resource_data(
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t) noexcept {
  static std::array<std::uint8_t, 0xC80U> data{};
  return data.data();
}

void __fastcall default_open_logo_resource(
    void*, void*, const void*) noexcept {}

std::uint32_t __fastcall default_decode_logo_resource(
    void*, void*, std::uint32_t size, void*) noexcept {
  return size;
}

void __cdecl default_menu_bar(
    std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::int32_t,
    std::int32_t, std::int32_t, const void*, std::int32_t) noexcept {}

void __cdecl default_splash_text(
    SessionRect*, std::uint32_t, std::uint32_t, const void*, std::int32_t,
    std::int32_t, std::int32_t) noexcept {}

void __fastcall default_select_configured_name(
    void*, void*, std::uint16_t* output, std::uint32_t) noexcept {
  *output = 0U;
}

void __fastcall default_map_camera(
    void*, void*, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t) noexcept {}

void __fastcall default_map_origin(
    void*, void*, std::uint8_t, std::uint8_t) noexcept {}

void* __stdcall default_activate_window(void* window) noexcept {
  return ::SetActiveWindow(static_cast<HWND>(window));
}

std::int32_t __stdcall default_update_window(void* window) noexcept {
  return ::UpdateWindow(static_cast<HWND>(window));
}

std::uint32_t __fastcall default_destroy_action_record(
    void* record, void*) noexcept {
  return destroy_action_record(static_cast<std::uint32_t*>(record));
}

void __fastcall default_set_direct_sound_state(
    void* state, void*, std::uint32_t value) noexcept {
  (void)forward_default_forward_audio(state, nullptr, value);
}

SavedGameSessionDependencies make_default_dependencies() noexcept {
  const auto fresh = fresh_game_session_default_dependencies();
  return {
    fresh.clear_action_record,
    fresh.toggle_status_ui,
    fresh.update_game_window_cursor,
    fresh.initialize_direct_sound_receiver,
    fresh.prepare_direct_sound_receiver,
    fresh.set_direct_sound_mode,
    fresh.close_action_dialog,
    fresh.set_notice_text_from_record,
    fresh.clear_fixed_battle_flag,
    &default_clear_battle_state_marker,
    fresh.refresh_surface_rectangle,
    fresh.load_palette_resource,
    fresh.draw_menu_bar,
    fresh.set_text_surface_state,
    fresh.set_text_surface_color,
    fresh.draw_splash_text,
    fresh.restore_loaded_palette,
    &default_read_session_mode_marker,
    fresh.set_session_resource_mode,
    fresh.resource_data,
    fresh.open_logo_resource,
    fresh.decode_logo_resource,
    fresh.close_logo_resource,
    fresh.draw_surface_bitmap,
    fresh.fixed_game_window,
    fresh.get_client_rect,
    fresh.wait_map_resource_thread,
    fresh.initialize_hex_map_surface,
    fresh.release_and_fade_loaded_palette,
    fresh.initialize_map_camera,
    fresh.restore_window_frame,
    fresh.read_status_word,
    fresh.maximize_game_window,
    &default_clear_map_state_marker,
    fresh.read_configuration,
    fresh.prepare_action_movement_image,
    fresh.retain_render_frame,
    fresh.enable_game_menu,
    fresh.select_configured_unit_name,
    fresh.set_map_origin,
    fresh.copy_map_words,
    fresh.refresh_map_region,
    fresh.release_render_frame,
    fresh.drain_renderer_messages,
    fresh.prepare_direct_sound_receiver,
    &default_read_direct_sound_state,
    &default_set_direct_sound_state,
    fresh.set_timing_deadline,
    fresh.wait_for_timing,
    &default_activate_window,
    &default_update_window,
    &default_destroy_action_record,
  };
}

SavedGameSessionDependencies kDefaultDependencies = make_default_dependencies();

SavedGameSessionDependencies dependencies = kDefaultDependencies;

}  // namespace

SavedGameSessionDependencies& saved_game_session_dependencies() noexcept {
  return dependencies;
}

void reset_saved_game_session_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall restore_saved_game_session(void* state, void*) noexcept {
  auto& hooks = dependencies;
  auto* const bytes = static_cast<std::uint8_t*>(state);
  auto* const surface = native_pointer<void>(kTextSurface);
  auto* const logo = native_pointer<void>(kLogoResource);
  auto* const map = native_pointer<void>(kFixedMap);

  std::array<std::uint8_t, 0x104U> action_record{};
  hooks.clear_action_record(action_record.data(), nullptr);
  bytes[1] = 0U;
  hooks.toggle_status_ui(0U);
  hooks.update_game_window_cursor(0x0EU);
  hooks.initialize_direct_sound_receiver(
      native_pointer<void>(kDirectSoundState), nullptr);
  hooks.prepare_direct_sound_receiver(
      native_pointer<void>(kDirectSoundReceiver), nullptr);
  hooks.set_direct_sound_mode(
      native_pointer<void>(kDirectSoundReceiver), nullptr, 4U);
  hooks.close_action_dialog();
  hooks.set_notice_text_from_record(state, nullptr);
  hooks.clear_fixed_battle_flag(0U);
  hooks.clear_battle_state_marker();
  bytes[0x10U] = 0U;
  store_u32(bytes + 0x500U, 0U);

  hooks.refresh_surface_rectangle();
  hooks.load_palette_resource(bytes[0], 1U);
  hooks.open_logo_resource(action_record.data(), nullptr, kLogoPath);
  void* data = hooks.resource_data(logo, nullptr, 0U, 0U, 4U);
  (void)hooks.decode_logo_resource(
      action_record.data(), nullptr, 4U, data);
  hooks.close_logo_resource(action_record.data(), nullptr);
  data = hooks.resource_data(logo, nullptr, 0U, 0U, 4U);
  hooks.draw_surface_bitmap(0U, 0x38U, 0x280U, 0x190U, data);
  hooks.set_text_surface_state(surface, nullptr, 4U);

  SessionRect rectangle{};
  (void)hooks.get_client_rect(hooks.fixed_game_window(), &rectangle);
  rectangle.top = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(rectangle.top) + 0x38U);
  hooks.draw_menu_bar(
      rectangle.left, rectangle.top, rectangle.right, rectangle.bottom,
      0x40, 2, 0x18, native_const_pointer(kFixedMenuText), 1);
  hooks.draw_menu_bar(
      rectangle.left, rectangle.top, rectangle.right, rectangle.bottom,
      0x40, 1, 0x15, native_const_pointer(kFixedMenuText), 1);
  hooks.set_text_surface_color(surface, nullptr, 0x12U);
  hooks.draw_splash_text(
      &rectangle, 0x20U, 0x40U, native_const_pointer(kFixedMenuText),
      1, 0, 0);
  hooks.restore_loaded_palette();

  if (static_cast<std::uint32_t>(bytes[0]) !=
      hooks.read_session_mode_marker()) {
    hooks.set_session_resource_mode(state, nullptr, bytes[0]);
  }
  hooks.wait_map_resource_thread(state, nullptr);
  hooks.initialize_hex_map_surface(state, nullptr);
  hooks.release_and_fade_loaded_palette();
  hooks.initialize_map_camera(map, nullptr, 0U, 0x38U, 0x270U, 0x180U);
  hooks.restore_window_frame();
  const auto status_word = hooks.read_status_word(
      native_pointer<const void>(kFixedStatus), nullptr);
  if ((status_word & 0x4000U) != 0U) hooks.maximize_game_window();
  hooks.clear_map_state_marker();

  for (std::size_t index = 0U; index < kUnitCount; ++index) {
    void* const record = unit_record(index);
    if (hooks.read_configuration(record, nullptr) != 0U) {
      hooks.prepare_action_movement_image(record, nullptr);
    }
  }

  hooks.retain_render_frame();
  hooks.enable_game_menu(0U);
  std::uint16_t selected_name = 0U;
  hooks.select_configured_unit_name(state, nullptr, &selected_name, 1U);
  hooks.set_map_origin(
      map, nullptr, static_cast<std::uint8_t>(selected_name & 0xFFU),
      static_cast<std::uint8_t>(selected_name >> 8U));
  hooks.copy_map_words(map, nullptr);
  hooks.refresh_map_region(map, nullptr);
  hooks.release_render_frame();
  hooks.restore_loaded_palette();
  hooks.drain_renderer_messages();
  hooks.close_direct_sound_receiver(
      native_pointer<void>(kDirectSoundReceiver), nullptr);

  const auto sound_state = hooks.read_direct_sound_state(
      native_pointer<const void>(kFixedStatus), nullptr);
  hooks.set_direct_sound_state(
      native_pointer<void>(kDirectSoundState), nullptr, sound_state);
  hooks.set_timing_deadline(
      native_pointer<void>(kFixedTiming), nullptr, 5U);
  hooks.wait_for_timing();
  hooks.update_game_window_cursor(0U);
  (void)hooks.activate_window(hooks.fixed_game_window());
  (void)hooks.update_window(hooks.fixed_game_window());
  const auto destroy_result = hooks.destroy_action_record(
      action_record.data(), nullptr);
  return destroy_result & 0xFFFFFF00U;
}

}  // namespace caocao::native
