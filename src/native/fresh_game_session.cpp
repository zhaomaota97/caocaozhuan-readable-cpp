#include <caocao/native/fresh_game_session.hpp>

#include <caocao/native/action_dialog_lifecycle.hpp>
#include <caocao/native/action_image_refresh.hpp>
#include <caocao/native/battle_unit_record_build.hpp>
#include <caocao/native/cd_audio_state.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/file_open.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/hex_map_surface.hpp>
#include <caocao/native/input_queue.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/map_camera_alignment.hpp>
#include <caocao/native/map_camera_initialization.hpp>
#include <caocao/native/menu_state.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/notice_record_text.hpp>
#include <caocao/native/palette_loading.hpp>
#include <caocao/native/palette_transition.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/sequence_runtime.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/small_forwarder_variants.hpp>
#include <caocao/native/startup_splash.hpp>
#include <caocao/native/startup_text_render.hpp>
#include <caocao/native/status_ui_toggle.hpp>
#include <caocao/native/text_layout_cursor.hpp>
#include <caocao/native/thread_lifecycle.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/window_object_state.hpp>
#include <array>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kFixedScene = 0x00492F90U;
constexpr std::uintptr_t kTextSurface = 0x00492F38U;
constexpr std::uintptr_t kGameStatus = 0x004B0770U;
constexpr std::uintptr_t kFixedMenuText = 0x004B0758U;
constexpr std::uintptr_t kFixedMap = 0x004B4250U;
constexpr std::uintptr_t kDirectSoundReceiver = 0x004B69B0U;
constexpr std::uintptr_t kDirectSoundModeReceiver = 0x004B69B8U;
constexpr std::uintptr_t kGameWindowSlot = 0x004B6A68U;
constexpr std::uintptr_t kSessionWindow = 0x004B5FF0U;
constexpr std::uintptr_t kSessionWindowObject = 0x004B6028U;
constexpr std::uintptr_t kLogoResource = 0x004AAB68U;
constexpr std::uintptr_t kUnitResource = 0x004AEB38U;
constexpr std::uintptr_t kUnitRecords = 0x004B2C50U;
constexpr std::uintptr_t kActionObject = 0x004B5DF0U;
constexpr std::uintptr_t kTimingDeadline = 0x004B1B18U;
constexpr std::uintptr_t kBattleStateMarker = 0x004B4234U;
constexpr std::uintptr_t kMapStateMarker = 0x004B4230U;
constexpr std::uintptr_t kGlobalWordLimitMain = 0x0048BAE4U;
constexpr std::uintptr_t kGlobalWordLimitSecondary = 0x0048BAE0U;
constexpr std::uintptr_t kMapResourceThread = 0x004B7558U;
constexpr std::uintptr_t kMapResourceContainer = 0x004AE4A8U;
constexpr std::uintptr_t kPreset11 = 0x00496E21U;
constexpr std::uintptr_t kPreset4 = 0x00496E22U;
constexpr std::uint32_t kUnitCount = 0x73U;
constexpr std::uint32_t kFriendlyCount = 0x23U;
constexpr std::uint32_t kUnitStride = 0x24U;
constexpr std::uint32_t kConditionSlots = 0xFAU;
constexpr std::uint32_t kConditionStride = 5U;

constexpr char kLogoPath[] = "LOGO.E5";

void* native_pointer(std::uintptr_t address) noexcept {
  return reinterpret_cast<void*>(address);
}

const void* native_const_pointer(std::uintptr_t address) noexcept {
  return reinterpret_cast<const void*>(address);
}

class ReadableThreadFileHost final : public ThreadStartDataHost {
 public:
  bool open_thread_data(std::uint32_t source, void*& file) override {
    const auto* const path = reinterpret_cast<const char*>(
        static_cast<std::uintptr_t>(source));
    if (holder_.open_file_with_retry(path, 0U) == 0U) return false;
    file = &holder_;
    return true;
  }

  std::uint32_t read_thread_data(
      void* file, void* destination, std::uint32_t bytes) override {
    return read_file_default_read_file(
        file, nullptr, destination, bytes);
  }

  bool close_thread_data(void* file) override {
    return close_owned_handle(
               static_cast<std::uint32_t*>(file)) != 0U;
  }

 private:
  NativeFileHandle holder_{};
};

