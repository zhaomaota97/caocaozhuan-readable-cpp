#pragma once

#include <caocao/native/avi_playback.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/window_state.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstdint>
#include <array>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace caocao::native {

using FixtureInvalidateRectEntry = std::int32_t(__stdcall*)(
    void* window, const void* rectangle, std::int32_t erase);
using FixtureUpdateWindowEntry = std::int32_t(__stdcall*)(void* window);
void set_invalidate_rect_entry(FixtureInvalidateRectEntry entry) noexcept;
FixtureInvalidateRectEntry get_invalidate_rect_entry() noexcept;
void set_update_window_entry(FixtureUpdateWindowEntry entry) noexcept;
FixtureUpdateWindowEntry get_update_window_entry() noexcept;

}  // namespace caocao::native

namespace mci_audio_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint32_t device;
  std::uint32_t notify_result;
  std::uint32_t status_result;
  std::uint32_t window;
  std::uint32_t clear_after_play;
  std::uint32_t mci_result;
  std::uint32_t player_state_10;
  std::uint32_t client_width;
  std::uint32_t client_height;
  std::int32_t video_left;
  std::int32_t video_top;
  std::int32_t video_right;
  std::int32_t video_bottom;
  std::uint32_t hook;
  std::uint32_t overlay;
  std::uint32_t open_success_attempt;
  std::uint32_t play_loop;
  std::uint32_t play_continue;
  std::uint32_t play_keep_open;
  std::uint32_t retry_result;
  std::uint32_t unused_argument;
  std::uint32_t input_callback_count;
  std::uint32_t stop_after_pump;
  std::uint32_t completion_after_pump;
  std::uint32_t motion_result;
};

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open MCI vectors");
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    Vector vector{};
    std::string operation;
    std::string device;
    std::string notify;
    std::string status;
    std::string window;
    std::string clear;
    std::string result;
    std::string player_state;
    std::string client_width;
    std::string client_height;
    std::string video_left;
    std::string video_top;
    std::string video_right;
    std::string video_bottom;
    std::string hook;
    std::string overlay;
    row >> vector.name >> operation >> device >> notify >> status >> window >>
        clear >> result;
    if (!row) throw std::runtime_error("malformed MCI vector");
    vector.operation = parse_hex(operation);
    vector.device = parse_hex(device);
    vector.notify_result = parse_hex(notify);
    vector.status_result = parse_hex(status);
    vector.window = parse_hex(window);
    vector.clear_after_play = parse_hex(clear);
    vector.mci_result = parse_hex(result);
    if (row >> player_state >> client_width >> client_height >> video_left >>
            video_top >> video_right >> video_bottom >> hook >> overlay) {
      vector.player_state_10 = parse_hex(player_state);
      vector.client_width = parse_hex(client_width);
      vector.client_height = parse_hex(client_height);
      vector.video_left = static_cast<std::int32_t>(parse_hex(video_left));
      vector.video_top = static_cast<std::int32_t>(parse_hex(video_top));
      vector.video_right = static_cast<std::int32_t>(parse_hex(video_right));
      vector.video_bottom = static_cast<std::int32_t>(parse_hex(video_bottom));
      vector.hook = parse_hex(hook);
      vector.overlay = parse_hex(overlay);
    }
    if (vector.operation >= 15U && vector.operation <= 17U) {
      row >> std::hex >> vector.open_success_attempt >> vector.play_loop >>
          vector.play_continue >> vector.play_keep_open >>
          vector.retry_result >> vector.unused_argument >>
          vector.input_callback_count >> vector.stop_after_pump >>
          vector.completion_after_pump >> vector.motion_result;
    }
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

namespace detail {

inline std::string events;
inline const Vector* current = nullptr;
inline std::uint32_t message_box_calls = 0;
inline std::uint32_t active_window_calls = 0;
inline std::uint32_t thread_id_calls = 0;
inline std::uint32_t hook_install_calls = 0;
inline std::uint32_t menu_lock_calls = 0;
inline std::uint32_t menu_enable_calls = 0;
inline std::uint32_t prepare_calls = 0;
inline std::uint32_t palette_zero_calls = 0;
inline std::uint32_t palette_restore_calls = 0;
inline std::uint32_t retry_prompt_calls = 0;
inline std::uint32_t pump_calls = 0;
inline std::uint32_t input_callback_calls = 0;
inline std::uint32_t motion_query_calls = 0;
inline std::uint32_t* current_player = nullptr;
inline constexpr char test_avi_path[] = {
    'T', 'E', 'S', 'T', '.', 'A', 'V', 'I', 0};

inline std::int32_t __stdcall record_unhook(void* hook) noexcept {
  events += "unhook:" + hex8(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(hook))) + '/';
  return 1;
}

