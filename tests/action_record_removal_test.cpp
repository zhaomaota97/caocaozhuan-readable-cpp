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
  if (vectors.size() != 20U) return 10;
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
  const auto submit_negative = run(vectors[12]);
  if (contains(submit_negative, "resolve:") ||
      contains(submit_negative, "validate:") ||
      contains(submit_negative, "commit:")) return 16;
  const auto submit_negative_min = run(vectors[13]);
  if (contains(submit_negative_min, "resolve:") ||
      contains(submit_negative_min, "commit:")) return 17;
  const auto submit_failed = run(vectors[14]);
  if (!contains(submit_failed,
                "resolve:receiver=1:index=00000005;"
                "validate:receiver=1:record=11111111;") ||
      contains(submit_failed, "commit:")) return 18;
  const auto submit_success = run(vectors[15]);
  if (!contains(submit_success,
                "commit:controller=55555555:record=22222222;")) return 19;
  const auto full_validator = run(vectors[16]);
  if (!contains(full_validator,
                "commit:controller=55555555:record=33333333;")) return 20;
  const auto index_zero = run(vectors[17]);
  if (!contains(index_zero, "resolve:receiver=1:index=00000000;") ||
      !contains(index_zero,
                "commit:controller=55555555:record=44444444;")) return 21;
  const auto high_positive = run(vectors[18]);
  if (!contains(high_positive,
                "resolve:receiver=1:index=7fffffff;") ||
      !contains(high_positive,
                "commit:controller=55555555:record=55555555;")) return 22;
  const auto null_record = run(vectors[19]);
  if (!contains(null_record,
                "validate:receiver=1:record=00000000;") ||
      !contains(null_record,
                "commit:controller=55555555:record=00000000;")) return 23;
  return 0;
}
