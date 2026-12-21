#include "support/notice_record_text_fixture.hpp"

#include <cstdlib>
#include <iostream>
#include <string>

namespace {
std::uint32_t checks = 0;

void expect(bool condition) {
  ++checks;
  if (condition) return;
  std::cerr << checks << '\n';
  std::exit(1);
}
}  // namespace

int main() {
  using namespace notice_record_text_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/notice_record_text.tsv");
  expect(vectors.size() == 7U);
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    expect(output.find("name=" + vector.name) != std::string::npos);
    if (vector.selector < 0x3AU) {
      expect(output.find("load:" + hex32(vector.selector) + ';') !=
             std::string::npos);
      expect(output.find("move:004b0758:00000016:") != std::string::npos);
      expect(output.find("buffer=5a5a5a5a5a5a5a5a5a5a5a5a5a5a5a5a5a5a5a5a5a5a") ==
             std::string::npos);
    } else {
      expect(output.find("load:") == std::string::npos);
      expect(output.find("move:") == std::string::npos);
      expect(output.find("buffer=5a5a5a5a5a5a5a5a5a5a5a5a5a5a5a5a5a5a5a5a5a5a") !=
             std::string::npos);
    }
  }
  std::cout << "O\n";
  return 0;
}