inline std::int32_t __stdcall record_client_rectangle(
    void* window, void* output) noexcept {
  auto* rectangle = static_cast<NativeWindowRectangle*>(output);
  rectangle->left = 0;
  rectangle->top = 0;
  rectangle->right = static_cast<std::int32_t>(current->client_width);
  rectangle->bottom = static_cast<std::int32_t>(current->client_height);
  events += "client:" + hex8(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex8(static_cast<std::uint32_t>(rectangle->right)) + ':' +
      hex8(static_cast<std::uint32_t>(rectangle->bottom)) + '/';
  return 1;
}

inline std::int32_t __stdcall record_client_to_screen(
    void* window, void* output) noexcept {
  auto* point = static_cast<NativeWindowPoint*>(output);
  events += "screen:" + hex8(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex8(static_cast<std::uint32_t>(point->x)) + ':' +
      hex8(static_cast<std::uint32_t>(point->y)) + '/';
  point->x += 100;
  point->y += 200;
  return 1;
}

inline std::int32_t __stdcall record_set_window_position(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height, std::uint32_t flags) noexcept {
  events += "setpos:" + hex8(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex8(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(insert_after))) + ':' +
      hex8(static_cast<std::uint32_t>(x)) + ':' +
      hex8(static_cast<std::uint32_t>(y)) + ':' +
      hex8(static_cast<std::uint32_t>(width)) + ':' +
      hex8(static_cast<std::uint32_t>(height)) + ':' + hex8(flags) + '/';
  return 1;
}

inline std::int32_t __stdcall record_invalidate(
    void* window, const void* rectangle, std::int32_t erase) noexcept {
  events += "invalidate:" + hex8(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex8(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(rectangle))) + ':' +
      hex8(static_cast<std::uint32_t>(erase)) + '/';
  return 1;
}

inline std::int32_t __stdcall record_update(void* window) noexcept {
  events += "update:" + hex8(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + '/';
  return 1;
}

inline std::int32_t __stdcall record_message_box(
    void*, const char*, const char*, std::uint32_t) noexcept {
  ++message_box_calls;
  return 1;
}

inline void* __stdcall record_set_active_window(void*) noexcept {
  ++active_window_calls;
  return nullptr;
}

inline std::uint32_t __stdcall record_get_window_thread_process_id(
    void*, std::uint32_t*) noexcept {
  ++thread_id_calls;
  return 0x5678U;
}

inline void* __stdcall record_set_windows_hook_ex(
    std::int32_t, void*, void*, std::uint32_t) noexcept {
  ++hook_install_calls;
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x7777U));
}

inline void __fastcall record_menu_lock(
    void*, void*, std::int32_t) noexcept {
  ++menu_lock_calls;
}

inline void __cdecl record_menu_enable(std::uint32_t) noexcept {
  ++menu_enable_calls;
}

inline void __cdecl record_playback_prepare() noexcept {
  ++prepare_calls;
}

inline void __cdecl record_palette_rebuild(
    std::int32_t first, std::int32_t count) noexcept {
  if (first == 0 && count == 0) {
    ++palette_zero_calls;
  } else if (first == 0 && count == 0x100) {
    ++palette_restore_calls;
  }
}

inline std::int32_t __cdecl record_retry_prompt(const char*) noexcept {
  ++retry_prompt_calls;
  return static_cast<std::int32_t>(current->retry_result);
}

inline void __cdecl record_message_pump() noexcept {
  ++pump_calls;
  if (current_player == nullptr) return;
  if (current->stop_after_pump == pump_calls) current_player[5] = 0U;
  if (current->completion_after_pump == pump_calls) {
    set_avi_completion_flag_497a90(1U);
  }
}

inline void __cdecl record_input_callback(std::uint32_t) noexcept {
  ++input_callback_calls;
}

inline std::uint32_t __fastcall record_motion_query(
    void*, void*, void*) noexcept {
  ++motion_query_calls;
  return current->motion_result;
}

inline std::uint32_t __stdcall send_command(
    std::uint32_t device, std::uint32_t message, std::uintptr_t flags,
    void* parameters) noexcept {
  events += "mci:" + hex8(device) + ':' + hex8(message) + ':' +
            hex8(static_cast<std::uint32_t>(flags));
  if (parameters != nullptr) {
    auto* words = static_cast<std::uint32_t*>(parameters);
    if ((current->operation == 14U || current->operation >= 15U) &&
        current->operation <= 17U && message == 0x0803U) {
      const auto attempt = *reinterpret_cast<const std::uint32_t*>(
          static_cast<const char*>(parameters) + 0x1c);
      const auto target = current->operation >= 15U
          ? current->open_success_attempt : current->clear_after_play;
      const bool opened = target == attempt + 1U;
      if (opened) words[1] = current->device;
      events += 'O';
      events += '|';
      const auto* path = *reinterpret_cast<const char* const*>(
          static_cast<const char*>(parameters) + 0x0c);
      if (path != nullptr) events += path;
      return opened ? 0U :
          (current->mci_result != 0U ? current->mci_result : 1U);
    }
    if (message == 0x0806U) {
      events += ':' + hex8(words[0]);
    } else if (message == 0x0803U) {
      const auto* type = *reinterpret_cast<const char* const*>(
          static_cast<const char*>(parameters) + 8);
      events += ":open=";
      events += type != nullptr ? type : "(null)";
    } else if (message == 0x0814U) {
      events += ':' + hex8(words[2]);
      words[1] = current->status_result;
    } else if (message == 0x0843U) {
      auto* rectangle = reinterpret_cast<std::int32_t*>(
          static_cast<char*>(parameters) + 4);
      rectangle[0] = current->video_left;
      rectangle[1] = current->video_top;
      rectangle[2] = current->video_right;
      rectangle[3] = current->video_bottom;
      events += ":rect=" + hex8(static_cast<std::uint32_t>(rectangle[0])) +
                ':' + hex8(static_cast<std::uint32_t>(rectangle[1])) + ':' +
                hex8(static_cast<std::uint32_t>(rectangle[2])) + ':' +
                hex8(static_cast<std::uint32_t>(rectangle[3]));
    } else {
      events += ":ignored";
    }
  } else {
    events += ":null";
  }
  events += '/';
  if (message == 0x0806U && current->clear_after_play != 0U) {
    set_differential_global_value(0x00497ae0U, 0xffffU);
  }
  return current->mci_result;
}

struct CallbackState {
  MciSendCommandEntry entry = get_mci_send_command_entry();
  UnhookWindowsHookExEntry unhook = get_unhook_windows_hook_ex_entry();
  GetWindowRectangleEntry client = get_get_client_rectangle_entry();
  ClientToScreenEntry screen = get_client_to_screen_entry();
  SetWindowPositionEntry set_position = get_set_window_position_entry();
  FixtureInvalidateRectEntry invalidate = get_invalidate_rect_entry();
  FixtureUpdateWindowEntry update = get_update_window_entry();
  SetActiveWindowEntry set_active = get_set_active_window_entry();
  GetWindowThreadProcessIdEntry thread_process =
      get_get_window_thread_process_id_entry();
  SetWindowsHookExEntry set_hook = get_set_windows_hook_ex_entry();
  MessageBoxEntry message_box = get_message_box_entry();
  AviMenuLockEntry menu_lock = get_avi_menu_lock_entry();
  AviMenuEnableEntry menu_enable = get_avi_menu_enable_entry();
  AviPlaybackPrepareEntry playback_prepare =
      get_avi_playback_prepare_entry();
  AviPaletteRebuildEntry palette_rebuild = get_avi_palette_rebuild_entry();
  AviRetryPromptEntry retry_prompt = get_avi_retry_prompt_entry();
  AviMessagePumpEntry message_pump = get_avi_message_pump_entry();
  AviInputCallbackEntry input_callback = get_avi_input_callback_entry();
  AviMotionQueryEntry motion_query = get_avi_motion_query_entry();

  CallbackState() noexcept {
    set_mci_send_command_entry(&send_command);
    set_unhook_windows_hook_ex_entry(&record_unhook);
    set_get_client_rectangle_entry(&record_client_rectangle);
    set_client_to_screen_entry(&record_client_to_screen);
    set_set_window_position_entry(&record_set_window_position);
    set_invalidate_rect_entry(&record_invalidate);
    set_update_window_entry(&record_update);
    set_set_active_window_entry(&record_set_active_window);
    set_get_window_thread_process_id_entry(
        &record_get_window_thread_process_id);
    set_set_windows_hook_ex_entry(&record_set_windows_hook_ex);
    set_message_box_entry(&record_message_box);
    set_avi_menu_lock_entry(&record_menu_lock);
    set_avi_menu_enable_entry(&record_menu_enable);
    set_avi_playback_prepare_entry(&record_playback_prepare);
    set_avi_palette_rebuild_entry(&record_palette_rebuild);
    set_avi_retry_prompt_entry(&record_retry_prompt);
    set_avi_message_pump_entry(&record_message_pump);
    set_avi_input_callback_entry(&record_input_callback);
    set_avi_motion_query_entry(&record_motion_query);
  }
  ~CallbackState() noexcept {
    set_mci_send_command_entry(entry);
    set_unhook_windows_hook_ex_entry(unhook);
    set_get_client_rectangle_entry(client);
    set_client_to_screen_entry(screen);
    set_set_window_position_entry(set_position);
    set_invalidate_rect_entry(invalidate);
    set_update_window_entry(update);
    set_set_active_window_entry(set_active);
    set_get_window_thread_process_id_entry(thread_process);
    set_set_windows_hook_ex_entry(set_hook);
    set_message_box_entry(message_box);
    set_avi_menu_lock_entry(menu_lock);
    set_avi_menu_enable_entry(menu_enable);
    set_avi_playback_prepare_entry(playback_prepare);
    set_avi_palette_rebuild_entry(palette_rebuild);
    set_avi_retry_prompt_entry(retry_prompt);
    set_avi_message_pump_entry(message_pump);
    set_avi_input_callback_entry(input_callback);
    set_avi_motion_query_entry(motion_query);
  }
};

}  // namespace detail

