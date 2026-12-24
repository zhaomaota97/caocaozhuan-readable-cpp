#include <random_action_candidate_previews_fixture.hpp>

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
      random_action_candidate_previews_test_support::load_vectors(
          CAOCAO_SOURCE_DIR "/tests/vectors/random_action_candidate_previews.tsv");
  if (vectors.size() != 8U) return 10;

  const auto cancelled =
      random_action_candidate_previews_test_support::run(vectors[0]);
  if (contains(cancelled, "filter:") || contains(cancelled, "attack-effect") ||
      !contains(cancelled, "completion=88888888")) return 11;

  const auto empty =
      random_action_candidate_previews_test_support::run(vectors[1]);
  if (!contains(empty, "filter:00;attack-effect;coordinates:03;tile-origin:") ||
      !contains(empty, "scene:00000038:00000028;") ||
      count(empty, "random:") != 5U || count(empty, "record:ff:") != 5U ||
      count(empty, "prepare-visual;") != 5U ||
      count(empty, "prepare-choice;") != 5U ||
      !contains(empty, "completion=00000001")) {
    return 12;
  }

  const auto valid =
      random_action_candidate_previews_test_support::run(vectors[2]);
  if (!contains(valid, "slots=07,ff,ff,ff,ff") ||
      !contains(valid, "score=0000002a") ||
      !contains(valid, "class=40") || !contains(valid, "effect=00000005") ||
      !contains(valid, "condition=00000007") ||
      !contains(valid, "weight=00000008") ||
      !contains(valid, "prepare-visual;prepare-choice;")) return 13;

  const auto removed =
      random_action_candidate_previews_test_support::run(vectors[3]);
  if (!contains(removed, "record:07:00000000;") ||
      contains(removed, "priority:") || !contains(removed, "score=cccccccc") ||
      !contains(removed, "completion=00000001")) return 14;

  const auto replacement =
      random_action_candidate_previews_test_support::run(vectors[4]);
  if (!contains(replacement, "record:07:00000000;") ||
      !contains(replacement, "record:08:00000001;") ||
      contains(replacement, "record:07:00000000;record:08:00000001;record:") ||
      !contains(replacement, "priority:03:08:")) return 15;

  const auto capped =
      random_action_candidate_previews_test_support::run(vectors[5]);
  if (count(capped, "prepare-visual;") != 5U ||
      count(capped, "prepare-choice;") != 5U) return 16;

  for (const auto& vector : vectors) {
    const auto output = random_action_candidate_previews_test_support::run(vector);
    if (!contains(output, "name=" + vector.name + " events=")) return 17;
  }
  return 0;
}
