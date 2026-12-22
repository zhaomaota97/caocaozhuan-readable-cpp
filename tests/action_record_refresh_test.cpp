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
       offset += part.size()) ++result;
  return result;
}

}  // namespace

int main() {
  using namespace action_record_refresh_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_record_refresh.tsv");
  if (vectors.size() != 15U) return 10;
  const auto selection_vectors = load_selection_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_record_selection.tsv");
  if (selection_vectors.size() != 8U) return 20;
  const auto empty = run(vectors[0]);
  if (contains(empty, "evaluate:") || !contains(empty, "notify:1")) return 11;
  const auto mixed = run(vectors[1]);
  if (count(mixed, "evaluate:") != 8U ||
      !contains(mixed, "evaluate:33333333:00000000:00000400")) return 12;
  const auto all = run(vectors[2]);
  if (count(all, "evaluate:") != 16U ||
      !contains(all, "cache=00000400,00000401")) return 13;
  const auto negative = run(vectors[7]);
  if (!contains(negative, "result=00000000") ||
      contains(negative, "select:")) return 14;
  const auto rejected = run(vectors[8]);
  if (!contains(rejected, "predicate:1:00000003:00000000") ||
      contains(rejected, "measure:")) return 15;
  const auto affordable = run(vectors[9]);
  if (!contains(affordable, "result=00000001") ||
      !contains(affordable, "measure:1:000000c8") ||
      !contains(affordable, "current:1:0000012c")) return 16;
  const auto equal = run(vectors[10]);
  if (!contains(equal, "result=00000001")) return 17;
  const auto expensive = run(vectors[11]);
  if (!contains(expensive, "result=00000000")) return 18;
  const auto nonzero_predicate = run(vectors[12]);
  if (!contains(nonzero_predicate, "result=00000001")) return 19;
  if (!run(selection_vectors[0]).empty() ||
      !run(selection_vectors[1]).empty()) return 21;
  const auto zero = run(selection_vectors[2]);
  if (count(zero, "reset:") != 1U || count(zero, "select:") != 1U ||
      count(zero, "apply:") != 1U ||
      !contains(zero, "select:12340000:00000000;") ||
      !contains(zero, "apply:12340000:00000000;")) return 22;
  const auto one = run(selection_vectors[3]);
  if (!contains(one, "select:12340000:00000001;") ||
      !contains(one, "apply:12340000:12345678;")) return 23;
  const auto maximum = run(selection_vectors[6]);
  if (!contains(maximum, "select:12340000:7fffffff;") ||
      !contains(maximum, "apply:12340000:ffffffff;")) return 24;
  return 0;
}
