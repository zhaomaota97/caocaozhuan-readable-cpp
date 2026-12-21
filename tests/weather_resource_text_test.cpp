#include "support/weather_resource_text_fixture.hpp"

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
  using namespace weather_resource_text_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/weather_resource_text.tsv");
  expect(vectors.size() == 8U);
  const std::string prefix = "init:object;open:object:0048bc00;"
      "lookup:004aeb50:0001c7e0:00000000:00000004;";
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    expect(output.find("name=" + vector.name + " events=" + prefix) !=
           std::string::npos);
    expect(output.find("weather:00450000:" + hex32(vector.weather) + ';') !=
           std::string::npos);
    expect(output.find("decode:object:" + hex32(vector.weather) + ':' +
                       hex32(0xCAFE1000U + vector.weather) + ';') !=
           std::string::npos);
    expect(output.find("close:object:" + hex32(vector.close_result) + ';') !=
           std::string::npos);
    expect(output.find("destroy:object:" +
                       hex32(vector.destroy_result) + ';') !=
           std::string::npos);
    expect(output.find("close:") < output.find("destroy:"));
  }
  std::cout << "O\n";
  return 0;
}
