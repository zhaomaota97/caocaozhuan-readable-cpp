#include "support/startup_runtime_helpers_fixture.hpp"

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
  using namespace startup_runtime_helpers_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/startup_runtime_helpers.tsv");
  expect(vectors.size() == 13U, __LINE__);
  for (const auto& vector : vectors) {
    std::string event;
    std::uint32_t result = 0;
    switch (vector.function) {
      case 0x004805A0U: {
        const auto first = (vector.arg0 & 0xFFU) | 0x20U;
        result = first - 0x60U;
        event = "entry:cwd;cwd:00000100:" + hex32(vector.arg0 & 0xFFU) + ';';
        break;
      }
      case 0x004806BDU:
        event = "entry:draw:" + hex32(vector.flag) + ';';
        if (vector.flag != 0U) {
          event += "draw:" + hex32(vector.arg0) + ':' + hex32(vector.arg1) +
                   ':' + hex32(vector.arg2) + ':' + hex32(vector.arg3) + ':' +
                   hex32(vector.arg4) + ';';
        }
        break;
      case 0x00482230U:
        event = "entry:dispatch:" + hex32(vector.code) + ';';
        if (vector.code == 0xE06D7363U) {
          event += "abort:00482770:" + hex32(vector.target_result) + ';';
        }
        break;
      case 0x004827DEU:
        result = vector.target_result;
        event = "entry:abort-wrapper;terminate:00483e80:" +
                hex32(vector.target_result) + ';';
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
