#include "support/action_image_refresh_fixture.hpp"

#include <iostream>

int main() {
  using namespace action_image_refresh_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_image_refresh.tsv");
  if (vectors.size() != 8U) return 10;
  for (const auto& vector : vectors) {
    const auto row = run(vector);
    const bool bypass = vector.requested_state == vector.reported_state;
    if (bypass) {
      if (row.find("container=") != std::string::npos) return 11;
    } else if (row.find("reverse=00000030:00000060:") == std::string::npos ||
               row.find(":00001200;") == std::string::npos ||
               row.find("reverse=00000030:00000030:") == std::string::npos ||
               row.find(":00000900;") == std::string::npos) {
      return 12;
    }
  }
  return 0;
}
