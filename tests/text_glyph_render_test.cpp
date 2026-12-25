#include "support/text_glyph_render_fixture.hpp"

#include <cstdlib>
#include <iostream>
#include <string>

namespace {

void check(bool value, int line) {
  if (!value) {
    std::cerr << "check failed at line " << line << '\n';
    std::exit(1);
  }
}

}  // namespace

int main() {
  const auto vectors = text_glyph_render_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/text_glyph_render.tsv");
  check(vectors.size() == 10U, __LINE__);
  for (const auto& vector : vectors) {
    const auto row = text_glyph_render_test_support::run(vector);
    check(row.find("name=" + vector.name) == 0U, __LINE__);
    check(row.find(" result=00000000 ") != std::string::npos, __LINE__);
    check(row.find("|D:") != std::string::npos, __LINE__);
  }

  const auto digit = text_glyph_render_test_support::run(vectors[0]);
  check(digit.find("B1:") == std::string::npos, __LINE__);
  check(digit.find(" events=C:00000000:00000012:00000000|D:") !=
            std::string::npos, __LINE__);
  const auto wide = text_glyph_render_test_support::run(vectors[2]);
  check(wide.find("B2:0000a1a1") != std::string::npos, __LINE__);
  const auto shadow = text_glyph_render_test_support::run(vectors[5]);
  check(shadow.find("C:00000004:00000007:00000000|D:") !=
            std::string::npos, __LINE__);
  const auto tail = text_glyph_render_test_support::run(vectors[4]);
  check(tail.find("C:00000000:00000012:0000002a|D:") !=
            std::string::npos, __LINE__);
  check(tail.find("|C:00000003:00000012:0000002a") !=
            std::string::npos, __LINE__);
  return 0;
}
