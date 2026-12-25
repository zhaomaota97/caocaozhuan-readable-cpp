#pragma once

namespace caocao::native {

inline bool audio_output_muted = false;

inline void set_audio_output_muted(bool muted) noexcept {
  audio_output_muted = muted;
}

inline bool is_audio_output_muted() noexcept {
  return audio_output_muted;
}

}  // namespace caocao::native
