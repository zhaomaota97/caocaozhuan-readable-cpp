#include <caocao/native/action_tile_sound.hpp>

#include <caocao/native/direct_sound.hpp>
#include <caocao/native/tile_lookup.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kActionSoundState = 0x004B69B0U;

std::uint8_t __cdecl default_action_code(
    const std::uint8_t* coordinates) noexcept {
  return action_code_at_tile_435991(coordinates);
}

void __fastcall default_play_sound(
    void* state, std::int32_t sound, std::int32_t restart) noexcept {
  play_sound_reset_47467a(
      static_cast<DirectSoundState*>(state), sound, restart);
}

constexpr ActionTileSoundDependencies kDefaultDependencies = {
    &default_action_code,
    &default_play_sound,
};

ActionTileSoundDependencies dependencies = kDefaultDependencies;

void __cdecl default_pointer_dispatch(
    std::uint32_t selector, std::uint32_t packed_coordinates) noexcept {
  play_action_tile_sound_43f38b(selector, packed_coordinates);
}

constexpr ActionPointerSoundDependencies kDefaultPointerDependencies = {
    &default_pointer_dispatch,
};

ActionPointerSoundDependencies pointer_dependencies =
    kDefaultPointerDependencies;

std::int32_t action_code_sound(std::uint8_t action_code) noexcept {
  switch (action_code) {
    case 2:
      return 0x1B;
    case 7:
      return 0x1A;
    case 9:
      return 0x1D;
    case 10:
      return 0x1C;
    case 13:
      return 0x1D;
    default:
      return -1;
  }
}

std::int32_t selector_sound(std::uint8_t selector) noexcept {
  switch (selector) {
    case 0x00:
    case 0x03:
    case 0x04:
    case 0x0B:
    case 0x0D:
      return 0x18;
    case 0x05:
    case 0x15:
    case 0x16:
      return 0x19;
    default:
      return 0x17;
  }
}

}  // namespace

ActionTileSoundDependencies& action_tile_sound_dependencies() noexcept {
  return dependencies;
}

void reset_action_tile_sound_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

ActionPointerSoundDependencies& action_pointer_sound_dependencies() noexcept {
  return pointer_dependencies;
}

void reset_action_pointer_sound_dependencies() noexcept {
  pointer_dependencies = kDefaultPointerDependencies;
}

void __cdecl play_action_tile_sound_43f38b(
    std::uint32_t selector, std::uint32_t packed_coordinates) noexcept {
  const auto selector_byte = static_cast<std::uint8_t>(selector);
  if (selector_byte == 0x14U) return;

  const auto coordinates = static_cast<std::uint16_t>(packed_coordinates);
  const auto x = static_cast<std::uint8_t>(coordinates);
  const auto y = static_cast<std::uint8_t>(coordinates >> 8U);
  std::uint8_t action_code = 0x1EU;
  if (x != 0xFFU || y != 0xFFU) {
    action_code = action_tile_sound_dependencies().action_code_at_tile(
        reinterpret_cast<const std::uint8_t*>(&coordinates));
  }

  auto sound = action_code_sound(action_code);
  if (sound < 0) sound = selector_sound(selector_byte);
  action_tile_sound_dependencies().play_sound_reset(
      reinterpret_cast<void*>(kActionSoundState), sound, 0);
}

void __cdecl play_action_sound_43f4d3(std::uint32_t selector) noexcept {
  action_pointer_sound_dependencies().dispatch_action_sound(selector, 0xFFFFU);
}

}  // namespace caocao::native
