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
  check(vectors.size() == 19U, "expected nineteen data-loading vectors");
  if (vectors.size() != 19U) return 1;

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

  const auto unit_failure = run(vectors[8]);
  check(unit_failure.find("load=00000000:0048bb60") != std::string::npos &&
        unit_failure.find("decode=") == std::string::npos,
        "unit table load failure performs exactly one resource request");

  const auto unit_success = run(vectors[9]);
  check(occurrences(unit_success, "decode=") == 0x200U,
        "unit table loader decodes exactly 0x200 records");
  check(unit_success.find(
      "decode=004a1b68:00000000:00000000:00000000") != std::string::npos &&
        unit_success.find(
            "decode=004aab20:000001ff:00003fe0:00000000") !=
            std::string::npos,
        "unit table decode uses the exact first/final addresses and 0x20 stride");

  const auto block_success = run(vectors[11]);
  check(occurrences(block_success, "blocks=") == 0x1BU &&
        block_success.find("blocks=004ae4e0:00000000") != std::string::npos &&
        block_success.find("blocks=004aeaf8:00000618") != std::string::npos,
        "block table copy uses 0x1B records and the exact 0x3C stride");

  const auto header_success = run(vectors[13]);
  check(occurrences(header_success, "header=") == 0x3AU &&
        header_success.find("header=004aeb68:00000000") !=
            std::string::npos &&
        header_success.find("header=004af450:00000804") !=
            std::string::npos,
        "header table decode uses 0x3A records and the exact 0x24 stride");

  const auto body_success = run(vectors[15]);
  check(occurrences(body_success, "body=") == 0x44U &&
        body_success.find("body=004af4c0:00000000") != std::string::npos &&
        body_success.find("body=004b0712:00001252") != std::string::npos,
        "body table decode uses 0x44 records and the exact 0x46 stride");

  const auto orchestration_failure = run(vectors[16]);
  const std::string fixed_step_order =
      "load=00000000:0048bb60;load=00000001:0048bb60;"
      "load=00000003:0048bb60;load=00000004:0048bb60;"
      "load=00000002:0048bb60;init=00492e20;"
      "load=00000005:0048bb60;";
  check(orchestration_failure.find(fixed_step_order) != std::string::npos,
        "action-table orchestration preserves all seven native steps");

  const auto orchestration_success = run(vectors[17]);
  check(occurrences(orchestration_success, "decode=") == 0x200U &&
        occurrences(orchestration_success, "parse=") == 0x68U &&
        occurrences(orchestration_success, "copy=") == 0x35U &&
        occurrences(orchestration_success, "blocks=") == 0x1BU &&
        occurrences(orchestration_success, "header=") == 0x3AU &&
        occurrences(orchestration_success, "init=") == 1U &&
        occurrences(orchestration_success, "body=") == 0x44U,
        "action-table orchestration executes every successful table loader");

  const auto unknown = run(vectors[18]);
  check(unknown.find("result=void events=") != std::string::npos,
        "unknown operations produce no boundary calls");

  if (failures != 0) return 1;
  std::cout << "action data loading tests passed\n";
  return 0;
}
