#include "support/action_record_apply_fixture.hpp"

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
  using namespace action_record_apply_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_record_apply.tsv");
  if (vectors.size() != 20U) return 10;

  const auto baseline = run(vectors[0]);
  if (!contains(baseline, "result=00000001") ||
      !contains(baseline, "calculate:11111111:05:32:00000001:0000001e") ||
      !contains(baseline, "binding-write:05:00000025") ||
      !contains(baseline, "subtract:00000bb8") ||
      !contains(baseline, "dialog:11111111:000007d0") ||
      count(baseline, "object-destroy") != 1U) {
    return 11;
  }

  const auto zero_factor = run(vectors[1]);
  if (!contains(zero_factor, "calculate:11111111:06:00:00000001:00000001")) {
    return 12;
  }

  const auto equal = run(vectors[2]);
  if (!contains(equal, "calculate:11111111:07:63:00000001:00000001")) {
    return 13;
  }

  const auto failure = run(vectors[7]);
  if (!contains(failure, "result=00000000") ||
      contains(failure, "binding-write") || contains(failure, "redraw")) {
    return 14;
  }

  const auto selection = run(vectors[11]);
  if (!contains(selection, "send:22222222:00000000:00000000") ||
      !contains(selection, "send:22222222:00000002:00000002") ||
      count(selection, "select:") != 4U) {
    return 15;
  }

  const auto wrapped = run(vectors[15]);
  if (!contains(wrapped, "binding-write:09:00000101") ||
      !contains(wrapped, "subtract:00000002")) {
    return 16;
  }

  return 0;
}
