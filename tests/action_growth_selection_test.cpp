#include "support/action_growth_selection_fixture.hpp"

#include <cstdlib>
#include <iostream>
#include <string>

namespace {

int failures = 0;

void check(bool condition, const std::string& message) {
  if (condition) return;
  std::cerr << "FAILED: " << message << '\n';
  failures += 1;
}

}  // namespace

int main() {
  using namespace action_growth_selection_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_growth_selection.tsv");
  check(vectors.size() == 32U, "expected thirty-two growth selection vectors");
  if (vectors.size() != 32U) return 1;

  const auto unsupported = run(vectors[0]);
  check(unsupported.find("events= object=") != std::string::npos,
        "unsupported selectors return without calls or writes");

  const auto band_mismatch = run(vectors[2]);
  check(band_mismatch.find("events=band=") != std::string::npos &&
        band_mismatch.find("predicate=") == std::string::npos,
        "band mismatch stops before the predicate");

  const auto predicate_fail = run(vectors[3]);
  check(predicate_fail.find("predicate=1:00000000") != std::string::npos &&
        predicate_fail.find("active=") == std::string::npos,
        "predicate failure stops before active-state lookup");

  const auto passive = run(vectors[4]);
  check(passive.find("store=00000000:00000000:00000001:00000000") !=
        std::string::npos,
        "passive zero request stores the first growth tier");
  check(passive.find("apply=00000003:00000001") != std::string::npos,
        "successful selection publishes the completed condition index");

  const auto second_segment = run(vectors[7]);
  check(second_segment.find("store=00000000:00000000:00000003:000000ff") !=
        std::string::npos,
        "progress in the final quarter completes a passive lane");

  const auto active = run(vectors[13]);
  check(active.find("active=") != active.rfind("active="),
        "zero requests read the active flag twice");
  check(active.find("store=00000001:00000026:00000001:00000000") !=
        std::string::npos,
        "selector one maps to condition index 0x26");

  const auto active_cap = run(vectors[20]);
  check(active_cap.find("store=00000001:00000026:00000009:000000ff") !=
        std::string::npos,
        "active growth values cap at nine");

  const auto third_lane = run(vectors[23]);
  check(third_lane.find("store=00000002:00000035:000000ff:00000000") !=
        std::string::npos,
        "selector two forces the stored value to FF while retaining flags");

  const auto explicit_ff = run(vectors[24]);
  check(explicit_ff.find("store=00000002:00000035:000000ff:000000ff") !=
        std::string::npos,
        "an explicit FF request is not clamped");

  const auto clamped = run(vectors[27]);
  check(clamped.find("store=00000000:00000000:00000003:000000ff") !=
        std::string::npos,
        "passive explicit requests clamp to three");

  const auto no_apply = run(vectors[31]);
  check(no_apply.find("store=") != std::string::npos &&
        no_apply.find("apply=") == std::string::npos,
        "configured-record rejection suppresses publication only");

  if (failures != 0) return 1;
  std::cout << "action growth selection tests passed\n";
  return 0;
}
