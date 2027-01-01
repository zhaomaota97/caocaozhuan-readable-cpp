#include "support/signal_dispatch_fixture.hpp"
#include <caocao/native/native_object_lifecycle.hpp>

#include <iostream>

int main() {
  using namespace signal_dispatch_test_support;
  caocao::native::set_native_image_mapped(true);
  const bool mapped_state_matches =
      &caocao::native::signal_dispatch_active_signal() ==
          reinterpret_cast<std::uint32_t*>(0x004BCCD4U) &&
      &caocao::native::signal_dispatch_signal_context() ==
          reinterpret_cast<std::uint32_t*>(0x0048F3CCU) &&
      &caocao::native::signal_dispatch_record_first() ==
          reinterpret_cast<std::uint32_t*>(0x0048F3C0U) &&
      &caocao::native::signal_dispatch_record_count() ==
          reinterpret_cast<std::uint32_t*>(0x0048F3C4U) &&
      &caocao::native::signal_dispatch_fixed_handlers() ==
          reinterpret_cast<std::array<std::uintptr_t, 4>*>(0x004BD030U);
  caocao::native::set_native_image_mapped(false);
  if (!mapped_state_matches) return 9;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/signal_dispatch.tsv");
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
