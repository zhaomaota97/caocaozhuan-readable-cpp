#include "support/unit_effect_dispatch_fixture.hpp"

#include <iostream>

int main() {
  using namespace unit_effect_dispatch_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/unit_effect_dispatch.tsv");
  if (vectors.size() != 31U) return 10;

  for (const auto& vector : vectors) {
    const auto row = run(vector);
    if (row.find("record=") == std::string::npos ||
        row.find("coordinates;") == std::string::npos ||
        row.find("camera=") == std::string::npos ||
        row.find("origin=") == std::string::npos ||
        row.find("action;") == std::string::npos ||
        row.find("toggle=") == std::string::npos) {
      std::cerr << vector.name << ": missing common trace\n";
      return 11;
    }

    const bool no_effect = vector.name.find("effect-ff") != std::string::npos ||
        vector.name.find("-equal") != std::string::npos ||
        vector.name == "mode6-none" || vector.name == "invalid-mode";
    if (no_effect) {
      if (row.find("load=") != std::string::npos) return 12;
    } else if (row.find("load=004917b0:MEFF.E5:") == std::string::npos ||
               row.find("destroy=004917b0;") == std::string::npos) {
      std::cerr << vector.name << ": missing effect lifecycle\n";
      return 13;
    }

    if (vector.name == "unit-ff-forces-zero" &&
        row.find("attr0;") != std::string::npos) return 14;
    if (vector.name == "append-zero" &&
        row.find("present=") != std::string::npos) return 15;
    if (vector.name == "present-success" &&
        row.find("present=004917b0:00000000:00000001;") ==
            std::string::npos) return 16;
    if (vector.name == "mode6-precedence" &&
        row.find("load=004917b0:MEFF.E5:31:") == std::string::npos) return 17;
    if (vector.name == "mode6-override" &&
        row.find("load=004917b0:MEFF.E5:2c:") == std::string::npos) return 18;
  }
  return 0;
}
