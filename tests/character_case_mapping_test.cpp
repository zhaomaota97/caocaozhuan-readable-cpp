#include "support/character_case_mapping_fixture.hpp"

#include <caocao/native/native_object_lifecycle.hpp>

#include <exception>
#include <iostream>

int main() {
  try {
    caocao::native::set_native_image_mapped(true);
    const bool mapped_state_matches =
        &caocao::native::character_case_mapping_locale() ==
            reinterpret_cast<void**>(0x004BCCC0U) &&
        &caocao::native::character_case_mapping_code_page_version() ==
            reinterpret_cast<std::int32_t*>(0x0049179CU) &&
        &caocao::native::character_case_mapping_ansi_flags() ==
            reinterpret_cast<const std::uint16_t**>(0x00491590U);
    caocao::native::set_native_image_mapped(false);
    if (!mapped_state_matches) return 2;
    const auto vectors = character_case_mapping_test_support::load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/character_case_mapping.tsv");
    if (vectors.size() != 20U) {
      std::cerr << "unexpected character-case vector count\n";
      return 1;
    }
    for (const auto& vector : vectors) {
      const auto actual = character_case_mapping_test_support::run(vector);
      const auto expected = "name=" + vector.name + " " + vector.expected;
      if (actual != expected) {
        std::cerr << "vector mismatch: " << vector.name << "\nactual:   "
                  << actual << "\nexpected: " << expected << '\n';
        return 1;
      }
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
