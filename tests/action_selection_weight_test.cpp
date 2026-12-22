#include "support/action_selection_weight_fixture.hpp"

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

}  // namespace

int main() {
  using namespace action_selection_weight_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_selection_weight.tsv");
  if (vectors.size() != 22U) return 10;

  constexpr std::array<std::uint32_t, 22> expected = {
      0U, 0U, 0U, 30U, 40U, 40U, 0U, 0U, 3U, 4U, 39U,
      50U, 102U, 20U, 4U, 0U, 30U, 30U, 30U, 30U, 30U, 30U,
  };
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto output = run(vectors[index]);
    if (!contains(output, "name=" + vectors[index].name + " result=" +
                              hex32(expected[index]))) {
      return 11;
    }
  }

  const auto rejected = run(vectors[0]);
  if (count(rejected, "record:") != 2U ||
      count(rejected, "identity:") != 1U ||
      count(rejected, "class:") != 1U ||
      count(rejected, "predicate:") != 1U ||
      count(rejected, "score:") != 0U) {
    return 12;
  }

  const auto class_one = run(vectors[1]);
  if (count(class_one, "identity:") != 2U ||
      count(class_one, "score:") != 1U || !contains(class_one, "result=00000000")) {
    return 13;
  }

  const auto identity_high = run(vectors[17]);
  if (count(identity_high, "record:004a1b20:00000030;") != 1U ||
      count(identity_high, "score:004a1b20:00000064;") != 1U) {
    return 14;
  }

  const auto second_identity = run(vectors[19]);
  if (!contains(second_identity, "identity:004b2c50:00000001;") ||
      !contains(second_identity, "identity:004b2c50:ffffffff;") ||
      !contains(second_identity, "score:004a1b20:00000064;")) {
    return 15;
  }

  const auto action_high = run(vectors[18]);
  if (!contains(action_high, "class:004b3a7a:00000000;") ||
      !contains(action_high, "identity:004b502c:ffffffff;")) {
    return 16;
  }

  const auto class_high = run(vectors[15]);
  if (count(class_high, "score:") != 1U ||
      !contains(class_high, "result=00000000")) {
    return 17;
  }

  return 0;
}
