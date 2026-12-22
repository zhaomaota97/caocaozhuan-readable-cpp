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
  enable_game_menu(value);
}

void __fastcall default_clear_status(void* object, void*) noexcept {
  set_low_four_bits(object, nullptr);
}

void __fastcall default_close_status(void* object, void*) noexcept {
  close_status_dialogs(object, nullptr);
}

void __fastcall default_store_condition(
    void* object, void*, std::uint32_t value) noexcept {
  store_u8_default_store_condition_byte_01(object, value);
}

constexpr LoadStateSequenceDependencies kDefaultDependencies = {
    &empty_cdecl_invoke_slot_2,
    &load_state_dialog,
    &default_enable_menu,
    &default_clear_status,
    &release_and_fade_loaded_palette,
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

std::uint32_t __cdecl finish_load_state() noexcept {
  auto& access = load_state_sequence_dependencies();
  const auto mode = access.read_mode();
  const auto result = access.load_dialog();
  if (result == 0U) return result;

  access.enable_menu(0U);
  switch (mode) {
    case 2U:
      access.clear_fixed_fixed_receiver_wrapper_dependencies(
          reinterpret_cast<void*>(kStatusObject496f38), nullptr);
      access.release_and_fade();
      access.close_fixed_load_state_sequence_dependencies(
          reinterpret_cast<void*>(kStatusObject496f38), nullptr);
      break;
    case 3U:
      access.store_fixed(
          reinterpret_cast<void*>(kConditionObject4b3d08), nullptr, 5U);
      break;
    default:
      break;
  }
  return result;
}

}  // namespace caocao::native
