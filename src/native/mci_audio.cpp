#include <caocao/native/avi_playback.hpp>
#include <caocao/native/audio_output.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/input_queue.hpp>
#include <caocao/native/menu_state.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/native_message_dialog.hpp>
#include <caocao/native/window_transition.hpp>
#include <caocao/native/window_state.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstddef>
#include <cstdint>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <mmsystem.h>

namespace caocao::native {

using AviInvalidateRectEntry = std::int32_t(__stdcall*)(
    void* window, const void* rectangle, std::int32_t erase);
using AviUpdateWindowEntry = std::int32_t(__stdcall*)(void* window);
void set_invalidate_rect_entry(AviInvalidateRectEntry entry) noexcept;
AviInvalidateRectEntry get_invalidate_rect_entry() noexcept;
void set_update_window_entry(AviUpdateWindowEntry entry) noexcept;
AviUpdateWindowEntry get_update_window_entry() noexcept;

namespace {

struct MciStatusParameters {
  std::uintptr_t callback;
  std::uint32_t return_value;
  std::uint32_t item;
  std::uint32_t track;
};

struct MciVideoRectangleParameters {
  std::uintptr_t callback;
  std::int32_t left;
  std::int32_t top;
  std::int32_t right;
  std::int32_t bottom;
};

constexpr std::uint32_t kMciPlay = 0x0806U;
constexpr std::uint32_t kMciPause = 0x0809U;
constexpr std::uint32_t kMciStatus = 0x0814U;
constexpr std::uint32_t kMciOpen = 0x0803U;
constexpr std::uint32_t kMciSeek = 0x0807U;

struct MciOpenParameters {
  std::uintptr_t callback;
  std::uint32_t device;
  const char* device_type;
  const char* element;
  const char* alias;
};

struct MciOpenAviParameters {
  MciOpenParameters open;
  std::uint32_t sentinel;
  void* window;
  std::uint32_t attempt;
};

constexpr std::uint8_t kAviOpenFailureText[] = {
    0xbf, 0xaa, 0xc6, 0xf4, 0xb6, 0xaf, 0xbb, 0xad, 0xce,
    0xc4, 0xbc, 0xfe, 0xca, 0xa7, 0xb0, 0xdc, 0xa1, 0xa3, 0x00};
constexpr std::uint8_t kGameCaption[] = {
    0xa1, 0xb8, 0xc8, 0xfd, 0xb9, 0xfa, 0xd6, 0xbe, 0xa1,
    0xa4, 0xb2, 0xdc, 0xb2, 0xd9, 0xb4, 0xab, 0xa1, 0xb9, 0x00};
constexpr std::uint8_t kLogoAvi[] = {
    'L', 'O', 'G', 'O', '.', 'A', 'V', 'I', 0x00};
constexpr std::uint8_t kOpenAvi[] = {
    'O', 'P', 'E', 'N', '.', 'A', 'V', 'I', 0x00};
constexpr std::uint8_t kEndAvi[] = {
    'E', 'N', 'D', '.', 'A', 'V', 'I', 0x00};
constexpr std::uint8_t kPressAvi[] = {
    'P', 'R', 'E', 'S', 'S', '.', 'A', 'V', 'I', 0x00};
constexpr const std::uint8_t* kAviNames[] = {
    kLogoAvi, kOpenAvi, kEndAvi, kPressAvi};

void __fastcall lock_avi_window_content(
    void* menu, void*, std::int32_t state) noexcept {
  set_window_content_visible(menu, nullptr, state);
}

void __cdecl enable_avi_menu(std::uint32_t disabled) noexcept {
  enable_game_menu(disabled);
}

void __cdecl prepare_avi_playback() noexcept {
  drain_renderer_messages_before_delay();
}

std::int32_t __cdecl confirm_avi_retry(const char*) noexcept {
  auto* const retry_format = reinterpret_cast<const char*>(
      static_cast<std::uintptr_t>(0x0048B748U));
  return confirm_native_message(retry_format) ? 1 : 0;
}

void __cdecl run_avi_input_callback(std::uint32_t count) noexcept {
  run_cursor_hold_iterations(static_cast<std::int32_t>(count));
}

std::uint32_t __fastcall query_avi_cursor_motion(
    void* tracker, void*, void* window) noexcept {
  return cursor_window_state(tracker, window);
}

AviMenuLockEntry avi_menu_lock_entry = &lock_avi_window_content;
AviMenuEnableEntry avi_menu_enable_entry = &enable_avi_menu;
AviPlaybackPrepareEntry avi_playback_prepare_entry =
    &prepare_avi_playback;
AviPaletteRebuildEntry avi_palette_rebuild_entry =
    &rebuild_surface_palette;
AviRetryPromptEntry avi_retry_prompt_entry = &confirm_avi_retry;
AviMessagePumpEntry avi_message_pump_entry =
    &pump_window_message;
AviInputCallbackEntry avi_input_callback_entry = &run_avi_input_callback;
AviMotionQueryEntry avi_motion_query_entry = &query_avi_cursor_motion;

}  // namespace

void set_avi_menu_lock_entry(AviMenuLockEntry entry) noexcept {
  avi_menu_lock_entry = entry;
}

AviMenuLockEntry get_avi_menu_lock_entry() noexcept {
  return avi_menu_lock_entry;
}

void set_avi_menu_enable_entry(AviMenuEnableEntry entry) noexcept {
  avi_menu_enable_entry = entry;
}

AviMenuEnableEntry get_avi_menu_enable_entry() noexcept {
  return avi_menu_enable_entry;
}

void set_avi_playback_prepare_entry(
    AviPlaybackPrepareEntry entry) noexcept {
  avi_playback_prepare_entry = entry;
}

AviPlaybackPrepareEntry get_avi_playback_prepare_entry() noexcept {
  return avi_playback_prepare_entry;
}

void set_avi_palette_rebuild_entry(AviPaletteRebuildEntry entry) noexcept {
  avi_palette_rebuild_entry = entry;
}

AviPaletteRebuildEntry get_avi_palette_rebuild_entry() noexcept {
  return avi_palette_rebuild_entry;
}

void set_avi_retry_prompt_entry(AviRetryPromptEntry entry) noexcept {
  avi_retry_prompt_entry = entry;
}

AviRetryPromptEntry get_avi_retry_prompt_entry() noexcept {
  return avi_retry_prompt_entry;
}

void set_avi_message_pump_entry(AviMessagePumpEntry entry) noexcept {
  avi_message_pump_entry = entry;
}

AviMessagePumpEntry get_avi_message_pump_entry() noexcept {
  return avi_message_pump_entry;
}

void set_avi_input_callback_entry(AviInputCallbackEntry entry) noexcept {
  avi_input_callback_entry = entry;
}

AviInputCallbackEntry get_avi_input_callback_entry() noexcept {
  return avi_input_callback_entry;
}

void set_avi_motion_query_entry(AviMotionQueryEntry entry) noexcept {
  avi_motion_query_entry = entry;
}

AviMotionQueryEntry get_avi_motion_query_entry() noexcept {
  return avi_motion_query_entry;
}

std::uint32_t mci_playback_state() noexcept {
  if (sound_state_is_initialized() == 0U) return 1U;

  const auto device = global_state_snapshot().value_global_state_snapshot_slot_9;
  MciStatusParameters parameters;
  parameters.item = 4U;
  get_mci_send_command_entry()(
      device, kMciStatus, 0x100U, &parameters);
  if (parameters.return_value == 0x20eU ||
      parameters.return_value == 0x211U) {
    return 0U;
  }
  return 1U;
}

void pause_mci_playback() noexcept {
  if (sound_state_is_initialized() == 0U) return;
  const auto device = global_state_snapshot().value_global_state_snapshot_slot_9;
  std::uint32_t parameters;
  get_mci_send_command_entry()(
      device, kMciPause, 0U, &parameters);
}

std::uint32_t play_mci_with_notification(
    std::uint32_t window) noexcept {
  if (is_audio_output_muted()) return 1U;

  std::uint32_t notification = window & 0xffffU;
  const auto device = global_state_snapshot().value_global_state_snapshot_slot_9;
  get_mci_send_command_entry()(
      device, kMciPlay, 1U, &notification);
  if (sound_state_is_initialized() != 0U) return 1U;
  return mci_playback_state() != 0U ? 1U : 0U;
}

void pause_current_mci_audio() noexcept {
  pause_mci_playback();
}

std::uint32_t resume_current_mci_audio() noexcept {
  if (is_audio_output_muted()) return 1U;

  return play_mci_with_notification(
      static_cast<std::uint32_t>(game_window_handle()));
}

std::uint32_t initialize_avi_device_initialize_fixed_avi_device() noexcept {
  return initialize_avi_device_run_slot_1();
}

void initialize_fixed_avi_device() noexcept {
  (void)initialize_avi_device_initialize_fixed_avi_device();
}

std::uint32_t initialize_avi_device_run_slot_1() noexcept {
  MciOpenParameters parameters{};
  parameters.device_type = "avivideo";
  const auto result = get_mci_send_command_entry()(
      0U, kMciOpen, 0x2000U, &parameters);
  return result == 0U ? 1U : 0U;
}

std::uint32_t initialize_avi_player(
    void* player, void* window, const char* path) noexcept {
  record_audio_request({AudioRequestKind::avi,
                        AudioRequestAction::open, path, 0, 0, 0});
  auto* words = static_cast<std::uint32_t*>(player);
  if (words[4] != 0U) close_avi_player(player, window);

  MciOpenAviParameters parameters{};
  parameters.open.element = path;
  parameters.sentinel = 0x80000000U;
  parameters.window = window;

  auto send = get_mci_send_command_entry();
  bool opened = false;
  for (auto attempt = 0U; attempt < 5U; ++attempt) {
    parameters.attempt = attempt;
    if (send(0U, kMciOpen, 0x30200U, &parameters) == 0U) {
      opened = true;
      break;
    }
  }

  if (!opened) {
    get_message_box_entry()(
        window, reinterpret_cast<const char*>(kAviOpenFailureText),
        reinterpret_cast<const char*>(kGameCaption), 0x30U);
    words[4] = 0U;
    return 0U;
  }

  const auto device = static_cast<std::uint16_t>(parameters.open.device);
  set_avi_mci_device(device);
  words[4] = 1U;

  std::uint32_t set_parameters[4] = {0U, 0U, 5U, 0U};
  send(device, 0x0841U, 0x40000U, set_parameters);

  MciStatusParameters status{};
  status.item = 0x4001U;
  send(device, kMciStatus, 0x100U, &status);
  set_avi_overlay_window(status.return_value);

  center_avi_overlay(player, window);
  get_invalidate_rect_entry()(window, nullptr, 0);
  get_update_window_entry()(window);
  get_set_active_window_entry()(
      reinterpret_cast<void*>(game_window_handle()));

  const auto overlay = reinterpret_cast<void*>(
      avi_overlay_window());
  const auto thread = get_get_window_thread_process_id_entry()(
      overlay, nullptr);
  const auto hook = get_set_windows_hook_ex_entry()(
      3, reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x0041efbeU)),
      reinterpret_cast<void*>(program_instance_handle()), thread);
  set_avi_hook_handle(
      reinterpret_cast<std::uintptr_t>(hook));
  return 1U;
}

