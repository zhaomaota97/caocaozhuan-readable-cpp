#include "support/battle_phase_state_machine_fixture.hpp"

#include <exception>
#include <iostream>
#include <string>

int main() {
  try {
    using namespace battle_phase_state_machine_test_support;
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/battle_phase_state_machine.tsv");
    if (vectors.size() != 10U) return 10;
    for (const auto& vector : vectors) {
      const auto actual = run(vector);
      if (actual.rfind(vector.name + '|', 0U) != 0U) return 11;
    }

    const auto tail_only = run(vectors[0]);
    if (tail_only.find("menu=") != std::string::npos ||
        tail_only.find("process=self;") == std::string::npos ||
        tail_only.find(":trigger=55") == std::string::npos) return 12;

    const auto configured_reset = run(vectors[2]);
    if (configured_reset.find("scanned=00000023;") == std::string::npos ||
        configured_reset.find("config=+00000000;") == std::string::npos ||
        configured_reset.find(":trigger=77") == std::string::npos ||
        configured_reset.find("reset=+00000000:00000000:00000000;") ==
            std::string::npos) return 13;

    const auto three_zero_records = run(vectors[3]);
    if (three_zero_records.find("config=") != std::string::npos ||
        three_zero_records.find("reset=+00000048:00000000:00000000;") ==
            std::string::npos) return 14;

    const auto multi_step = run(vectors[4]);
    if (multi_step.find("phase=self:00000009;") == std::string::npos ||
        multi_step.find("weather=self:000000ff;phase=self:00000000;")
                == std::string::npos ||
        multi_step.find("menu=00000002:0048e220;") == std::string::npos) {
      return 15;
    }

    const auto cleanup = run(vectors[5]);
    if (cleanup.find(
            "clear=self;hide;title=004b6bc0:00000000;palette;"
            "layout;session;") == std::string::npos ||
        cleanup.find("menu=") != std::string::npos) return 16;

    const auto second_phase_cleanup = run(vectors[6]);
    if (second_phase_cleanup.find("weather=") == std::string::npos ||
        second_phase_cleanup.find("palette;") == std::string::npos) return 17;
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
