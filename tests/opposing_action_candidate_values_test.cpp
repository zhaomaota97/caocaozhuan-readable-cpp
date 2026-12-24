#include <opposing_action_candidate_values_fixture.hpp>

#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

std::size_t count(const std::string& text, const std::string& part) {
  std::size_t result = 0U;
  for (std::size_t offset = 0U;
       (offset = text.find(part, offset)) != std::string::npos;
       offset += part.size()) {
    ++result;
  }
  return result;
}

} // namespace

int main() {
  const auto vectors =
      opposing_action_candidate_values_test_support::load_vectors(
          CAOCAO_SOURCE_DIR "/tests/vectors/opposing_action_candidate_values.tsv");
  if (vectors.size() != 8U) return 10;

  const auto empty = opposing_action_candidate_values_test_support::run(vectors[0]);
  if (!contains(empty, "slots=0b,ff,") || !contains(empty, "selected=0b") ||
      !contains(empty, "scores=00000000,") || !contains(empty, " c8=00 ") ||
      !contains(empty, "effect=00000009") ||
      count(empty, "effect:00:") != 2U ||
      !contains(empty, "attack-effect;") ||
      contains(empty, "prepare-visual;")) return 11;

  const auto retained_max =
      opposing_action_candidate_values_test_support::run(vectors[1]);
  if (!contains(retained_max, "effect=00000020") ||
      count(retained_max, "effect:00:") != 1U) return 12;

  const auto candidates =
      opposing_action_candidate_values_test_support::run(vectors[2]);
  if (!contains(candidates, "slots=03,07,ff,") ||
      !contains(candidates, "scores=00000000,0000002a,") ||
      !contains(candidates, "classes=00,40,ee,") ||
      !contains(candidates, "priority:0e:03:") ||
      !contains(candidates, "priority:0e:07:") ||
      count(candidates, "effect:") != 4U ||
      count(candidates, "condition-weight:") != 4U ||
      !contains(candidates, "prepare-visual;prepare-choice;") ||
      contains(candidates, "attack-effect;")) return 13;

  const auto filtering =
      opposing_action_candidate_values_test_support::run(vectors[3]);
  if (!contains(filtering, "configs=115") ||
      !contains(filtering, "slots=05,ff,")) return 14;

  for (const auto& vector : vectors) {
    const auto output = opposing_action_candidate_values_test_support::run(vector);
    if (!contains(output, "name=" + vector.name + " events=") ||
        !contains(output, "completion=00000001")) return 15;
  }
  return 0;
}
