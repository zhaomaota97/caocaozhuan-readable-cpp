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

}  // namespace caocao::native
