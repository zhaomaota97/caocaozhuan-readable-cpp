#include "support/map_cursor_resolve_fixture.hpp"

#include <string>

namespace {

const map_cursor_resolve_test_support::Vector* find(
    const std::vector<map_cursor_resolve_test_support::Vector>& vectors,
    const std::string& name) {
  for (const auto& vector : vectors) if (vector.name == name) return &vector;
  return nullptr;
}

}  // namespace

int main() {
  const auto vectors = map_cursor_resolve_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/map_cursor_resolve.tsv");
  if (vectors.size() != 15U) return 10;
  const auto* const normal = find(vectors, "interior-mode0");
  const auto* const threes = find(vectors, "interior-mode1");
  const auto* const fives = find(vectors, "interior-mode3");
  const auto* const outside = find(vectors, "x-at-width");
  if (normal == nullptr || threes == nullptr || fives == nullptr ||
      outside == nullptr) return 11;

  if (map_cursor_resolve_test_support::run(*normal) !=
      "interior-mode0\t03:03\trefresh:3:3:1:1,") return 12;
  if (map_cursor_resolve_test_support::run(*threes) !=
      "interior-mode1\t03:03\tsat:3:1,sat:3:1,refresh:2:2:3:3,") return 13;
  if (map_cursor_resolve_test_support::run(*fives) !=
      "interior-mode3\t02:00\tsat:2:2,sat:0:2,refresh:0:0:5:5,") return 14;
  if (map_cursor_resolve_test_support::run(*outside) !=
      "x-at-width\tEE:EE\t") return 15;
  return 0;
}
