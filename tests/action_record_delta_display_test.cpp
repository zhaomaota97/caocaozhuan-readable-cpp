#include "support/action_record_delta_display_fixture.hpp"

#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

std::size_t occurrences(const std::string& text, const std::string& part) {
  std::size_t count = 0;
  std::size_t position = 0;
  while ((position = text.find(part, position)) != std::string::npos) {
    ++count;
    position += part.size();
  }
  return count;
}

}  // namespace

int main() {
  using namespace action_record_delta_display_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_record_delta_display.tsv");
  if (vectors.size() != 12U) return 10;

  const auto missing = run(vectors[0]);
  if (!contains(missing, "result=00000001") ||
      !contains(missing, "triple-first:33333333:00000000:00000012") ||
      occurrences(missing, "value:") != 16U) return 11;
  const auto absent = run(vectors[3]);
  if (contains(absent, "triple-first:") ||
      !contains(absent, "value:000000ff:00000000:00000005:")) return 12;
  const auto invalid = run(vectors[5]);
  if (!contains(invalid, "validate:33333333:00000005:00000000") ||
      contains(invalid, "band:")) return 13;
  const auto valid = run(vectors[6]);
  if (occurrences(valid, "band:00000006:00000003") != 2U ||
      !contains(valid, "triple-first:33333333:00000003:0000000b")) return 14;
  const auto positive = run(vectors[8]);
  if (!contains(positive, "value:00000007:00000005:00000005:80000000") ||
      !contains(positive, "value:00000006:00000003:00000005:00000001") ||
      !contains(positive, "format:7fffffff")) return 15;
  const auto controls = run(vectors[11]);
  for (const auto control : {
           0x471U, 0x495U, 0x496U, 0x49BU, 0x49DU, 0x49CU, 0x487U,
           0x49EU, 0x49FU}) {
    if (!contains(controls, "sync-int:11111111:" + hex32(control))) return 16;
  }
  for (const auto control : {
           0x3F8U, 0x3F9U, 0x49AU, 0x498U, 0x499U, 0x3FBU, 0x3F7U,
           0x3FAU}) {
    if (!contains(controls, "item:" + hex32(control))) return 17;
  }
  return 0;
}
