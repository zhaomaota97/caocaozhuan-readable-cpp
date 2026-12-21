#include "support/weather_selection_update_fixture.hpp"

#include <cstdlib>
#include <iostream>
#include <string>

namespace {
std::uint32_t checks = 0;

void expect(bool condition) {
  ++checks;
  if (condition) return;
  std::cerr << checks << '\n';
  std::exit(1);
}
}  // namespace

int main() {
  using namespace weather_selection_update_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/weather_selection_update.tsv");
  expect(vectors.size() == 12U);
  const std::uint8_t expected[] = {
      0, 5, 5, 5, 0, 5, 2, 2, 2, 3, 0, 4,
  };
  const bool changes[] = {
      true, true, false, false, true, true, true, true, false, true, true, true,
  };
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto output = run(vectors[index]);
    expect(output.find("name=" + vectors[index].name) != std::string::npos);
    expect(output.find("random:00000008:" + hex32(vectors[index].random) + ';') !=
           std::string::npos);
    expect(output.find("selection=" + hex32(expected[index])) !=
           std::string::npos);
    expect(output.find("temp:init;") < output.find("temp:destroy;"));
    if (changes[index]) {
      expect(output.find("killtimer:00654321:000003e7;") != std::string::npos);
      expect(output.find("loadscene:004917b0:0048bbf8:") != std::string::npos);
      expect(output.find("add:004917b0:00000001:") != std::string::npos);
      expect(output.find("surface:00000004;present:004917b0:00000000:00000000;"
                         "surface:00000000;destroyscene:004917b0;"
                         "loadweather:00450000;"
                         "settimer:00654321:000003e7:000001f4;") !=
             std::string::npos);
    } else {
      expect(output.find("killtimer:") == std::string::npos);
      expect(output.find("loadscene:") == std::string::npos);
      expect(output.find("settimer:") == std::string::npos);
    }
  }
  std::cout << "O\n";
  return 0;
}
