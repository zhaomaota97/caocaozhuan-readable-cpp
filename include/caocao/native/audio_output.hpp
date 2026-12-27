#pragma once

#include <cstdint>

namespace caocao::native {

enum class AudioRequestKind : std::uint8_t {
  sound,
  cd_audio,
  music_helper,
  mci,
  avi,
};

enum class AudioRequestAction : std::uint8_t {
  play,
  stop,
  pause,
  resume,
  initialize,
  query,
  open,
  close,
  seek,
  launch,
  unsupported,
  other,
};

struct AudioRequest {
  AudioRequestKind kind = AudioRequestKind::sound;
  AudioRequestAction action = AudioRequestAction::other;
  const char* target = nullptr;
  std::int32_t value = 0;
  std::uint32_t detail = 0;
  std::uint32_t flags = 0;
};

// Record the platform request even when muted. Runtime traces intentionally
// describe the attempted native operation rather than the suppressed result.
void record_audio_request(const AudioRequest& request) noexcept;

inline bool audio_output_muted = false;

inline void set_audio_output_muted(bool muted) noexcept {
  audio_output_muted = muted;
}

inline bool is_audio_output_muted() noexcept {
  return audio_output_muted;
}

}  // namespace caocao::native
