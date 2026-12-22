#include "support/action_record_removal_fixture.hpp"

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
  using namespace action_record_removal_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_record_removal.tsv");
  if (vectors.size() != 12U) return 10;
  const auto missing = run(vectors[0]);
  if (!contains(missing, "result=00000001") ||
      count(missing, "first:") != 1U || contains(missing, "scan:") ||
      contains(missing, "store:")) return 11;
  const auto available = run(vectors[1]);
  if (!contains(available, "result=00000001") ||
      count(available, "first:") != 2U ||
      !contains(available, "store:33333333:05:ff:00:00")) return 12;
  const auto boundary = run(vectors[4]);
  if (!contains(boundary, "result=00000001") ||
      !contains(boundary, "scan:44444444:07:08:09:c7")) return 13;
  const auto rejected = run(vectors[5]);
  if (!contains(rejected, "result=00000000") ||
      contains(rejected, "store:")) return 14;
  const auto changed_second = run(vectors[8]);
  if (!contains(changed_second, "scan:44444444:0a:fe:11:01")) return 15;
  return 0;
}
