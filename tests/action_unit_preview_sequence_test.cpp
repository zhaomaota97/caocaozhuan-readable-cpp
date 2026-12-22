#include "support/action_unit_preview_sequence_fixture.hpp"

#include <iostream>
#include <string>

namespace {

const std::string& row(
    const std::vector<action_unit_preview_sequence_test_support::Vector>&
        vectors,
    const std::string& name) {
  static const std::string empty;
  for (const auto& vector : vectors) {
    if (vector.name == name) {
      static std::string value;
      value = action_unit_preview_sequence_test_support::run(vector);
      return value;
    }
  }
  return empty;
}

bool has(const std::string& value, const std::string& text) {
  return value.find(text) != std::string::npos;
}

}  // namespace

int main() {
  using namespace action_unit_preview_sequence_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_unit_preview_sequence.tsv");
  if (vectors.size() != 8U) {
    std::cerr << "unexpected vector count\n";
    return 1;
  }

  const auto& invalid = row(vectors, "invalid-multi");
  if (!has(invalid, "preview:00000001:00000001;") ||
      !has(invalid, "preview:00000002:00000002;") ||
      !has(invalid, "copy:00000004:00000003;") ||
      !has(invalid, "copy:00000080:0000007f;") ||
      has(invalid, "tile:") || !has(invalid, "first=00000000")) {
    std::cerr << invalid << '\n';
    return 1;
  }

  const auto& zero = row(vectors, "preview-zero");
  if (!has(zero, "unit:000000f0:000000c8:00000001;") ||
      has(zero, "sound:") || has(zero, "lookup:00004000")) {
    std::cerr << zero << '\n';
    return 1;
  }

  const auto& local = row(vectors, "preview-local-label");
  if (!has(local, "lookup:00004000:00000000:00000004;") ||
      !has(local, "label:00000001:00000123:00000012:00000018;") ||
      !has(local, "sound:00000024:00000001;")) {
    std::cerr << local << '\n';
    return 1;
  }

  const auto& item = row(vectors, "preview-item-label");
  if (!has(item, "label:00000001:00000456:00000045:00000018;") ||
      !has(item, "sound:00000023:00000001;")) {
    std::cerr << item << '\n';
    return 1;
  }

  const auto& flagged = row(vectors, "preview-default-sound-flag");
  if (!has(flagged, "sound:0000001f:00000001;")) {
    std::cerr << flagged << '\n';
    return 1;
  }

  const auto& below = row(vectors, "availability-below");
  if (!has(below, "bits:00000001:00000020;") ||
      !has(below, "flags=00000020:00000000")) {
    std::cerr << below << '\n';
    return 1;
  }

  const auto& equal = row(vectors, "availability-equal");
  if (has(equal, "bits:") || !has(equal, "flags=00000000:00000000")) {
    std::cerr << equal << '\n';
    return 1;
  }

  const auto& saturated = row(vectors, "availability-saturates");
  if (!has(saturated, "subtract:00000014:00000064:00000000;") ||
      !has(saturated, "bits:00000001:00000020;")) {
    std::cerr << saturated << '\n';
    return 1;
  }

  return 0;
}
