#include "support/exit_dispatch_fixture.hpp"
#include <caocao/native/native_object_lifecycle.hpp>

#include <iostream>

int main() {
  using namespace exit_dispatch_test_support;
  caocao::native::set_native_image_mapped(true);
  const bool mapped_state_matches =
      &caocao::native::exit_dispatch_initialized() ==
          reinterpret_cast<std::uint32_t*>(0x004BCC94U) &&
      &caocao::native::exit_dispatch_started() ==
          reinterpret_cast<std::uint32_t*>(0x004BCC90U) &&
      &caocao::native::exit_dispatch_shutdown_mode() ==
          reinterpret_cast<std::uint8_t*>(0x004BCC8CU) &&
      &caocao::native::exit_dispatch_dynamic_begin() ==
          reinterpret_cast<std::uintptr_t*>(0x004BD890U) &&
      &caocao::native::exit_dispatch_dynamic_end() ==
          reinterpret_cast<std::uintptr_t*>(0x004BD88CU) &&
      &caocao::native::exit_dispatch_first_callbacks() ==
          reinterpret_cast<std::array<std::uintptr_t, 1>*>(0x0048B130U) &&
      &caocao::native::exit_dispatch_second_callbacks() ==
          reinterpret_cast<std::array<std::uintptr_t, 2>*>(0x0048B138U);
  caocao::native::set_native_image_mapped(false);
  if (!mapped_state_matches) return 9;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/exit_dispatch.tsv");
  if (vectors.empty()) return 2;
  for (const auto& vector : vectors) {
    const auto expected = "name=" + vector.name + " " + vector.expected;
    const auto actual = run(vector);
    if (actual != expected) {
      std::cerr << "expected=" << expected << "\nactual=" << actual << '\n';
      return 1;
    }
  }
  return 0;
}
