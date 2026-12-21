#include "support/map_initialization_fixture.hpp"

#include <algorithm>
#include <exception>

namespace {

bool has(const std::string& text, const char* fragment) {
  return text.find(fragment) != std::string::npos;
}

}  // namespace

int main() {
  using namespace map_initialization_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/map_initialization.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(),
                          [name](const auto& vector) {
                            return vector.name == name;
                          });
    };

    const auto zero = find("zero-size");
    if (zero == vectors.end() || run(*zero) !=
        "name=zero-size trace=select=00000003;mode=00000007;"
        "configure=00000000:00000012:00000000;retain;lookup;"
        "bitmap=00000002:00000003:00000000:00000000:50000000;reachable;"
        "viewport;select=00000003;release;select=00000000;"
        "configure=00000004:00000012:00000000;active=60000000;"
        " fields=00000000") {
      return 10;
    }

    const auto exact = find("exact-one-cell");
    if (exact == vectors.end() || !has(run(*exact),
        "bitmap=00000000:00000000:00000006:00000006:50000000;")) {
      return 11;
    }

    const auto truncated = find("truncated-cell-extents");
    if (truncated == vectors.end() || !has(run(*truncated),
        "bitmap=00000000:00000000:00000000:00000006:50000000;")) {
      return 12;
    }

    const auto two_cells = find("two-by-three-cells");
    if (two_cells == vectors.end() || !has(run(*two_cells),
        "bitmap=00000007:00000009:0000000c:00000012:50000000;")) {
      return 13;
    }

    const auto negative = find("signed-negative-extents");
    if (negative == vectors.end()) return 14;
    const auto negative_row = run(*negative);
    if (!has(negative_row,
             "bitmap=00000000:00000000:00000000:fffffff4:50000000;") ||
        !has(negative_row,
             "release;select=00000000;configure=00000004:00000012:00000000;"
             "active=60000000;")) {
      return 15;
    }

    const auto wrapped = find("high-bit-width-wrap");
    if (wrapped == vectors.end() || !has(run(*wrapped),
        "bitmap=00000000:00000000:f0000004:f0000004:50000000;")) {
      return 16;
    }
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