std::uint32_t __stdcall readable_thread_file_entry(void*) noexcept {
  ReadableThreadFileHost host;
  return thread_file_entry(host, native_pointer(kMapResourceThread));
}

class NativeThreadLifecycleHost final : public ThreadLifecycleHost {
 public:
  void* create_thread(ThreadStartRoutine start, std::uint32_t flags,
                      std::uint32_t* thread_id) override {
    if (reinterpret_cast<std::uintptr_t>(start) == 0x0047C647U) {
      start = &readable_thread_file_entry;
    }
    return ::CreateThread(
        nullptr, 0U,
        reinterpret_cast<LPTHREAD_START_ROUTINE>(start),
        nullptr, flags, reinterpret_cast<LPDWORD>(thread_id));
  }

  bool set_thread_priority(void* handle,
                           std::int32_t priority) override {
    return ::SetThreadPriority(static_cast<HANDLE>(handle), priority) != FALSE;
  }

  bool get_exit_code_thread(void* handle,
                            std::uint32_t* exit_code) override {
    return ::GetExitCodeThread(
               static_cast<HANDLE>(handle),
               reinterpret_cast<LPDWORD>(exit_code)) != FALSE;
  }

  std::uint32_t suspend_thread(void* handle) override {
    return ::SuspendThread(static_cast<HANDLE>(handle));
  }

  std::uint32_t resume_thread(void* handle) override {
    return ::ResumeThread(static_cast<HANDLE>(handle));
  }

  bool terminate_thread(void* handle,
                        std::uint32_t exit_code) override {
    return ::TerminateThread(static_cast<HANDLE>(handle), exit_code) != FALSE;
  }

  void exit_current_thread(std::uint32_t exit_code) override {
    ::ExitThread(exit_code);
  }

  void pump_messages() override { pump_window_message(); }
  void append_thread_cleanup_task() override {}
  [[noreturn]] void fatal_shutdown(std::int32_t force) override {
    ::ExitProcess(static_cast<UINT>(force));
  }
};

std::uint32_t load_u32(const void* address) noexcept {
  std::uint32_t value = 0U;
  std::memcpy(&value, address, sizeof(value));
  return value;
}

void store_u32(void* address, std::uint32_t value) noexcept {
  std::memcpy(address, &value, sizeof(value));
}

void* unit_record(std::uint32_t index) noexcept {
  return native_pointer(kUnitRecords + index * kUnitStride);
}

void __fastcall default_object_entry(void*, void*) noexcept {}

void __fastcall default_object_value_entry(
    void*, void*, std::uint32_t) noexcept {}

void __fastcall default_state_entry(void*, void*) noexcept {}

void __cdecl default_cdecl_value_entry(std::uint32_t) noexcept {}

void __cdecl default_void_entry() noexcept {}

void __fastcall default_clear_action_record(
    void* object, void*) noexcept {
  store_u32(object, 0U);
}

std::uint8_t __cdecl default_read_preset_11() noexcept {
  return *reinterpret_cast<const std::uint8_t*>(kPreset11);
}

std::uint8_t __cdecl default_read_preset_4() noexcept {
  return *reinterpret_cast<const std::uint8_t*>(kPreset4);
}

std::uint8_t __fastcall default_scene_resource_byte(
    const void* scene, void*) noexcept {
  return field_u8_invoke_slot_2(scene);
}

void __cdecl default_load_palette_resource(
    std::uint32_t resource, std::uint32_t restart) noexcept {
  load_palette_resource(resource, static_cast<std::uint8_t>(restart));
}

void __fastcall default_open_logo_resource(
    void* resource, void*, const void* path) noexcept {
  (void)read_lzss_resource(resource, static_cast<const char*>(path));
}

void* __fastcall default_resource_data(
    void* resource, void*, std::uint32_t offset, std::uint32_t first,
    std::uint32_t count) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      container_extent_pointer(resource, offset, first, count)));
}

std::uint32_t __fastcall default_decode_logo_resource(
    void* resource, void*, std::uint32_t index, void* output) noexcept {
  return decode_lzss_resource(
      resource, nullptr, static_cast<std::int32_t>(index),
      static_cast<std::uint8_t*>(output));
}

void __fastcall default_close_logo_resource(
    void* resource, void*) noexcept {
  (void)close_owned_handle(static_cast<std::uint32_t*>(resource));
}

