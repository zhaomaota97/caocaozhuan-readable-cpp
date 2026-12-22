#include "support/action_record_stat_value_fixture.hpp"

#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

}  // namespace

int main() {
  using namespace action_record_stat_value_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_record_stat_value.tsv");
  if (vectors.size() != 18U) return 10;

  const auto absent = run(vectors[0]);
  if (!contains(absent, "result=00000000") ||
      !contains(absent, "events=")) return 11;
  const auto mismatch = run(vectors[1]);
  if (contains(mismatch, "value15:") || contains(mismatch, "scaled:") ||
      contains(mismatch, "value16:")) return 12;
  const auto base = run(vectors[2]);
  if (!contains(base, "result=00000023") ||
      !contains(base, "value15:00000005:00000023")) return 13;
  const auto scaled = run(vectors[3]);
  if (!contains(scaled, "result=00000031") ||
      !contains(scaled, "scaled:00000005:000000fe:00000031")) return 14;
  const auto branch = run(vectors[15]);
  if (!contains(branch, "result=00000022") ||
      !contains(branch, "value16:0000001f:00000011")) return 15;
  return 0;
}
