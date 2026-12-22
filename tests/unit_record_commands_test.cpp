#include "support/unit_record_commands_fixture.hpp"

#include <iostream>
#include <string>

namespace {

bool expect(bool condition, const char* message) {
  if (condition) return true;
  std::cerr << message << '\n';
  return false;
}

bool contains(const std::string& text, const char* fragment) {
  return text.find(fragment) != std::string::npos;
}

}  // namespace

int main() {
  const auto vectors = unit_record_commands_test_support::load_vectors(
      std::string(CAOCAO_SOURCE_DIR) + "/tests/vectors/unit_record_commands.tsv");
  if (!expect(vectors.size() == 25U, "vector count")) return 1;

  for (const auto& vector : vectors) {
    const auto row = unit_record_commands_test_support::run(vector);
    std::cout << row << '\n';
    if (!expect(!contains(row.c_str(), "stream-error"), "selector stream")) {
      return 1;
    }
    if (vector.name == "effect-apply") {
      if (!expect(contains(row, "result:00000001"), "effect result")) return 1;
      if (!expect(contains(row, "select-00000002=00000012;"), "effect first")) return 1;
      if (!expect(contains(row, "select-0000000e=00000034;"), "effect second")) return 1;
      if (!expect(contains(row, "select-0000003e=00005678;"), "effect third")) return 1;
      if (!expect(contains(row, "mode=0;effect:00000012:00000034:00005678;"),
                  "effect dispatch")) return 1;
    }
    if (vector.name == "effect-mode-suppressed") {
      if (!expect(contains(row, "mode=1;") && !contains(row, "effect:"),
                  "effect mode gate")) return 1;
    }
    if (vector.name == "effect-first-sentinel") {
      if (!expect(contains(row, "result:00000005"), "first sentinel result")) return 1;
      if (!expect(!contains(row, "select-0000000e="), "first sentinel short circuit")) return 1;
    }
    if (vector.name == "effect-first-ffff") {
      if (!expect(!contains(row, "mode=") && !contains(row, "effect:"),
                  "first ffff short circuit")) return 1;
    }
    if (vector.name == "effect-second-ffff") {
      if (!expect(contains(row, "effect:00000012:000000ff:00005678;"),
                  "second word normalization")) return 1;
    }
    if (vector.name == "effect-third-ffff") {
      if (!expect(contains(row, "effect:00000012:00000034:00000000;"),
                  "third word normalization")) return 1;
    }
    if (vector.name == "value-store") {
      if (!expect(contains(row, "store=004b0770:12345678;"), "value store")) return 1;
    }
    if (vector.name == "value-byte06") {
      if (!expect(contains(row, "byte06=004b0770:000000cd;"),
                  "configuration byte truncation")) return 1;
    }
    if (vector.name == "value-invalid-subtype") {
      if (!expect(contains(row, "result:00000005") && !contains(row, "=004b0770:"),
                  "invalid value subtype")) return 1;
    }
    if (vector.name == "value-byte12-limit") {
      if (!expect(!contains(row, "byte12="), "configuration byte limit")) return 1;
    }
    if (vector.name == "value-dword-sentinel") {
      if (!expect(contains(row, "result:00000005"), "value sentinel")) return 1;
    }
  }
  return 0;
}