std::uint32_t play_avi(
    void* player, void* window, std::uint16_t index, std::int32_t loop,
    std::int32_t wait_for_change, std::int32_t keep_open,
    std::uint32_t unused, std::uint32_t callback_count) noexcept {
  (void)unused;
  std::uint32_t result = 1U;
  std::uint32_t callbacks = callback_count;
  if (index >= 4U) return 0U;

  get_avi_menu_lock_entry()(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004b6a98U)),
      nullptr, 0);
  get_avi_menu_enable_entry()(0U);
  get_avi_playback_prepare_entry()();

  char path[65] = {'.', '\\'};
  const auto* filename = kAviNames[index];
  for (std::size_t position = 0; position < 62U; ++position) {
    path[position + 2U] = static_cast<char>(filename[position]);
    if (filename[position] == 0U) break;
  }
  record_audio_request({
      AudioRequestKind::avi,
      AudioRequestAction::play,
      path,
      static_cast<std::int32_t>(index),
      static_cast<std::uint32_t>(loop),
      static_cast<std::uint32_t>(wait_for_change),
  });

  get_avi_palette_rebuild_entry()(0, 0);
  initialize_avi_player(player, window, path);
  auto* words = static_cast<std::uint32_t*>(player);
  if (words[4] == 0U && get_avi_retry_prompt_entry()(path) == 0) {
    get_avi_palette_rebuild_entry()(0, 0x100);
    return 0U;
  }

  set_avi_completion_flag(0U);
  set_avi_continue_flag(
      static_cast<std::uint32_t>(wait_for_change));

  for (;;) {
    seek_and_play_avi(
        player, static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(window)));
    bool interrupted = false;
    while (words[5] != 0U) {
      get_avi_message_pump_entry()();
      if (callbacks != 0U) {
        get_avi_input_callback_entry()(callbacks);
        wait_for_change = 1;
        callbacks = 0U;
        set_avi_continue_flag(1U);
      }

      const auto motion = get_avi_motion_query_entry()(
          reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x00497aa0U)),
          nullptr, reinterpret_cast<void*>(avi_overlay_window()));
      const bool changed =
          motion != 0U || avi_completion_flag() != 0U;
      if (wait_for_change != 0 && changed) {
        interrupted = true;
        break;
      }
    }

    if (interrupted) {
      result = 0U;
      loop = 0;
    }
    if (loop == 0) {
      if (keep_open == 0) {
        close_avi_player(player, window);
        get_avi_palette_rebuild_entry()(0, 0x100);
      }
      return result;
    }
    get_mci_send_command_entry()(
        avi_mci_device(), kMciSeek, 0x100U, nullptr);
  }
}

