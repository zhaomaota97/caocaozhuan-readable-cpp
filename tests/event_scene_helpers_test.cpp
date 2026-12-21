#include "support/event_scene_helpers_fixture.hpp"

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
  using namespace event_scene_helpers_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/event_scene_helpers.tsv");
  expect(vectors.size() == 12U, __LINE__);
  for (const auto& vector : vectors) {
    const auto index = (vector.request & 0xFFU) % 100U;
    const auto name = "MCALL" + std::string(index < 10U ? "0" : "") +
                      std::to_string(index) + ".E5";
    std::string event;
    std::uint32_t result = 0;
    if (vector.function == 0x004217FFU) {
      event = "entry:load:" + hex32(vector.request) + ';';
      result = vector.load_result;
    } else {
      event = "entry:conditional:" + hex32(vector.request) + ':' +
              hex32(vector.center_x) + ':' + hex32(vector.center_y) + ';';
    }
    event += "format:4d43414c4c30302e453500:" + hex32(index) + ':' + name +
             ";palette:004ae4c8:00000000:00000000:00000004:" +
             hex32(vector.palette) + ";scene:00492788:" + name + ':' +
             hex32(vector.palette) + ":00044c00:" +
             hex32(vector.load_result) + ';';
    if (vector.function == 0x004218A9U && vector.load_result != 0U) {
      event += "render:00492788:" + hex32(vector.center_x) + ':' +
               hex32(vector.center_y) +
               ";deadline:004b1b18:00000004;pump;";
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
