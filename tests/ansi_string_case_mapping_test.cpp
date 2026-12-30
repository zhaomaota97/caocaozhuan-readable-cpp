#include "support/ansi_string_case_mapping_fixture.hpp"

#include <caocao/native/ansi_string_case_mapping.hpp>
#include <caocao/native/startup_heap.hpp>

#include <iostream>

namespace {

bool verify_default_dependencies() {
  using namespace caocao::native;
  reset_ansi_string_case_dependencies();
  if (initialize_startup_heap() == 0) return false;

  auto& hooks = ansi_string_case_dependencies();
  void* const buffer = hooks.allocate_buffer(0x1000);
  const auto address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(buffer));
  const bool private_allocation =
      buffer != nullptr && heap_block_size(address) >= 0x1000U;
  hooks.release_buffer(buffer);
  reset_ansi_string_case_dependencies();
  return private_allocation;
}

}  // namespace

int main() {
  if (!verify_default_dependencies()) return 2;
  const auto vectors = ansi_string_case_mapping_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/ansi_string_case_mapping.tsv");
  if (vectors.empty()) return 1;
  for (const auto& vector : vectors) {
    const auto actual = ansi_string_case_mapping_test_support::run(vector);
    const auto expected = "name=" + vector.name + ' ' + vector.expected;
    if (actual != expected) return 1;
  }
  std::cout << "ANSI string-case snapshots verified";
  return 0;
}