inline std::string run(const Vector& vector) {
  detail::events.clear();
  detail::current = &vector;
  detail::message_box_calls = 0;
  detail::active_window_calls = 0;
  detail::thread_id_calls = 0;
  detail::hook_install_calls = 0;
  detail::menu_lock_calls = 0;
  detail::menu_enable_calls = 0;
  detail::prepare_calls = 0;
  detail::palette_zero_calls = 0;
  detail::palette_restore_calls = 0;
  detail::retry_prompt_calls = 0;
  detail::pump_calls = 0;
  detail::input_callback_calls = 0;
  detail::motion_query_calls = 0;
  detail::current_player = nullptr;
  detail::CallbackState callbacks;
  set_differential_global_value(0x00497ae0U, vector.device);
  set_game_window_handle_4b6a68(vector.window);
  set_program_instance_handle_4b6a60(0x004b6a60U);
  set_avi_hook_handle_497a98(vector.hook);
  set_avi_overlay_window_497a9c(vector.overlay);
  fixed_string_state_497a78().fill(0);

  std::uint32_t result = 0;
  std::array<std::uint32_t, 6> player{};
  detail::current_player = player.data();
  player[4] = vector.player_state_10;
  reinterpret_cast<std::uint32_t*>(fixed_string_state_497a78().data())[4] =
      vector.player_state_10;
  switch (vector.operation) {
    case 0: result = mci_playback_state_41f707(); break;
    case 1: pause_mci_playback_41f76b(); break;
    case 2:
      result = play_mci_with_notification_41f7a1(vector.window);
      break;
    case 3: pause_current_mci_audio_41f8ba(); break;
    case 4: result = resume_current_mci_audio_41f8c9(); break;
    case 5: result = initialize_avi_device_41f072(); break;
    case 6: result = initialize_avi_device_41f05f(); break;
    case 7: result = initialize_avi_device_41f7fe(); break;
    case 8: result = mci_playback_is_paused_41f6b3(); break;
    case 9:
      result = seek_and_play_avi_41f3e4(&player, vector.window);
      break;
    case 10: result = close_avi_player_41f0cb(&player, reinterpret_cast<void*>(
                  static_cast<std::uintptr_t>(vector.window)));
      break;
    case 11: result = close_fixed_avi_player_41f80d(reinterpret_cast<void*>(
                  static_cast<std::uintptr_t>(vector.window)));
      break;
    case 12: center_avi_overlay_41f2da(&player, reinterpret_cast<void*>(
                  static_cast<std::uintptr_t>(vector.window)));
      break;
    case 14:
      result = initialize_avi_player_41f13b(
          &player, reinterpret_cast<void*>(
              static_cast<std::uintptr_t>(vector.window)),
          detail::test_avi_path);
      break;
    case 16:
      detail::current_player = reinterpret_cast<std::uint32_t*>(
          fixed_string_state_497a78().data());
      play_avi_default_callback_41f862(
          static_cast<std::uint16_t>(vector.notify_result),
          static_cast<std::int32_t>(vector.play_loop),
          static_cast<std::int32_t>(vector.play_continue),
          static_cast<std::int32_t>(vector.play_keep_open),
          vector.input_callback_count);
      break;
    case 17:
      detail::current_player = reinterpret_cast<std::uint32_t*>(
          fixed_string_state_497a78().data());
      play_avi_fixed_callback_41f88f(
          static_cast<std::uint16_t>(vector.notify_result),
          static_cast<std::int32_t>(vector.play_loop),
          static_cast<std::int32_t>(vector.play_continue),
          static_cast<std::int32_t>(vector.play_keep_open));
      break;
    case 18: initialize_fixed_avi_device_41ef70(); break;
    case 15:
      result = play_avi_41f4bd(
          &player, reinterpret_cast<void*>(
              static_cast<std::uintptr_t>(vector.window)),
          static_cast<std::uint16_t>(vector.notify_result),
          static_cast<std::int32_t>(vector.play_loop),
          static_cast<std::int32_t>(vector.play_continue),
          static_cast<std::int32_t>(vector.play_keep_open),
          vector.unused_argument, vector.input_callback_count);
      break;
    case 13: center_fixed_avi_overlay_41f84f(reinterpret_cast<void*>(
                  static_cast<std::uintptr_t>(vector.window)));
      break;
    default: throw std::runtime_error("unsupported MCI operation");
  }

  detail::events += hex8(avi_mci_device_497ae0());
  detail::events += ':';
  detail::events += hex8(static_cast<std::uint32_t>(
      avi_hook_handle_497a98()));
  detail::events += ':';
  detail::events += hex8(static_cast<std::uint32_t>(
      avi_overlay_window_497a9c()));
  detail::events += ':';
  detail::events += hex8(detail::message_box_calls);
  detail::events += ':';
  detail::events += hex8(detail::active_window_calls);
  detail::events += ':';
  detail::events += hex8(detail::thread_id_calls);
  detail::events += ':';
  detail::events += hex8(detail::hook_install_calls);
  detail::events += ':';
  detail::events += hex8(detail::menu_lock_calls);
  detail::events += ':';
  detail::events += hex8(detail::menu_enable_calls);
  detail::events += ':';
  detail::events += hex8(detail::prepare_calls);
  detail::events += ':';
  detail::events += hex8(detail::palette_zero_calls);
  detail::events += ':';
  detail::events += hex8(detail::palette_restore_calls);
  detail::events += ':';
  detail::events += hex8(detail::retry_prompt_calls);
  detail::events += ':';
  detail::events += hex8(detail::pump_calls);
  detail::events += ':';
  detail::events += hex8(detail::input_callback_calls);
  detail::events += ':';
  detail::events += hex8(detail::motion_query_calls);

  std::ostringstream output;
  const auto* observed = vector.operation == 11U || vector.operation == 13U ||
          vector.operation == 16U || vector.operation == 17U ||
          vector.operation == 18U
      ? fixed_string_state_497a78().data() : reinterpret_cast<const std::uint8_t*>(
          player.data());
  const auto* object = reinterpret_cast<const std::uint32_t*>(observed);
  output << "name=" << vector.name << " result=" << hex8(result)
         << " device=" << hex8(vector.device) << " object0=" << hex8(object[0])
         << " object1=" << hex8(object[1]) << " object2=" << hex8(object[2])
         << " object3=" << hex8(object[3]) << " object10=" << hex8(object[4])
         << " object14=" << hex8(object[5]) << " events=" << detail::events;
  return output.str();
}

}  // namespace mci_audio_test_support
