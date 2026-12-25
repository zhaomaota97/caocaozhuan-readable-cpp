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
  void* const native_transition_region = VirtualAlloc(
      reinterpret_cast<void*>(0x004ABF9CU), 0x1000U,
      MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
  if (native_transition_region == nullptr) return 12;
  caocao::native::set_native_image_mapped(true);
  caocao::native::attract_transition_state() = 0xA55A1234U;
  if (*reinterpret_cast<const std::uint32_t*>(0x004ABF9CU) !=
      0xA55A1234U) {
    caocao::native::set_native_image_mapped(false);
    VirtualFree(native_transition_region, 0, MEM_RELEASE);
    return 13;
  }
  caocao::native::set_native_image_mapped(false);
  caocao::native::attract_transition_state() = local_transition;
  VirtualFree(native_transition_region, 0, MEM_RELEASE);
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/startup_attract_loop.tsv");
  if (vectors.size() != 9U) return 10;
  for (const auto& vector : vectors) {
    if (run(vector).empty()) return 11;
  }
  return 0;
}
