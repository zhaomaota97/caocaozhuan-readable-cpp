#include "support/startup_attract_loop_fixture.hpp"

#include <caocao/native/native_object_lifecycle.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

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
  caocao::native::set_native_image_mapped(false);
  caocao::native::attract_transition_state() = local_transition;
  *native_transition_slot = original_native_transition;
  VirtualProtect(native_transition_slot, sizeof(*native_transition_slot),
                 original_protection, &original_protection);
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
