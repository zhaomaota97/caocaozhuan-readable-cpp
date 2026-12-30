#include "support/startup_attract_loop_fixture.hpp"

#include <caocao/native/game_globals.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/scalar_fields.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <array>
#include <cstdint>

int main() {
  using namespace startup_attract_loop_test_support;
  const auto local_transition =
      caocao::native::attract_transition_state();
  if (reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr)) !=
      0x00400000U) {
    return 16;
  }
  auto* const native_transition_slot =
      reinterpret_cast<std::uint32_t*>(0x004ABF9CU);
  const auto original_native_transition = *native_transition_slot;
  DWORD original_protection = 0;
  if (VirtualProtect(native_transition_slot, sizeof(*native_transition_slot),
                     PAGE_READWRITE, &original_protection) == FALSE) {
    return 12;
  }
  caocao::native::set_native_image_mapped(true);
  caocao::native::attract_transition_state() = 0xA55A1234U;
  if (*reinterpret_cast<const std::uint32_t*>(0x004ABF9CU) !=
      0xA55A1234U) {
    caocao::native::set_native_image_mapped(false);
    *native_transition_slot = original_native_transition;
    VirtualProtect(native_transition_slot, sizeof(*native_transition_slot),
                   original_protection, &original_protection);
    return 13;
  }
  *native_transition_slot = 2U;
  std::array<std::uint8_t, 0x6c> records{};
  (void)caocao::native::initialize_eight_records(records.data());
  if (*native_transition_slot != 0U) {
    caocao::native::set_native_image_mapped(false);
    *native_transition_slot = original_native_transition;
    VirtualProtect(native_transition_slot, sizeof(*native_transition_slot),
                   original_protection, &original_protection);
    return 20;
  }
  caocao::native::set_native_image_mapped(false);
  caocao::native::attract_transition_state() = local_transition;
  *native_transition_slot = original_native_transition;
  VirtualProtect(native_transition_slot, sizeof(*native_transition_slot),
                 original_protection, &original_protection);

  auto* const native_startup_mode =
      reinterpret_cast<std::uint8_t*>(0x004AC63CU);
  const auto original_startup_mode = *native_startup_mode;
  DWORD startup_mode_protection = 0;
  if (VirtualProtect(native_startup_mode, 2U, PAGE_READWRITE,
                     &startup_mode_protection) == FALSE) {
    return 17;
  }
  caocao::native::set_native_image_mapped(true);
  caocao::native::write_global_byte_set_startup_mode_slot_1(2U);
  caocao::native::write_global_byte_set_startup_mode_slot_2(0xABU);
  if (*native_startup_mode != 2U || native_startup_mode[1] != 0xABU) {
    caocao::native::set_native_image_mapped(false);
    *native_startup_mode = original_startup_mode;
    VirtualProtect(native_startup_mode, 2U, startup_mode_protection,
                   &startup_mode_protection);
    return 18;
  }
  caocao::native::write_global_byte_set_startup_mode_slot_1(3U);
  if (!caocao::native::configuration_byte_is_three()) {
    caocao::native::set_native_image_mapped(false);
    *native_startup_mode = original_startup_mode;
    VirtualProtect(native_startup_mode, 2U, startup_mode_protection,
                   &startup_mode_protection);
    return 19;
  }
  caocao::native::set_native_image_mapped(false);
  *native_startup_mode = original_startup_mode;
  VirtualProtect(native_startup_mode, 2U, startup_mode_protection,
                 &startup_mode_protection);

  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/startup_attract_loop.tsv");
  if (vectors.size() != 9U) return 10;
  for (const auto& vector : vectors) {
    if (run(vector).empty()) return 11;
  }

  DWORD mapped_original_protection = 0;
  if (VirtualProtect(native_transition_slot, sizeof(*native_transition_slot),
                     PAGE_READWRITE, &mapped_original_protection) == FALSE) {
    return 14;
  }
  caocao::native::set_native_image_mapped(true);
  (void)run(vectors.front());
  const auto mapped_state = caocao::native::attract_transition_state();
  caocao::native::set_native_image_mapped(false);
  *native_transition_slot = original_native_transition;
  VirtualProtect(native_transition_slot, sizeof(*native_transition_slot),
                 mapped_original_protection, &mapped_original_protection);
  if (mapped_state != 0U) {
    return 15;
  }
  return 0;
}
