#include "support/action_panel_initialize_fixture.hpp"

#include <iostream>
#include <string>

int main() {
  using namespace action_panel_initialize_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_panel_initialize.tsv");
  if (vectors.size() != 6U) {
    std::cerr << "unexpected vector count\n";
    return 1;
  }

  const auto& full = run(vectors[0]);
  if (full.find("fields=00000003:00000005:0000000a:004b2cbc:00000002:00000016:00000015:00000005:000000bb:000000aa:000000ff:00000000:000000a5:") == std::string::npos ||
      full.find(":00000001:00000000:00000000:00000000 events=") == std::string::npos ||
      full.find("fill:00000010:00000074:000000ff;") == std::string::npos ||
      full.find("fill:00000084:00000074:00000000;") == std::string::npos ||
      full.find("expand:00000005:00000002:00000011:00000000:000000ff:000000ff;") == std::string::npos ||
      full.find("store:0000000a;") == std::string::npos) {
    std::cerr << full << '\n';
    return 1;
  }

  const auto& no_store = run(vectors[1]);
  if (no_store.find("store:") != std::string::npos) {
    std::cerr << no_store << '\n';
    return 1;
  }

  const auto& edge = run(vectors[2]);
  if (edge.find("fields=000000ff:000000fe:00000000:") == std::string::npos ||
      edge.find(":000000ff:00000020:00000010:") == std::string::npos) {
    std::cerr << edge << '\n';
    return 1;
  }

  const auto& duplicate = run(vectors[3]);
  if (duplicate.find("class:00000007:0000000b;") == std::string::npos ||
      duplicate.find("coordinates:00000007:0000c3c4;") == std::string::npos) {
    std::cerr << duplicate << '\n';
    return 1;
  }

  const auto& alternate = run(vectors[4]);
  if (alternate.find("special:00000000:00000000;") == std::string::npos ||
      alternate.find("state:00000001:00000000;") == std::string::npos) {
    std::cerr << alternate << '\n';
    return 1;
  }

  const auto& wraps = run(vectors[5]);
  if (wraps.find("class:00000002:00000080;") == std::string::npos) {
    std::cerr << wraps << '\n';
    return 1;
  }
  return 0;
}
