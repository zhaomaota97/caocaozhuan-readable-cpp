#include "support/runtime_bridge_helpers_fixture.hpp"

#include <cstdlib>
#include <iostream>

namespace {
void expect(bool condition, int line) {
  if (condition) return;
  std::cerr << line << '\n';
  std::exit(1);
}
}  // namespace

int main() {
  using namespace runtime_bridge_helpers_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/runtime_bridge_helpers.tsv");
  expect(vectors.size() == 7U, __LINE__);
  for (const auto& vector : vectors) {
    std::string event;
    std::uint32_t result = 0;
    switch (vector.function) {
      case 0x00421879U:
        event = "render:00492788:" + hex32(vector.arg0) + ':' +
                hex32(vector.arg1) +
                ";deadline:004b1b18:00000004;pump;";
        break;
      case 0x004698AFU:
        result = vector.target_result;
        event = "overview:" + hex32(vector.arg0) +
                ":ff00000100000000;";
        break;
      default:
        expect(false, __LINE__);
    }
    const auto expected = "name=" + vector.name + " result=" +
                          hex32(result) + " events=" + event;
    const auto actual = run(vector);
    if (actual != expected) {
      std::cerr << "expected=" << expected << "\nactual=" << actual << '\n';
      expect(false, __LINE__);
    }
  }
  return 0;
}
