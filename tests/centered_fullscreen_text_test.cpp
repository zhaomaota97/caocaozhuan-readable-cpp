#include "support/centered_fullscreen_text_fixture.hpp"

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

std::size_t occurrences(const std::string& value,
                        const std::string& needle) {
  std::size_t count = 0;
  for (auto offset = value.find(needle); offset != std::string::npos;
       offset = value.find(needle, offset + needle.size())) {
    ++count;
  }
  return count;
}
}  // namespace

int main() {
  using namespace centered_fullscreen_text_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/centered_fullscreen_text.tsv");
  expect(vectors.size() == 15U);

  const std::string expected_x[] = {
      "00000004", "00000005", "00000000", "c7ffffff", "78000001",
      "00000000", "fffffff2", "00000000", "00000004", "00000005",
      "00000000", "b8000000", "00000003", "00000002", "fffffffb",
  };

  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto& vector = vectors[index];
    const auto output = run(vector);
    expect(output.find("name=" + vector.name) != std::string::npos);
    expect(output.find("surface:00000012;frame+;") != std::string::npos);
    expect(output.find("surface-mode:00000007;") != std::string::npos);
    expect(output.find("lookup:004aeb50:0001b4c0:00000000:00000004;") !=
           std::string::npos);
    expect(output.find("palette:00000008:00000012:" +
                       hex32(vector.palette_address) + ';') !=
           std::string::npos);
    expect(output.find("rect:00000000:00000000:" +
                       hex32(vector.width - 1U) + ':' +
                       hex32(vector.height - 1U) + ":00000002;") !=
           std::string::npos);
    expect(output.find("configure:00000004:0000001f:00000000;") !=
           std::string::npos);
    expect(output.find("length:" + hex32(vector.text_length) + ':' +
                       text_hex(vector.text.c_str()) + ';') !=
           std::string::npos);
    expect(output.find("state:00492f38:00000004;") != std::string::npos);
    expect(output.find("move:00492f38:" + expected_x[index] +
                       ":00000001;") != std::string::npos);
    expect(output.find("color:00492f38:00000012;") != std::string::npos);
    expect(output.find("tail:00492f38:00000000;") != std::string::npos);
    expect(output.find("draw:00492f38:" +
                       text_hex(vector.text.c_str()) + ';') !=
           std::string::npos);
    expect(output.find("frame-;surface:00000000;") != std::string::npos);
    const auto frames = occurrences(output, "frame+;");
    expect(frames == (vector.function == 0x00449EA4U ? 2U : 1U));
  }

  std::cout << "O\n";
  return 0;
}