void play_avi_default_callback(
    std::uint16_t index, std::int32_t loop, std::int32_t wait_for_change,
    std::int32_t keep_open, std::uint32_t callback_count) noexcept {
  (void)play_avi(
      fixed_string_state().data(),
      reinterpret_cast<void*>(game_window_handle()), index, loop,
      wait_for_change, keep_open, 0U, callback_count);
}

void play_avi_fixed_callback(
    std::uint16_t index, std::int32_t loop, std::int32_t wait_for_change,
    std::int32_t keep_open) noexcept {
  (void)play_avi(
      fixed_string_state().data(),
      reinterpret_cast<void*>(game_window_handle()), index, loop,
      wait_for_change, keep_open, 1U, 0U);
}

std::uint32_t initialize_avi_device_run_slot_2() noexcept {
  return initialize_avi_device_run_slot_1();
}

std::uint32_t mci_playback_is_paused() noexcept {
  if (sound_state_is_initialized() == 0U) return 0U;

  MciStatusParameters parameters;
  parameters.item = 4U;
  get_mci_send_command_entry()(
      global_state_snapshot().value_global_state_snapshot_slot_9, kMciStatus, 0x100U,
      &parameters);
  return parameters.return_value == 0x211U ? 1U : 0U;
}

std::uint32_t seek_and_play_avi(
    void* player, std::uint32_t window) noexcept {
  auto* words = static_cast<std::uint32_t*>(player);
  words[5] = 1U;

  if (is_audio_output_muted()) {
    const auto device =
        global_state_snapshot().value_global_state_snapshot_slot_9;
    (void)::PostMessageA(
        reinterpret_cast<HWND>(static_cast<std::uintptr_t>(window)),
        MM_MCINOTIFY, MCI_NOTIFY_SUCCESSFUL,
        static_cast<LPARAM>(device));
    return 1U;
  }

  std::uint32_t play_parameters[3];
  play_parameters[0] = window & 0xffffU;
  play_parameters[2] = 0U;
  play_parameters[1] = 0U;
  const auto device = global_state_snapshot().value_global_state_snapshot_slot_9;
  auto send = get_mci_send_command_entry();
  send(device, kMciSeek, 0x100U, nullptr);
  send(device, kMciPlay, 1U, play_parameters);
  return 1U;
}

