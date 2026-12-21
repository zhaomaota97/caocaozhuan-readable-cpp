#include "support/action_map_refresh_fixture.hpp"

#include <iostream>

int main() {
  using namespace action_map_refresh_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_map_refresh.tsv");
  if (vectors.size() != 9U) return 10;
  for (const auto& vector : vectors) {
    const auto row = run(vector);
    if (vector.state != 2U) {
      if (row.find("camera-") != std::string::npos ||
          row.find("render=") != std::string::npos) {
        std::cerr << vector.name << ": state bypass failed\n";
        return 11;
      }
    } else if (row.find("camera-y=") == std::string::npos ||
               row.find("camera-x=") == std::string::npos ||
               row.find(":00000001:00000001;") == std::string::npos) {
      std::cerr << vector.name << ": render path incomplete\n";
      return 12;
    }
  }
  return 0;
}
