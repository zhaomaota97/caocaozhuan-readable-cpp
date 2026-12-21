#include "support/action_growth_accumulator_fixture.hpp"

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
  using namespace action_growth_accumulator_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_growth_accumulator.tsv");
  check(vectors.size() == 12U, "expected twelve growth vectors");
  if (vectors.size() != 12U) return 1;

  const auto row0_zero = run(vectors[0]);
  check(row0_zero.find(" result=ffffffe7 ") != std::string::npos,
        "zero progress uses the wrapping remaining count");
  check(row0_zero.find("events=row:00000000:00000000:00000011;"
                       "tier:00000001:00000000:00000022;") !=
        std::string::npos,
        "row zero call order");

  const auto row0_one = run(vectors[1]);
  check(row0_one.find(" result=00000000 ") != std::string::npos,
        "one progress leaves zero remaining");
  check(row0_one.find("subtract:") == std::string::npos,
        "row zero never subtracts a segment");

  const auto one_segment = run(vectors[2]);
  check(one_segment.find(
      "row:00000000:00000000:00000011;tier:00000001:00000000:00000022;"
      "subtract:0000000e:0000000f:00000000;") != std::string::npos,
        "one previous segment order");

  const auto two_segments = run(vectors[5]);
  check(two_segments.find("subtract:0000001d:0000000f:0000000e;") !=
        std::string::npos &&
        two_segments.find("subtract:0000000e:0000000f:00000000;") !=
            std::string::npos,
        "two segment subtraction order");

  const auto duplicate = run(vectors[7]);
  check(duplicate.find("row:00000025:00000005:") != std::string::npos &&
        duplicate.rfind("row:00000025:00000005:") !=
            duplicate.find("row:00000025:00000005:"),
        "remainder two uses the previous row twice when enough progress remains");

  const auto above = run(vectors[8]);
  check(above.find("events=row:00000027:00000006:") != std::string::npos,
        "rows above 0x26 use only the final row");
  check(above.find("tier:") == std::string::npos,
        "indices above four do not read tiers");

  const auto wide = run(vectors[9]);
  check(wide.find("row:000000fd:000000ff:") != std::string::npos,
        "row arithmetic truncates the byte class index");

  if (failures != 0) return 1;
  std::cout << "action growth accumulator tests passed\n";
  return 0;
}