std::uint32_t close_avi_player(
    void* player, void* window) noexcept {
  auto* words = static_cast<std::uint32_t*>(player);
  if (words[4] == 0U) return 1U;

  get_unhook_windows_hook_ex_entry()(
      reinterpret_cast<void*>(avi_hook_handle()));
  std::uint32_t parameters;
  get_mci_send_command_entry()(
      global_state_snapshot().value_global_state_snapshot_slot_9, 0x0804U, 0U, &parameters);
  words[5] = 0U;
  words[4] = 0U;
  get_invalidate_rect_entry()(window, nullptr, 1);
  get_update_window_entry()(window);
  return 1U;
}

void center_avi_overlay(void* player, void* window) noexcept {
  auto* words = static_cast<std::uint32_t*>(player);
  if (words[4] == 0U) return;

  NativeWindowRectangle client{};
  get_get_client_rectangle_entry()(window, &client);
  MciVideoRectangleParameters video;
  get_mci_send_command_entry()(
      global_state_snapshot().value_global_state_snapshot_slot_9, 0x0843U, 0x20000U, &video);

  auto* object = reinterpret_cast<std::int32_t*>(player);
  object[0] = client.right / 2 - video.right / 2;
  object[1] = client.bottom / 2 - video.bottom / 2;
  object[2] = object[0] + video.right;
  object[3] = object[1] + video.bottom;

  NativeWindowPoint point{object[0], object[1]};
  get_client_to_screen_entry()(window, &point);
  object[0] = point.x;
  object[1] = point.y;
  get_set_window_position_entry()(
      reinterpret_cast<void*>(avi_overlay_window()), nullptr,
      object[0], object[1] + 0x10, video.right, video.bottom, 0U);
}

std::uint32_t close_fixed_avi_player(void* window) noexcept {
  const auto result = close_avi_player(
      fixed_string_state().data(), window);
  rebuild_surface_palette(0, 0x100);
  return result;
}

void center_fixed_avi_overlay(void* window) noexcept {
  center_avi_overlay(fixed_string_state().data(), window);
}

}  // namespace caocao::native
