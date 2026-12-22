#include "support/action_delta_format_fixture.hpp"

#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

}  // namespace

int main() {
  using namespace action_delta_format_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_delta_format.tsv");
  if (vectors.size() != 11U) return 10;
  const auto zero = run(vectors[0]);
  if (!contains(zero, "text=<empty>") || !contains(zero, "returned=1") ||
      !contains(zero, "events=copy:;")) return 11;
  const auto positive = run(vectors[1]);
  if (!contains(positive, "text=+1") ||
      !contains(positive, "events=format:+%d;")) return 12;
  const auto negative = run(vectors[2]);
  if (!contains(negative, "text=-1") ||
      !contains(negative, "events=format:%d;")) return 13;
  const auto minimum = run(vectors[3]);
  if (!contains(minimum, "text=-2147483648")) return 14;
  return 0;
}
