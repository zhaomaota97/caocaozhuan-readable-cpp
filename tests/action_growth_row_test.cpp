#include "support/action_growth_row_fixture.hpp"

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

std::string record_bytes(const std::string& row, std::size_t offset,
                         std::size_t count) {
  const auto start = row.find("object=");
  if (start == std::string::npos) return {};
  return row.substr(start + 7U + offset * 2U, count * 2U);
}

}  // namespace

int main() {
  using namespace action_growth_row_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_growth_row.tsv");
  check(vectors.size() == 20U, "expected twenty growth-row vectors");
  if (vectors.size() != 20U) return 1;

  const auto low = run(vectors[0]);
  check(low.find("row=00000005:00000000:00000001") != std::string::npos,
        "low selector scans the class row from index zero");
  check(record_bytes(low, 0x2EU, 3U) == "000100",
        "low selector writes the first table byte and passive tier");

  const auto scan = run(vectors[2]);
  check(scan.find("row=00000005:0000000d:00000001") != std::string::npos &&
        scan.find("...") == std::string::npos,
        "low selector preserves ascending row scan order");
  check(scan.find("object=") != std::string::npos,
        "scan produces a sampled record");

  const auto exhausted = run(vectors[3]);
  check(exhausted.find("0000000d:00000000") != std::string::npos &&
        exhausted.find("0000000e:") == std::string::npos,
        "low selector stops after index thirteen");

  const auto decremented_group = run(vectors[5]);
  check(decremented_group.find("subtract=00000001:00000001:00000000") !=
        std::string::npos &&
        decremented_group.find("subtract=00000001:00000001:00000000"
                               "subtract=") == std::string::npos,
        "a nonzero group uses the second subtract only after zero tier");

  const auto rollover = run(vectors[6]);
  check(rollover.find("subtract=00000001:00000001:00000000") !=
        std::string::npos &&
        rollover.find("subtract=00000002:00000001:00000001") !=
        std::string::npos,
        "nonzero group rolls tier three and decrements the group");

  const auto middle = run(vectors[8]);
  check(middle.find("row=00000005:0000000e:00000001") != std::string::npos,
        "middle selector scans from index fourteen");

  const auto middle_end = run(vectors[9]);
  check(middle_end.find("row=00000005:00000011:00000001") != std::string::npos,
        "middle selector includes index seventeen");

  const auto unsupported = run(vectors[12]);
  check(unsupported.find("events= object=") != std::string::npos,
        "unsupported selectors perform no scan or write");

  const auto decrement_only = run(vectors[14]);
  check(decrement_only.find("subtract=") != std::string::npos &&
        decrement_only.find("row=") == std::string::npos,
        "unsupported selectors still preserve decrement side effects");

  const auto wide_class = run(vectors[17]);
  check(wide_class.find("row=00000005:") != std::string::npos,
        "class-row index is truncated to one byte");

  if (failures != 0) return 1;
  std::cout << "action growth row tests passed\n";
  return 0;
}
