#include "support/action_score_bars_fixture.hpp"

#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

std::size_t count(const std::string& text, const std::string& part) {
  std::size_t result = 0;
  for (std::size_t offset = 0;
       (offset = text.find(part, offset)) != std::string::npos;
       offset += part.size()) {
    ++result;
  }
  return result;
}

}  // namespace

int main() {
  const auto vectors = action_score_bars_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_score_bars.tsv");
  if (vectors.size() != 28U) return 10;

  for (const auto& vector : vectors) {
    const auto output = action_score_bars_test_support::run(vector);
    if (!contains(output, "name=" + vector.name + " result=") ||
        !contains(output, action_score_bars_test_support::detail::hex8(
            vector.expected))) return 11;
  }

  const auto outer_cap = action_score_bars_test_support::run(vectors[6]);
  if (!contains(outer_cap, "result=000000fa") ||
      count(outer_cap, "saturating:") != 0U) return 12;

  const auto inner_high = action_score_bars_test_support::run(vectors[7]);
  if (!contains(inner_high, "saturating:00000020:00000028:00000000") ||
      count(inner_high, "saturating:") != 1U) return 13;

  const auto special = action_score_bars_test_support::run(vectors[10]);
  if (!contains(special, "result=00000460") ||
      count(special, "unit-entry:") != 2U ||
      count(special, "special-word:0011") != 1U ||
      count(special, ";entry:") != 1U) return 14;

  const auto no_special = action_score_bars_test_support::run(vectors[11]);
  if (count(no_special, "special-word:") != 0U ||
      count(no_special, "unit-entry:") != 1U) return 15;

  const auto condition = action_score_bars_test_support::run(vectors[15]);
  if (count(condition, "condition:") != 1U ||
      count(condition, "score:") != 0U) return 16;

  const auto receiver = action_score_bars_test_support::run(vectors[24]);
  if (!contains(receiver, "receiver-gate:00000001:record=00000001") ||
      count(receiver, "score:record=00000000:00000032") != 1U) {
    return 17;
  }
  return 0;
}
