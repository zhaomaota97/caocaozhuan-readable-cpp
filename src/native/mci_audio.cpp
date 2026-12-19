#include <caocao/native/game_globals.hpp>
#include <caocao/native/window_state.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstdint>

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

}  // namespace

std::uint32_t mci_playback_state_41f707() noexcept {
  if (global_497ae0_is_not_ffff() == 0U) return 1U;

  const auto device = global_state_snapshot().value_497ae0;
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

void pause_mci_playback_41f76b() noexcept {
  if (global_497ae0_is_not_ffff() == 0U) return;
  const auto device = global_state_snapshot().value_497ae0;
  std::uint32_t parameters;
  get_mci_send_command_entry()(
      device, kMciPause, 0U, &parameters);
}

std::uint32_t play_mci_with_notification_41f7a1(
    std::uint32_t window) noexcept {
  std::uint32_t notification = window & 0xffffU;
  const auto device = global_state_snapshot().value_497ae0;
  get_mci_send_command_entry()(
      device, kMciPlay, 1U, &notification);
  if (global_497ae0_is_not_ffff() != 0U) return 1U;
  return mci_playback_state_41f707() != 0U ? 1U : 0U;
}

void pause_current_mci_audio_41f8ba() noexcept {
  pause_mci_playback_41f76b();
}

std::uint32_t resume_current_mci_audio_41f8c9() noexcept {
  return play_mci_with_notification_41f7a1(
      game_window_handle_4b6a68());
}

std::uint32_t initialize_avi_device_41f05f() noexcept {
  return initialize_avi_device_41f072();
}

std::uint32_t initialize_avi_device_41f072() noexcept {
  MciOpenParameters parameters{};
  parameters.device_type = "avivideo";
  const auto result = get_mci_send_command_entry()(
      0U, kMciOpen, 0x2000U, &parameters);
  return result == 0U ? 1U : 0U;
}

std::uint32_t initialize_avi_device_41f7fe() noexcept {
  return initialize_avi_device_41f072();
}

std::uint32_t mci_playback_is_paused_41f6b3() noexcept {
  if (global_497ae0_is_not_ffff() == 0U) return 0U;

  MciStatusParameters parameters;
  parameters.item = 4U;
  get_mci_send_command_entry()(
      global_state_snapshot().value_497ae0, kMciStatus, 0x100U,
      &parameters);
  return parameters.return_value == 0x211U ? 1U : 0U;
}

std::uint32_t seek_and_play_avi_41f3e4(
    void* player, std::uint32_t window) noexcept {
  auto* words = static_cast<std::uint32_t*>(player);
  words[5] = 1U;

  std::uint32_t play_parameters[3];
  play_parameters[0] = window & 0xffffU;
  play_parameters[2] = 0U;
  play_parameters[1] = 0U;
  const auto device = global_state_snapshot().value_497ae0;
  auto send = get_mci_send_command_entry();
  send(device, kMciSeek, 0x100U, nullptr);
  send(device, kMciPlay, 1U, play_parameters);
  return 1U;
}

std::uint32_t close_avi_player_41f0cb(
    void* player, void* window) noexcept {
  auto* words = static_cast<std::uint32_t*>(player);
  if (words[4] == 0U) return 1U;

  get_unhook_windows_hook_ex_entry()(
      reinterpret_cast<void*>(avi_hook_handle_497a98()));
  std::uint32_t parameters;
  get_mci_send_command_entry()(
      global_state_snapshot().value_497ae0, 0x0804U, 0U, &parameters);
  words[5] = 0U;
  words[4] = 0U;
  get_invalidate_rect_entry()(window, nullptr, 1);
  get_update_window_entry()(window);
  return 1U;
}

void center_avi_overlay_41f2da(void* player, void* window) noexcept {
  auto* words = static_cast<std::uint32_t*>(player);
  if (words[4] == 0U) return;

  NativeWindowRectangle client{};
  get_get_client_rectangle_entry()(window, &client);
  MciVideoRectangleParameters video;
  get_mci_send_command_entry()(
      global_state_snapshot().value_497ae0, 0x0843U, 0x20000U, &video);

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
      reinterpret_cast<void*>(avi_overlay_window_497a9c()), nullptr,
      object[0], object[1] + 0x10, video.right, video.bottom, 0U);
}

std::uint32_t close_fixed_avi_player_41f80d(void* window) noexcept {
  const auto result = close_avi_player_41f0cb(
      fixed_string_state_497a78().data(), window);
  rebuild_surface_palette_47c754(0, 0x100);
  return result;
}

void center_fixed_avi_overlay_41f84f(void* window) noexcept {
  center_avi_overlay_41f2da(fixed_string_state_497a78().data(), window);
}

}  // namespace caocao::native
