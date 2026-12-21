#include "support/map_outline_fixture.hpp"

#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

const map_outline_test_support::Vector* find(
    const std::vector<map_outline_test_support::Vector>& vectors,
    const std::string& name) {
  for (const auto& vector : vectors) {
    if (vector.name == name) return &vector;
  }
  return nullptr;
}

}  // namespace

int main() {
  const auto vectors = map_outline_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/map_outline.tsv");
  if (vectors.size() != 36U) return 10;

  const auto* const cross_center = find(vectors, "outline00-with-center");
  const auto* const cardinal = find(vectors, "outline09-cross");
  const auto* const empty = find(vectors, "outline11-empty");
  const auto* const entire = find(vectors, "outline10-entire");
  if (cross_center == nullptr || cardinal == nullptr || empty == nullptr ||
      entire == nullptr) {
    return 11;
  }

  if (!contains(map_outline_test_support::run(*cross_center),
                "128:128,128:127,129:128,128:129,127:128,")) {
    return 12;
  }
  if (!contains(map_outline_test_support::run(*cardinal),
                "\t126:128,130:128,128:126,128:130") ||
      map_outline_test_support::run(*cardinal) !=
          "outline09-cross\t126:128,130:128,128:126,128:130,") {
    return 13;
  }
  if (map_outline_test_support::run(*empty) != "outline11-empty\t") return 14;
  if (!contains(map_outline_test_support::run(*entire), "\t0:0,1:0,2:0,")) {
    return 15;
  }
  return 0;
}
