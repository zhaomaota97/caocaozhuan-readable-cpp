#pragma once

#include <cstdint>

namespace caocao::native {

using ForwardAudioPlayingEntry = std::uint32_t(__fastcall*)(void*, void*) noexcept;
using ForwardActionCodeEntry = std::uint8_t(__cdecl*)(const std::uint8_t*) noexcept;
using ForwardActionRangeEntry = std::uint32_t(__cdecl*)(std::uint32_t) noexcept;
using ForwardNondigitsEntry = std::uint8_t*(__fastcall*)(void*, void*) noexcept;
using ForwardInitializeEntry = void*(__fastcall*)(void*, void*) noexcept;

struct NativeForwarderDependencies {
  ForwardAudioPlayingEntry audio_is_playing;
  ForwardActionCodeEntry action_code;
  ForwardActionRangeEntry action_range;
  ForwardNondigitsEntry copy_nondigits;
  ForwardInitializeEntry initialize_text_layout;
};

NativeForwarderDependencies& native_forwarder_dependencies() noexcept;
void reset_native_forwarder_dependencies() noexcept;

std::uint32_t __fastcall cd_audio_is_playing_holder_47462c(void* holder) noexcept;
std::uint32_t __cdecl classify_tile_action_4351c0(
    const std::uint8_t* coordinate) noexcept;
std::uint8_t* __fastcall copy_selected_record_nondigits_4430e0(
    const std::uint32_t* selector) noexcept;
std::uint8_t* __cdecl copy_record_nondigits_below_512_406760(
    std::uint32_t index) noexcept;
void* __fastcall initialize_game_object_473010(void* object) noexcept;
void* __fastcall initialize_game_object_4730b0(void* object) noexcept;

}  // namespace caocao::native
