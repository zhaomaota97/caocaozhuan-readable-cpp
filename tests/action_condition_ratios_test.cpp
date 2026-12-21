#include "support/action_condition_ratios_fixture.hpp"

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
  const auto vectors = action_condition_ratios_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_condition_ratios.tsv");
  if (vectors.size() != 25U) return 10;
  for (const auto& vector : vectors) {
    const auto output = action_condition_ratios_test_support::run(vector);
    if (!contains(output, "name=" + vector.name + " result=" +
          action_condition_ratios_test_support::detail::hex8(
              vector.expected))) return 11;
  }

  const auto preserved = action_condition_ratios_test_support::run(vectors[2]);
  if (!contains(preserved, "result=12340001")) return 12;
  const auto high = action_condition_ratios_test_support::run(vectors[10]);
  if (!contains(high, "result=00000664")) return 13;
  const auto marker = action_condition_ratios_test_support::run(vectors[14]);
  if (!contains(marker, "result=12345664") ||
      count(marker, "marker:") != 1U ||
      count(marker, "value631:") != 0U ||
      count(marker, "value67f:") != 2U) return 14;
  return 0;
}
