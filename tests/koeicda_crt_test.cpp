#include "support/koeicda_crt_fixture.hpp"

#include <cstdlib>
#include <iostream>

int main() {
  using namespace koeicda_crt_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/koeicda_crt.tsv");
  if (vectors.empty()) return 2;
  for (const auto& vector : vectors) {
    const auto actual = run(vector);
    if (actual != vector.expected) {
      std::cerr << "FAILED: " << vector.name << "\nactual:   " << actual
                << "\nexpected: " << vector.expected << '\n';
      return 1;
    }
  }
  caocao::native::run_c_initializer_finalizer();
  alignas(8) unsigned char compatibility_section[0x18]{};
  if (caocao::native::initialize_critical_section_without_spin(
          compatibility_section, 0x12345678U) != 1) {
    std::cerr << "FAILED: critical-section compatibility wrapper\n";
    return 3;
  }
  auto& dependencies = caocao::native::koeicda_crt_dependencies();
  dependencies.tls_index = 0xFFFFFFFFU;
  dependencies.lock_table[0] = {
      std::malloc(caocao::native::KoeicdaCrtLockStorage::slot_size), 0U};
  dependencies.lock_table[1] = {compatibility_section, 1U};
  caocao::native::terminate_thread_local_state();
  if (dependencies.lock_table[0].critical_section != nullptr ||
      dependencies.lock_table[1].critical_section != compatibility_section) {
    std::cerr << "FAILED: production lock-table teardown wiring\n";
    return 4;
  }
  std::cout << "Koeicda CRT wrapper tests passed\n";
  return 0;
}
