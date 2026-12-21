#include <caocao/native/load_state_sequence.hpp>

#include <caocao/native/menu_state.hpp>
#include <caocao/native/palette_transition.hpp>
#include <caocao/native/save_dialog.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/status_window_setup.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kStatusObject496f38 = 0x00496F38U;
constexpr std::uintptr_t kConditionObject4b3d08 = 0x004B3D08U;

void __cdecl default_enable_menu(std::uint32_t value) noexcept {
  enable_game_menu_4759bc(value);
}

void __fastcall default_clear_status(void* object, void*) noexcept {
  set_low_four_bits_41a0c0(object, nullptr);
}

void __fastcall default_close_status(void* object, void*) noexcept {
  close_status_dialogs_419fe2(object, nullptr);
}

void __fastcall default_store_condition(
    void* object, void*, std::uint32_t value) noexcept {
  store_u8_40be20(object, value);
}

constexpr LoadStateSequenceDependencies kDefaultDependencies = {
    &empty_cdecl_40b913,
    &load_state_dialog_41a347,
    &default_enable_menu,
    &default_clear_status,
    &release_and_fade_loaded_palette_41e5c2,
    &default_close_status,
    &default_store_condition,
};

LoadStateSequenceDependencies dependencies = kDefaultDependencies;

}  // namespace

LoadStateSequenceDependencies& load_state_sequence_dependencies() noexcept {
  return dependencies;
}

void reset_load_state_sequence_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl finish_load_state_41a3f9() noexcept {
  auto& access = load_state_sequence_dependencies();
  const auto mode = access.read_mode_40b913();
  const auto result = access.load_dialog_41a347();
  if (result == 0U) return result;

  access.enable_menu_4759bc(0U);
  switch (mode) {
    case 2U:
      access.clear_fixed_496f38_41a0c0(
          reinterpret_cast<void*>(kStatusObject496f38), nullptr);
      access.release_and_fade_41e5c2();
      access.close_fixed_496f38_419fe2(
          reinterpret_cast<void*>(kStatusObject496f38), nullptr);
      break;
    case 3U:
      access.store_fixed_4b3d08_40be20(
          reinterpret_cast<void*>(kConditionObject4b3d08), nullptr, 5U);
      break;
    default:
      break;
  }
  return result;
}

}  // namespace caocao::native
