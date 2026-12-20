#include "support/startup_lifecycle_wrappers_fixture.hpp"

#include <string>

namespace {

bool has(const std::string& row, const std::string& fragment) {
  return row.find(fragment) != std::string::npos;
}

}  // namespace

int main() {
  using namespace startup_lifecycle_wrappers_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/startup_lifecycle_wrappers.tsv");
  if (vectors.size() != 18U) return 10;
  for (const auto& vector : vectors) {
    const auto row = run(vector);
    const auto result = "result=" + hex32(vector.operation == 0x0040316AU ||
                                           vector.operation == 0x004031A9U
                                               ? vector.exit_result
                                               : vector.method_result);
    if (!has(row, result)) return 11;
    switch (vector.operation) {
      case 0x0040316AU:
        if (!has(row, "events=method=00401265:object=004917b0;"
                       "register=0040319a;")) return 12;
        break;
      case 0x00403179U:
        if (!has(row, "events=method=00401265:object=004917b0;")) return 13;
        break;
      case 0x0040319AU:
        if (!has(row, "events=method=0040133e:object=004917b0;")) return 14;
        break;
      case 0x004031A9U:
        if (!has(row, "events=method=00403510:object=00492788;"
                       "register=004031d9;")) return 15;
        break;
      case 0x004031B8U:
        if (!has(row, "events=method=00403510:object=00492788;")) return 16;
        break;
      case 0x004031D9U:
        if (!has(row, "events=method=00403650:object=00492788;")) return 17;
        break;
      default:
        return 18;
    }
  }
  return 0;
}
