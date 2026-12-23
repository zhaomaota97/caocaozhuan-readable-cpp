#include "support/scene_status_selection_update_fixture.hpp"

#include <iostream>
#include <string>

int main() {
  using namespace scene_status_selection_update_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR
      "/tests/vectors/scene_status_selection_update.tsv");
  if (vectors.size() != 9U) {
    std::cerr << "unexpected vector count: " << vectors.size() << '\n';
    return 10;
  }

  const auto query_zero = run(vectors[0]);
  if (query_zero.find("resolve=00000080:00202000;query=00000000;state=") ==
          std::string::npos ||
      query_zero.find(":0000:0007:0012:789a;") == std::string::npos) {
    return 11;
  }

  const auto changed = run(vectors[2]);
  if (changed.find("resource=00010000;") == std::string::npos ||
      changed.find("menu;") != std::string::npos) return 12;

  const auto menu = run(vectors[3]);
  if (menu.find("resource=abcd0001;menu;") == std::string::npos) return 13;

  const auto full = run(vectors[5]);
  if (full.find("pair=002001c0:00300000:3456;") == std::string::npos ||
      full.find("store2e=002001c0:3456;render;read3a=") ==
          std::string::npos ||
      full.find("transition=0001:0fae;store2e=002001c0:789a;render;menu;") ==
          std::string::npos ||
      full.find(":ffff:0007:0012:789a;") == std::string::npos) return 14;

  const auto sentinel = run(vectors[6]);
  if (sentinel.find("pair=002001c0:00200000:5432;") == std::string::npos ||
      sentinel.find("selected=") != std::string::npos) return 15;

  const auto high_index = run(vectors[7]);
  if (high_index.find("render;") != std::string::npos ||
      high_index.find("transition=") != std::string::npos) return 16;
  if (high_index.find(":0000:ffff:0012:") == std::string::npos) return 16;
  return 0;
}
