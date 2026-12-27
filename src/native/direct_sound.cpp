#include <caocao/native/direct_sound.hpp>

#include <caocao/native/audio_output.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <caocao/native/game_globals.hpp>
#include <caocao/native/mouse_input.hpp>

#include <array>
#include <cstdint>
#include <string>

namespace caocao::native {
namespace {

constexpr std::uint32_t kSoundEnabledMask = 0x1000U;
constexpr std::uint32_t kSndAsync = 0x1U;
constexpr std::uint32_t kSndNoDefault = 0x2U;
constexpr std::uint32_t kSndLoop = 0x8U;
constexpr std::uint32_t kSndNoStop = 0x10U;
constexpr std::uint32_t kBaseFlags = kSndAsync | kSndNoDefault;
constexpr std::uint32_t kRetryTicks = 6U;

std::int32_t __stdcall default_play_sound(
    const char* sound, std::uint32_t flags) noexcept {
  record_audio_request({
      AudioRequestKind::sound,
      sound != nullptr ? AudioRequestAction::play : AudioRequestAction::stop,
      sound,
      0,
      0,
      flags,
  });
  if (is_audio_output_muted()) return 1;
  return ::sndPlaySoundA(sound, flags);
}

std::uint32_t __stdcall default_get_current_directory(
    std::uint32_t size, char* buffer) noexcept {
  return ::GetCurrentDirectoryA(size, buffer);
}

void __cdecl default_wait(std::uint32_t ticks) noexcept {
  wait_for_optional_delay(static_cast<std::int32_t>(ticks));
}

constexpr DirectSoundDependencies kDefaultDependencies = {
    &default_play_sound,
    &default_get_current_directory,
    &default_wait,
    &read_global_pulse_status_mask,
};

DirectSoundDependencies dependencies = kDefaultDependencies;

char digit_byte(std::int32_t value) noexcept {
  return static_cast<char>(
      static_cast<unsigned char>(value + static_cast<std::int32_t>('0')));
}

bool make_sound_file_name(std::int32_t sound, std::string& name) {
  if (sound < 200) {
    if (sound < 100) {
      if (sound > 42) return false;
      name = "SE00.WAV";
      name[2] = digit_byte(sound / 10);
      name[3] = digit_byte(sound % 10);
      return true;
    }
    if (sound > 136) return false;
    const auto adjusted = sound - 100;
    name = "SE_M_00.WAV";
    name[5] = digit_byte(adjusted / 10);
    name[6] = digit_byte(adjusted % 10);
    return true;
  }

  if (sound > 208) return false;
  const auto adjusted = sound - 200;
  name = "SE_E_00.WAV";
  name[5] = digit_byte(adjusted / 10);
  name[6] = digit_byte(adjusted % 10);
  return true;
}

std::string make_sound_path(const std::string& file_name) {
  std::array<char, 0x104> current_directory{};
  (void)direct_sound_dependencies().get_current_directory(
      0x104U, current_directory.data());
  std::string path(current_directory.data());
  path.push_back('\\');
  path += file_name;
  return path;
}

}  // namespace

DirectSoundDependencies& direct_sound_dependencies() noexcept {
  return dependencies;
}

void reset_direct_sound_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall stop_direct_sound_play_direct_sound(DirectSoundState* state) noexcept {
  (void)direct_sound_dependencies().play_sound(nullptr, 0U);
  state->current_sound = -1;
  state->auxiliary = 0U;
}

void __fastcall play_sound_reset(
    DirectSoundState* state, std::int32_t sound,
    std::int32_t restart) noexcept {
  const auto mode = restart != 0 ? 0xffff : 1;
  (void)play_direct_sound(state, sound, mode, 0);
}

void __fastcall stop_direct_sound_stop_direct_sound_adapter(DirectSoundState* state) noexcept {
  stop_direct_sound_play_direct_sound(state);
}

void __fastcall play_direct_sound_forced(
    DirectSoundState* state, void*, std::int32_t sound) noexcept {
  (void)play_direct_sound(state, sound, 1, 1);
}

std::int32_t __fastcall start_looping_direct_sound(
    DirectSoundState* state, void*, std::int32_t sound) noexcept {
  const auto result = play_direct_sound(state, sound, 0, 0);
  if (result != 0) state->auxiliary = 1U;
  return result;
}

void __fastcall play_direct_sound_mode(
    DirectSoundState* state, void*, std::int32_t sound,
    std::int32_t mode) noexcept {
  (void)play_direct_sound(state, sound, mode, 0);
}

void __fastcall stop_active_direct_sound(
    DirectSoundState* state) noexcept {
  if (state->auxiliary != 0U) {
    (void)direct_sound_dependencies().play_sound(nullptr, 0U);
  }
}

std::int32_t __fastcall resume_direct_sound(
    DirectSoundState* state) noexcept {
  if (state->auxiliary == 0U || state->current_sound == -1) return 1;
  state->auxiliary = 0U;
  return start_looping_direct_sound(
      state, nullptr, state->current_sound);
}

std::int32_t __fastcall play_direct_sound(
    DirectSoundState* state, std::int32_t sound, std::int32_t mode,
    std::int32_t force) noexcept {
  auto& hooks = direct_sound_dependencies();
  if ((hooks.enabled_word() & kSoundEnabledMask) == 0U ||
      state->auxiliary != 0U) {
    return 0;
  }

  std::string file_name;
  if (!make_sound_file_name(sound, file_name)) return 0;
  const auto path = make_sound_path(file_name);

  if (mode == 1) {
    if (state->current_sound == sound || force != 0) {
      (void)hooks.play_sound(path.c_str(), kBaseFlags | kSndNoStop);
      return 1;
    }
    stop_direct_sound_play_direct_sound(state);
    state->current_sound = sound;
    return hooks.play_sound(path.c_str(), kBaseFlags);
  }

  if (mode == 0xffff) {
    stop_direct_sound_play_direct_sound(state);
    state->current_sound = sound;
    return hooks.play_sound(path.c_str(), kBaseFlags);
  }

  stop_direct_sound_play_direct_sound(state);
  if (mode == 0) {
    state->current_sound = sound;
    return hooks.play_sound(path.c_str(), kBaseFlags | kSndLoop);
  }

  state->current_sound = sound;
  std::int32_t completed = 0;
  do {
    const auto result = hooks.play_sound(
        path.c_str(), kBaseFlags | kSndNoStop);
    if (result != 0) ++completed;
    hooks.wait(kRetryTicks);
  } while (completed < mode);
  state->current_sound = -1;
  return 1;
}

void __fastcall play_direct_sound_selector(
    DirectSoundState* state, void*, std::int32_t sound,
    std::int32_t mode) noexcept {
  if (mode == 0) {
    stop_direct_sound_play_direct_sound(state);
    (void)start_looping_direct_sound(state, nullptr, sound);
  } else if (mode == 0xff) {
    stop_direct_sound_play_direct_sound(state);
  } else if (mode == 1) {
    play_sound_reset(state, sound, 1);
  } else {
    play_direct_sound_mode(state, nullptr, sound, mode);
  }
}

}  // namespace caocao::native