void __cdecl default_draw_surface_bitmap(
    std::uint32_t x, std::uint32_t y, std::uint32_t width,
    std::uint32_t height, void* bitmap) noexcept {
  draw_surface_bitmap(
      static_cast<std::int32_t>(x), static_cast<std::int32_t>(y), width,
      static_cast<std::int32_t>(height),
      static_cast<const std::uint8_t*>(bitmap));
}

void __cdecl default_draw_splash_text(
    SessionRect* rectangle, std::uint32_t width, std::uint32_t height,
    const void* text, std::int32_t first, std::int32_t second,
    std::int32_t third) noexcept {
  draw_splash_text(
      reinterpret_cast<const std::int32_t*>(rectangle),
      static_cast<std::int32_t>(width), static_cast<std::int32_t>(height),
      static_cast<const char*>(text), static_cast<std::uint32_t>(first),
      static_cast<std::uint32_t>(second),
      static_cast<std::uint32_t>(third));
}

void __cdecl default_draw_menu_bar(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t width, std::int32_t offset,
    std::int32_t resource, const void* text,
    std::int32_t flag) noexcept {
  render_offset_text(
      left, top, right, bottom, width, static_cast<std::uint32_t>(offset),
      static_cast<std::uint32_t>(resource), static_cast<const char*>(text),
      static_cast<std::uint32_t>(flag));
}

void* __stdcall default_fixed_game_window() noexcept {
  return *reinterpret_cast<void**>(kGameWindowSlot);
}

void* __stdcall default_fixed_session_window() noexcept {
  return *reinterpret_cast<void**>(kSessionWindow);
}

std::int32_t __stdcall default_get_client_rect(
    void* window, SessionRect* rectangle) noexcept {
  return ::GetClientRect(
      static_cast<HWND>(window),
      reinterpret_cast<LPRECT>(rectangle));
}

void __cdecl default_fill_buffer(
    void* data, std::uint32_t size, std::uint8_t value) noexcept {
  std::memset(data, value, size);
}

void __fastcall default_initialize_map_camera(
    void* object, void* unused_edx, std::uint32_t field_3c,
    std::uint32_t field_40, std::uint32_t extent_14,
    std::uint32_t extent_18) noexcept {
  initialize_map_camera(
      object, unused_edx, field_3c, field_40, extent_14, extent_18);
}

void __fastcall default_select_configured_unit_name(
    void* unused_this, void* unused_edx, std::uint16_t* output,
    std::uint32_t zero_uses_third_team_first) noexcept {
  (void)select_configured_unit_name(
      unused_this, unused_edx, output, zero_uses_third_team_first);
}

void __fastcall default_set_map_origin(
    void* object, void* unused_edx, std::uint8_t x,
    std::uint8_t y) noexcept {
  set_map_origin(object, unused_edx, x, y);
}

std::uint16_t __fastcall default_read_status_word(
    const void* object, void*) noexcept {
  std::uint16_t value = 0U;
  std::memcpy(&value, object, sizeof(value));
  return value;
}

void __cdecl default_write_map_flags(std::uint32_t value) noexcept {
  store_u32(native_pointer(kMapStateMarker), value);
}

std::uint32_t __fastcall default_read_map_left(
    const void* map, void*) noexcept {
  return load_u32(static_cast<const std::uint8_t*>(map) + 0x14U);
}

void __fastcall default_store_map_left(
    void* map, void*, std::uint32_t value) noexcept {
  store_u32(static_cast<std::uint8_t*>(map) + 0x1CU, value);
}

std::uint32_t __fastcall default_read_map_top(
    const void* map, void*) noexcept {
  return load_u32(static_cast<const std::uint8_t*>(map) + 0x18U);
}

void __fastcall default_store_map_top(
    void* map, void*, std::uint32_t value) noexcept {
  store_u32(static_cast<std::uint8_t*>(map) + 0x20U, value);
}

std::uint8_t __fastcall default_read_configuration(
    const void* record, void*) noexcept {
  return configuration_byte_0c(static_cast<const std::uint8_t*>(record));
}

std::uint8_t __fastcall default_read_unit_condition(
    const void* record, void*) noexcept {
  return byte_if_at_most_three(record);
}

std::uint32_t __stdcall default_is_window_visible(void* window) noexcept {
  return ::IsWindowVisible(static_cast<HWND>(window)) != FALSE ? 1U : 0U;
}

