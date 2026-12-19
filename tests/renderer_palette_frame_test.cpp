#include "support/renderer_palette_frame_fixture.hpp"

#include <algorithm>
#include <string>

namespace {

bool has(const std::string& row, const char* text) {
  return row.find(text) != std::string::npos;
}

}  // namespace

int main() {
  using namespace renderer_palette_frame_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/renderer_palette_frame.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(),
                          [name](const auto& vector) {
                            return vector.name == name;
                          });
    };
    const auto decrement = find("frame-decrement-to-zero");
    if (decrement == vectors.end() || !has(run(*decrement),
        "result=0 counter=00000000 rect=00000100,00000040,00000000,00000000"))
      return 10;
    const auto increment = find("frame-increment");
    if (increment == vectors.end() || !has(run(*increment),
        "result=1 counter=00000004 rect=00000003,00000004,00000009,0000000a"))
      return 11;
    const auto no_decrement = find("frame-decrement-zero");
    if (no_decrement == vectors.end() || !has(run(*no_decrement),
        "result=0 counter=00000000 rect=00000003,00000004,00000009,0000000a"))
      return 12;
    const auto palette = find("palette-mode-seven");
    if (palette == vectors.end() || !has(run(*palette), "result=0"))
      return 13;
  } catch (const std::exception&) {
    return 20;
  }
  return 0;
}
