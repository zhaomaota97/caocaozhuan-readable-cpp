#include "support/action_record_validation_fixture.hpp"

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
  using namespace action_record_validation_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_record_validation.tsv");
  if (vectors.size() != 16U) return 10;
  const auto gate_zero = run(vectors[0]);
  if (!contains(gate_zero, "result=00000000") ||
      contains(gate_zero, "events=sound")) return 11;
  const auto missing = run(vectors[1]);
  if (!contains(missing, "result=00000000") ||
      !contains(missing, "display:70707070:00002222:00000001:") ||
      contains(missing, "allocation:")) return 12;
  const auto full = run(vectors[2]);
  if (!contains(full, "events=sound;") ||
      !contains(full, "identity45f670:44444444") ||
      !contains(full, "display:70707070:44444444:00000000:") ||
      contains(full, "format:")) return 13;
  const auto below_limit = run(vectors[3]);
  if (!contains(below_limit, "allocation:1:c7") ||
      !contains(below_limit, "format:")) return 14;
  const auto success = run(vectors[4]);
  if (!contains(success, "result=00000001") ||
      !contains(success, "subtract:000000c8") ||
      !contains(success, "setint:70707070:00000475:0000012c:00000000") ||
      !contains(success, "send:70707070:00001015:00000001:00000001") ||
      !contains(success, "redraw:1:1") ||
      !contains(success, "release:1")) return 15;
  const auto boundaries = run(vectors[5]);
  if (count(boundaries, "send:") != 1U ||
      !contains(boundaries, "send:70707070:00001015:00000002:00000002")) {
    return 16;
  }
  const auto no_items = run(vectors[6]);
  if (!contains(no_items, "items:00000000") ||
      contains(no_items, "select:")) return 17;
  const auto negative_items = run(vectors[7]);
  if (!contains(negative_items, "result=00000001") ||
      contains(negative_items, "select:")) return 18;
  const auto nonzero_display = run(vectors[8]);
  if (!contains(nonzero_display, "result=00000001")) return 19;
  const auto missing_high = run(vectors[9]);
  if (!contains(missing_high, "lookup:") ||
      !contains(missing_high, "measure:primary:ff:00000000")) return 20;
  const auto exact_limit = run(vectors[10]);
  if (!contains(exact_limit, "allocation:1:c8") ||
      !contains(exact_limit, "display:70707070:55555555:00000000:")) {
    return 21;
  }
  const auto limit_199 = run(vectors[11]);
  if (!contains(limit_199, "allocation:1:c7") ||
      !contains(limit_199, "display:70707070:00002222:00000001:")) {
    return 22;
  }
  return 0;
}
