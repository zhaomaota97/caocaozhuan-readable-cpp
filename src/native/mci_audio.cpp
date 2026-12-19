#include <caocao/native/game_globals.hpp>
#include <caocao/native/window_state.hpp>

#include <cstdint>

namespace caocao::native {

namespace {

struct MciStatusParameters {
  std::uintptr_t callback;
  std::uint32_t return_value;
  std::uint32_t item;
  std::uint32_t track;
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

}  // namespace caocao::native
