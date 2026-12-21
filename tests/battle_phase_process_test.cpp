#include "support/battle_phase_process_fixture.hpp"

#include <iostream>
#include <string>

int main() {
  using namespace battle_phase_process_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/battle_phase_process.tsv");
  if (vectors.size() != 5U) return 5;
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto actual = run(vectors[index]);
    if (actual.find("events=update-title:004b6bc0:0;menu:00000000;clear;hide;") ==
        std::string::npos) {
      std::cerr << "initial sequence mismatch at row " << index + 2U << '\n';
      return 12;
    }
    const auto expected_window = "update-window:" +
        battle_phase_process_test_support::hex32(
            vectors[index].game_window) + ';';
    if (actual.find(expected_window) == std::string::npos) {
      std::cerr << "game window load mismatch at row " << index + 2U << '\\n';
      return 15;
    }
    const bool active = vectors[index].receiver_state == 2U;
    if ((actual.find("sequence:00492f90:00000000;") != std::string::npos) !=
        active) {
      std::cerr << "receiver state gate mismatch at row " << index + 2U
                << '\n';
      return 13;
    }
    if (active !=
        (actual.find("reset-session;reset-layout;prompt;") !=
         std::string::npos)) {
      std::cerr << "tail sequence mismatch at row " << index + 2U << '\n';
      return 14;
    }
  }
  return 0;
}
