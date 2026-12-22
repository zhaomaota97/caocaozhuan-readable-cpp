#include <action_record_average_level_fixture.hpp>

#include <string>

namespace {

std::size_t count(const std::string& text, const std::string& part) {
  std::size_t total = 0;
  std::size_t offset = 0;
  while ((offset = text.find(part, offset)) != std::string::npos) {
    ++total;
    offset += part.size();
  }
  return total;
}

}  // namespace

int main() {
  using namespace action_record_average_level_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_record_average_level.tsv");
  if (vectors.size() != 10U) return 1;

  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto output = run(vectors[index]);
    if (output.result != vectors[index].expected)
      return 10 + static_cast<int>(index);
    if (count(output.events, "eligible:") != 26U)
      return 30 + static_cast<int>(index);
  }

  const auto none = run(vectors[0]);
  if (count(none.events, "level:") != 0U) return 50;
  const auto ascending = run(vectors[4]);
  if (count(ascending.events, "level:") != 3U ||
      ascending.result != 2U) return 51;
  const auto bounded = run(vectors[6]);
  if (count(bounded.events, "level:") != 16U ||
      bounded.result != 0xFFU) return 52;
  return 0;
}