std::int32_t __stdcall default_update_window(void* window) noexcept {
  return ::UpdateWindow(static_cast<HWND>(window));
}

void __fastcall default_initialize_direct_sound_receiver(
    void* holder, void*) noexcept {
  (void)stop_cd_audio(holder);
}

void __fastcall default_prepare_direct_sound_receiver(
    void* state, void*) noexcept {
  stop_direct_sound_play_direct_sound(
      static_cast<DirectSoundState*>(state));
}

void __fastcall default_set_direct_sound_mode(
    void* state, void*, std::uint32_t selector) noexcept {
  (void)start_looping_direct_sound(
      static_cast<DirectSoundState*>(state), nullptr,
      static_cast<std::int32_t>(selector));
}

void __cdecl default_update_game_window_cursor(
    std::uint32_t cursor_index) noexcept {
  update_game_window_cursor(static_cast<std::int32_t>(cursor_index));
}

void __fastcall default_hide_session_window(
    void* object, void* unused_edx) noexcept {
  hide_main_window_if_unmarked(object, unused_edx);
}

void __fastcall default_set_game_status_mode(
    void* state, void*, std::uint32_t value) noexcept {
  store_u8_invoke_slot_10(state, value);
}

void __fastcall default_set_notice_text(
    void* state, void*) noexcept {
  set_notice_text_from_record(static_cast<const std::uint8_t*>(state));
}

void __cdecl default_clear_fixed_battle_flag(std::uint32_t value) noexcept {
  store_u32(native_pointer(kBattleStateMarker), value);
}

void __cdecl default_set_global_16bit_limits() noexcept {
  *reinterpret_cast<std::uint16_t*>(kGlobalWordLimitMain) = 0xFFFFU;
  *reinterpret_cast<std::uint16_t*>(kGlobalWordLimitSecondary) = 0xFFFFU;
}

void __fastcall default_set_text_surface_state(
    void* object, void*, std::uint32_t value) noexcept {
  set_text_surface_state(
      *static_cast<TextSurfaceColorState*>(object),
      static_cast<std::uint8_t>(value));
}

void __fastcall default_set_text_surface_color(
    void* object, void*, std::uint32_t value) noexcept {
  set_text_surface_color(
      *static_cast<TextSurfaceColorState*>(object),
      static_cast<std::uint8_t>(value));
}

std::uint32_t __fastcall lookup_map_resource(void*, void*) noexcept {
  return container_initial_probe(native_pointer(kMapResourceContainer));
}

void __fastcall default_set_session_resource_mode(
    void* state, void*, std::uint32_t value) noexcept {
  NativeThreadLifecycleHost host;
  set_map_resource(
      host, static_cast<std::uint8_t*>(state),
      native_pointer(kMapResourceThread), value, &lookup_map_resource);
}

void __fastcall default_wait_map_resource_thread(void*, void*) noexcept {
  NativeThreadLifecycleHost host;
  wait_map_resource_thread(host, native_pointer(kMapResourceThread));
}

void __fastcall default_reset_action_object(
    void* object, void*) noexcept {
  (void)initialize_u32_pair_ffff(object);
}

void __fastcall default_initialize_hex_map_surface(
    void* state, void*) noexcept {
  initialize_hex_map_surface(state);
}

void __cdecl default_fill_bytes(
    void* data, std::uint32_t size, std::uint8_t value) noexcept {
  fill_byte(static_cast<std::uint8_t*>(data), size, value);
}

void __fastcall default_initialize_unit_record(
    void* record, void*, std::uint32_t index) noexcept {
  initialize_unit_record(record, static_cast<std::uint8_t>(index));
}

void __fastcall default_clear_unit_mask(
    void* record, void*, std::uint32_t mask) noexcept {
  clear_record_bits_0d(static_cast<std::uint8_t*>(record), mask);
}

void __fastcall default_clear_configuration_mask(
    void* record, void*, std::uint32_t mask) noexcept {
  clear_configuration_bits_1e(static_cast<std::uint8_t*>(record), mask);
}

void __fastcall default_store_unit_condition(
    void* record, void*, std::uint32_t value) noexcept {
  store_byte_if_at_most_seven(record, value);
}

void __fastcall default_copy_map_words(
    void* map, void*) noexcept {
  copy_u32_pair(map);
}

