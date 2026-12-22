#include "support/action_record_availability_fixture.hpp"

#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

}  // namespace

int main() {
  using namespace action_record_availability_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_record_availability.tsv");
  if (vectors.size() != 14U) return 10;
  const auto negative = run(vectors[0]);
  if (!contains(negative, "result=00000000") ||
      negative.find("events=") + 7U != negative.size()) return 11;
  const auto rejected = run(vectors[2]);
  if (!contains(rejected, "result=00000000") ||
      contains(rejected, "measure:") || contains(rejected, "current:")) {
    return 12;
  }
  const auto affordable = run(vectors[4]);
  if (!contains(affordable, "result=00000001") ||
      !contains(affordable, "measure:2a:00000064") ||
      !contains(affordable, "current:00000064")) return 13;
  const auto unaffordable = run(vectors[5]);
  if (!contains(unaffordable, "result=00000000")) return 14;
  const auto high_predicate = run(vectors[3]);
  if (!contains(high_predicate, "result=00000001")) return 15;
  return 0;
}
