#include <action_resource_grid_fixture.hpp>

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

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

}  // namespace

int main() {
  using namespace action_resource_grid_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_resource_grid.tsv");
  if (vectors.size() != 7U) return 1;
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto events = run(vectors[index]);
    if (count(events, "prepare:") != 1U) return 10 + static_cast<int>(index);
    if (count(events, "draw:") != vectors[index].count)
      return 20 + static_cast<int>(index);
  }

  const auto mixed = run(vectors[1]);
  if (!contains(mixed, "text=4e6f2e2032:flags=00008024:") ||
      !contains(mixed, "text=4c762e2037:flags=00008026:") ||
      !contains(mixed, "text=49726f6e2053776f7264:flags=00008025:") ) return 30;
  const auto fallback = run(vectors[2]);
  if (count(fallback, "flags=00008024:") != 2U) return 31;
  const auto missing = run(vectors[3]);
  if (count(missing, "text=2d2d:") != 2U) return 32;
  const auto text_item = run(vectors[5]);
  if (!contains(text_item, "text=49726f6e2053776f7264:")) return 33;
  return 0;
}
