#include "support/action_record_refresh_fixture.hpp"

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
  using namespace action_record_refresh_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_record_refresh.tsv");
  if (vectors.size() != 8U) return 10;

  const auto negative_min = run(vectors[0]);
  const auto negative_one = run(vectors[1]);
  if (count(negative_min, ":") != 0U || count(negative_one, ":") != 0U) {
    return 11;
  }

  const auto zero = run(vectors[2]);
  if (count(zero, "reset:") != 1U || count(zero, "select:") != 1U ||
      count(zero, "apply:") != 1U ||
      !contains(zero, "select:12340000:00000000;") ||
      !contains(zero, "apply:12340000:00000000;")) {
    return 12;
  }

  const auto high_index = run(vectors[6]);
  if (!contains(high_index, "select:12340000:7fffffff;") ||
      !contains(high_index, "apply:12340000:ffffffff;")) {
    return 13;
  }

  const auto one = run(vectors[3]);
  if (!contains(one, "select:12340000:00000001;") ||
      !contains(one, "apply:12340000:12345678;")) {
    return 14;
  }

  return 0;
}
