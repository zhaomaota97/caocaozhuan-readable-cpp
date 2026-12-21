#include "support/action_condition_weight_fixture.hpp"

#include <array>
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

bool ordered(const std::string& text,
             const std::array<std::string, 7>& parts) {
  std::size_t offset = 0;
  for (const auto& part : parts) {
    offset = text.find(part, offset);
    if (offset == std::string::npos) return false;
    offset += part.size();
  }
  return true;
}

}  // namespace

int main() {
  using namespace action_condition_weight_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_condition_weight.tsv");
  if (vectors.size() != 26U) return 10;

  constexpr std::array<std::uint32_t, 26> expected = {
      0U, 0U, 0U, 30U, 0U, 30U, 30U, 20U, 0U, 0U, 2U, 2U, 3U,
      29U, 0U, 0U, 0U, 0U, 2U, 3U, 29U, 76U, 15U, 30U, 30U, 25U,
  };
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto output = run(vectors[index]);
    if (!contains(output, "name=" + vectors[index].name + " result=" +
                              hex32(expected[index]))) {
      return 11;
    }
  }

  const auto gate = run(vectors[0]);
  if (gate !=
      "name=gate-zero result=00000000 events=class:004af4c0:00000000;") {
    return 12;
  }

  const auto rejected = run(vectors[1]);
  if (count(rejected, "action:") != 1U ||
      count(rejected, "condition:") != 1U ||
      count(rejected, "record:") != 0U || count(rejected, "score:") != 0U) {
    return 13;
  }

  const auto high_condition = run(vectors[3]);
  if (count(high_condition, "identity:") != 1U ||
      count(high_condition, "record:") != 2U ||
      count(high_condition, "score:") != 1U ||
      !ordered(high_condition, {"class:", "action:", "condition:", "record:",
                                "identity:", "record:", "score:"})) {
    return 14;
  }

  for (std::size_t index : {11U, 12U, 13U}) {
    const auto direct_class = run(vectors[index]);
    if (count(direct_class, "identity:") != 0U ||
        count(direct_class, "record:") != 0U ||
        count(direct_class, "score:") != 1U) {
      return 15;
    }
  }

  const auto unsupported_class = run(vectors[14]);
  if (!contains(unsupported_class, "result=00000000") ||
      count(unsupported_class, "score:") != 1U) {
    return 16;
  }

  const auto selected_high = run(vectors[23]);
  if (!contains(selected_high, "record:004f3a08:00000020;") ||
      !contains(selected_high, "identity:004b2e90:00001234;")) {
    return 17;
  }

  const auto action_high = run(vectors[24]);
  if (!contains(action_high, "identity:004b502c:ffffffff;") ||
      !contains(action_high, "record:004a1b20:00000020;")) {
    return 18;
  }

  const auto score_high = run(vectors[22]);
  if (!contains(score_high, "score:00000001:00000001:") ||
      !contains(score_high, ":00000034;")) {
    return 19;
  }

  return 0;
}
