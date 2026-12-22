#include <action_dialog_unit_details_fixture.hpp>

#include <string>

int main() {
  using namespace action_dialog_unit_details_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_dialog_unit_details.tsv");
  if (vectors.size() != 6U) return 1;
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    if (output.state == 0U) return 2;
    if (vector.name == "screen0-known" &&
        output.events.find("progress=00000030:00000042:00000064:00000000;") ==
            std::string::npos) return 3;
    if (vector.name == "screen1-known" &&
        output.events.find("progress=00000050:00000000:00000064:00000000;") ==
            std::string::npos) return 4;
    if (vector.name == "screen0-missing" &&
        output.events.find("first=") != std::string::npos) return 5;
    if (vector.name == "screen1-missing" &&
        output.events.find("show=0000263c:00000000;") == std::string::npos) {
      return 6;
    }
    if (vector.name == "high-byte-masked" &&
        output.events.find("lookup=00000100:00000001;") == std::string::npos) {
      return 8;
    }
  }
  return 0;
}
