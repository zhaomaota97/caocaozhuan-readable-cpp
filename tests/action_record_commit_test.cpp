#include "support/action_record_commit_fixture.hpp"

#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

}  // namespace

int main() {
  using namespace action_record_commit_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_record_commit.tsv");
  if (vectors.size() != 16U) return 10;
  const auto validation_failure = run(vectors[0]);
  if (!contains(validation_failure, "result=00000000") ||
      contains(validation_failure, "band:")) return 11;
  const auto removal_failure = run(vectors[1]);
  if (!contains(removal_failure, "result=00000000") ||
      contains(removal_failure, "store:")) return 12;
  const auto committed = run(vectors[2]);
  if (!contains(committed, "result=00000001") ||
      !contains(committed, "store:33333333:03:05:aa:bb") ||
      !contains(committed, "toggle:00000abc")) return 13;
  const auto wrapped = run(vectors[12]);
  if (!contains(wrapped, "toggle:ffffffff") ||
      !contains(wrapped, "store:33333333:ff:ff:00:ff")) return 14;
  return 0;
}
