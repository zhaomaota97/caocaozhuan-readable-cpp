#include "support/action_restore_sequence_fixture.hpp"

#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

bool ends_with(const std::string& text, const std::string& suffix) {
  return text.size() >= suffix.size() &&
      text.compare(text.size() - suffix.size(), suffix.size(), suffix) == 0;
}

}  // namespace

int main() {
  const auto vectors = action_restore_sequence_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_restore_sequence.tsv");
  if (vectors.size() != 5U) return 10;

  const auto first = action_restore_sequence_test_support::run(vectors[0]);
  if (!contains(first, "load:index=00000000:first=00:last=ff;") ||
      !contains(first, "restore:receiver=004b5df0:buffer=match:mode=00000000;")) {
    return 11;
  }

  const auto last = action_restore_sequence_test_support::run(vectors[2]);
  if (!contains(last, "load:index=00000019:") ||
      !contains(last, "restore:receiver=004b5df0:buffer=match:mode=00000019;")) {
    return 12;
  }

  const auto boundary = action_restore_sequence_test_support::run(vectors[3]);
  if (!ends_with(boundary, "events=")) return 13;

  const auto wrapped = action_restore_sequence_test_support::run(vectors[4]);
  if (!ends_with(wrapped, "events=")) return 14;
  return 0;
}
