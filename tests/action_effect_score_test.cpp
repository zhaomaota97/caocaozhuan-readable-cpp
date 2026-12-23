#include "support/action_effect_score_fixture.hpp"

#include <array>
#include <iostream>
#include <string>

int main() {
  const auto vectors = action_effect_score_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_effect_score.tsv");
  if (vectors.size() != 16U) return 1;
  const std::array<const char*, 16> expected{
      "00000000", "00000032", "00000000", "0000007d",
      "00000064", "00000005", "00000005", "00000070",
      "000000c8", "0000000a", "000000e0", "00000032",
      "00000032", "00000005", "00000064", "000000c8"};
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto row = action_effect_score_test_support::run(vectors[index]);
    const auto expected_text = std::string(" result=") + expected[index] +
                               " events=";
    if (row.find(expected_text) == std::string::npos) {
      std::cerr << "unexpected result: " << row << '\n';
      return 1;
    }
  }
  const auto ordinary_high =
      action_effect_score_test_support::run(vectors[5]);
  if (ordinary_high.find("subtract:0000000a:00000005;subtract:0000000a:00000005;")
      == std::string::npos) {
    std::cerr << "ordinary high calls: " << ordinary_high << '\n';
    return 1;
  }
  const auto attack_high =
      action_effect_score_test_support::run(vectors[9]);
  if (attack_high.find("subtract:00000020:00000050;") == std::string::npos ||
      attack_high.find("state:00492f90:00000000;") == std::string::npos) {
    std::cerr << "attack high calls: " << attack_high << '\n';
    return 1;
  }
  if (action_effect_score_test_support::run(vectors[11]).find("attack:")
      != std::string::npos) {
    std::cerr << "action 0x16 entered attack path\n";
    return 1;
  }
  if (action_effect_score_test_support::run(vectors[0]).find("score:")
      != std::string::npos) {
    std::cerr << "zero gate called score\n";
    return 1;
  }
  return 0;
}