void __fastcall default_destroy_action_record(
    void* record, void*) noexcept {
  (void)destroy_action_record(static_cast<std::uint32_t*>(record));
}

constexpr FreshGameSessionDependencies kDefaultDependencies = {
    &default_clear_action_record,
    &toggle_status_ui,
    &default_update_game_window_cursor,
    &default_initialize_direct_sound_receiver,
    &default_prepare_direct_sound_receiver,
    &default_set_direct_sound_mode,
    &default_fixed_session_window,
    &default_is_window_visible,
    &default_hide_session_window,
    &close_action_dialog,
    &default_set_game_status_mode,
    &default_set_notice_text,
    &default_clear_fixed_battle_flag,
    &default_read_preset_11,
    &default_read_preset_4,
    &default_scene_resource_byte,
    &refresh_surface_rectangle,
    &default_load_palette_resource,
    &default_draw_menu_bar,
    &default_set_text_surface_state,
    &default_set_text_surface_color,
    &default_draw_splash_text,
    &restore_loaded_palette,
    &default_set_session_resource_mode,
    &default_set_global_16bit_limits,
    &default_resource_data,
    &default_open_logo_resource,
    &default_decode_logo_resource,
    &default_close_logo_resource,
    &default_draw_surface_bitmap,
    &default_fixed_game_window,
    &default_get_client_rect,
    &default_initialize_hex_map_surface,
    &default_reset_action_object,
    &default_fill_bytes,
    &default_initialize_unit_record,
    &default_wait_map_resource_thread,
    &set_timing_deadline_default_set_deadline,
    &wait_for_timing,
    &release_and_fade_loaded_palette,
    &default_initialize_map_camera,
    &restore_window_frame,
    &default_read_status_word,
    &maximize_game_window,
    &default_write_map_flags,
    &retain_render_frame,
    &enable_game_menu,
    &build_battle_unit_records,
    &default_clear_unit_mask,
    &default_clear_configuration_mask,
    &default_read_configuration,
    &default_read_unit_condition,
    &default_store_unit_condition,
    &prepare_action_movement_image,
    &default_select_configured_unit_name,
    &default_set_map_origin,
    &default_copy_map_words,
    &refresh_map_region_default_refresh_map,
    &release_render_frame,
    &default_prepare_direct_sound_receiver,
    &default_update_window,
    &drain_renderer_messages_before_delay,
    &default_read_map_left,
    &default_store_map_left,
    &default_read_map_top,
    &default_store_map_top,
    &default_destroy_action_record,
};

FreshGameSessionDependencies dependencies = kDefaultDependencies;

}  // namespace

FreshGameSessionDependencies& fresh_game_session_dependencies() noexcept {
  return dependencies;
}

FreshGameSessionDependencies fresh_game_session_default_dependencies() noexcept {
  return kDefaultDependencies;
}

