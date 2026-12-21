#include "support/action_data_loading_fixture.hpp"

#include <algorithm>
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

std::size_t occurrences(const std::string& text, const std::string& needle) {
  std::size_t count = 0;
  std::size_t position = 0;
  while ((position = text.find(needle, position)) != std::string::npos) {
    ++count;
    position += needle.size();
  }
  return count;
}

}  // namespace

int main() {
  using namespace action_data_loading_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_data_loading.tsv");
  check(vectors.size() == 9U, "expected nine data-loading vectors");
  if (vectors.size() != 9U) return 1;

  const auto condition_failure = run(vectors[0]);
  check(condition_failure.find("load=00000001:0048bb60") != std::string::npos &&
        condition_failure.find("parse=") == std::string::npos,
        "condition load failure performs exactly one resource request");

  const auto condition_success = run(vectors[1]);
  check(occurrences(condition_success, "parse=") == 0x68U,
        "condition loader parses exactly 0x68 records");
  check(condition_success.find("parse=004a1140:00000000") !=
        std::string::npos,
        "condition parse starts at the fixed first record");
  check(condition_success.find("parse=004a1b4f:00000a0f") !=
        std::string::npos,
        "condition parse ends at record 0x67 and source offset 0xA0F");

  const auto class_success = run(vectors[3]);
  check(occurrences(class_success, "copy=") == 0x35U,
        "class loader copies exactly 0x35 prefixes");
  check(class_success.find("copy=004abfa0:00000000") != std::string::npos &&
        class_success.find("copy=004ac51c:0000057c") != std::string::npos,
        "class copy uses the exact first and final destination addresses");

  const auto action_zero = run(vectors[4]);
  check(action_zero.find(
      "decode=004a1b68:00000000:00000000:00000000") != std::string::npos,
        "action index zero uses the first source row and destination");

  const auto action_wide = run(vectors[7]);
  check(action_wide.find(
      "decode=004a1fe8:00000010:00000200:000000ff") != std::string::npos,
        "action source stride, selector and variant are preserved");

  const auto unknown = run(vectors[8]);
  check(unknown.find("result=void events=") != std::string::npos,
        "unknown operations produce no boundary calls");

  if (failures != 0) return 1;
  std::cout << "action data loading tests passed\n";
  return 0;
}