void reset_fresh_game_session_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall initialize_fresh_game_session(void* state, void*) noexcept {
  auto& hooks = fresh_game_session_dependencies();
  auto* const bytes = static_cast<std::uint8_t*>(state);
  auto* const scene = native_pointer(kFixedScene);
  auto* const surface = native_pointer(kTextSurface);
  auto* const status = native_pointer(kGameStatus);
  auto* const map = native_pointer(kFixedMap);
  auto* const logo = native_pointer(kLogoResource);
  auto* const unit_resource = native_pointer(kUnitResource);
  auto* const action = native_pointer(kActionObject);

  std::array<std::uint8_t, 0x104U> action_record{};
  hooks.clear_action_record(action_record.data(), nullptr);
  hooks.toggle_status_ui(0U);
  hooks.update_game_window_cursor(0x0EU);
  hooks.initialize_direct_sound_receiver(
      native_pointer(kDirectSoundModeReceiver), nullptr);
  hooks.prepare_direct_sound_receiver(
      native_pointer(kDirectSoundReceiver), nullptr);
  hooks.set_direct_sound_mode(
      native_pointer(kDirectSoundReceiver), nullptr, 4U);
  if (hooks.is_window_visible(hooks.fixed_session_window()) != 0U) {
    hooks.hide_session_window(
        native_pointer(kSessionWindowObject), nullptr);
  }
  hooks.close_action_dialog();
  hooks.set_game_status_mode(status, nullptr, bytes[0]);
  hooks.set_notice_text_from_record(state, nullptr);
  hooks.clear_fixed_battle_flag(0U);

  bytes[5] = 0U;
  bytes[1] = 0U;
  bytes[2] = 0U;
  bytes[0x10U] = 0U;
  store_u32(bytes + 8U, 0U);
  bytes[0x0CU] = 0U;
  bytes[0x0DU] = 0U;
  bytes[0x0EU] = 0U;
  bytes[0x0FU] = 0U;
  store_u32(bytes + 0x4FCU, 0U);
  bytes[0x11U] = hooks.read_preset_11();
  bytes[4] = hooks.read_preset_4();
  bytes[3] = hooks.read_scene_resource_byte(scene, nullptr);
  store_u32(bytes + 0x500U, 0U);
  hooks.set_global_16bit_limits();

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

  hooks.set_session_resource_mode(state, nullptr, bytes[0]);
  for (std::uint32_t index = 0U; index < kConditionSlots; ++index) {
    auto* const slot = bytes + 0x19U + index * kConditionStride;
    slot[0] = 0xFFU;
    slot[1] = 0xFFU;
    slot[2] = 0xFFU;
    slot[3] = 0xFFU;
    slot[4] = 0xFFU;
  }
  hooks.initialize_hex_map_surface(state, nullptr);
  hooks.reset_action_object(action, nullptr);
  data = hooks.resource_data(unit_resource, nullptr, 0xC80U, 0U, 4U);
  hooks.fill_bytes(data, 0x640U, 0xFFU);
  for (std::uint32_t index = 0U; index < kUnitCount; ++index) {
    hooks.initialize_unit_record(unit_record(index), nullptr, index);
  }

  hooks.wait_map_resource_thread(state, nullptr);
  hooks.set_timing_deadline(
      native_pointer(kTimingDeadline), nullptr, 0x1EU);
  hooks.wait_for_timing();
  hooks.release_and_fade_loaded_palette();
  hooks.initialize_map_camera(map, nullptr, 0U, 0x38U, 0x270U, 0x180U);
  hooks.restore_window_frame();
  const auto status_word = hooks.read_status_word(status, nullptr);
  if ((status_word & 0x4000U) != 0U) hooks.maximize_game_window();
  hooks.write_map_flags(0U);
  hooks.retain_render_frame();
  hooks.enable_game_menu(0U);
  hooks.build_battle_unit_records(state, nullptr);

  for (std::uint32_t index = 0U; index < kUnitCount; ++index) {
    void* const record = unit_record(index);
    hooks.clear_unit_mask(record, nullptr, 0x80U);
    hooks.clear_configuration_mask(record, nullptr, 0x1EU);
    if (index < kFriendlyCount &&
        hooks.read_configuration(record, nullptr) != 0U &&
        hooks.read_unit_condition(record, nullptr) == 0U) {
      hooks.store_unit_condition(record, nullptr, 7U);
    }
  }
  for (std::uint32_t index = 0U; index < kUnitCount; ++index) {
    void* const record = unit_record(index);
    if (hooks.read_configuration(record, nullptr) != 0U) {
      hooks.prepare_action_movement_image(record, nullptr);
    }
  }

  std::uint16_t selected_name = 0U;
  hooks.select_configured_unit_name(
      state, nullptr, &selected_name, 0U);
  hooks.set_map_origin(
      map, nullptr, static_cast<std::uint8_t>(selected_name & 0xFFU),
      static_cast<std::uint8_t>(selected_name >> 8U));
  hooks.copy_map_words(map, nullptr);
  hooks.refresh_map_region(map, nullptr);
  hooks.release_render_frame();
  hooks.close_direct_sound_receiver(
      native_pointer(kDirectSoundReceiver), nullptr);
  hooks.update_game_window_cursor(0U);
  (void)hooks.update_window(hooks.fixed_game_window());
  hooks.drain_renderer_messages();
  store_u32(bytes + 0x51CU, 0U);

  const auto map_left = hooks.read_map_left(map, nullptr);
  hooks.store_map_left(map, nullptr, map_left);
  const auto map_top = hooks.read_map_top(map, nullptr);
  hooks.store_map_top(map, nullptr, map_top);
  hooks.destroy_action_record(action_record.data(), nullptr);
}

}  // namespace caocao::native
