#include <action_dialog_affordability_fixture.hpp>

#include <string>

int main() {
  using namespace action_dialog_affordability_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_dialog_affordability.tsv");
  if (vectors.size() != 8U) return 1;
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    if (output.find("condition=") == std::string::npos) return 2;
    if (output.find("capture;") == std::string::npos) return 3;
    if (output.find("display=primary:") == std::string::npos) return 4;
    if (output.find("release;") == std::string::npos) return 5;
    if (vector.name == "primary-fail" &&
        output.find("begin-update") != std::string::npos) return 6;
    if (vector.name == "primary-band-two" &&
        output.find("format=primary:") == std::string::npos) return 7;
    if (vector.name == "primary-band-other" &&
        output.find("format=secondary:") == std::string::npos) return 8;
    if (vector.name == "conversion-register" &&
        output.find("register=command:") == std::string::npos) return 9;
    if (vector.name == "conversion-no-register" &&
        output.find("register=command:") != std::string::npos) return 10;
    if (vector.name == "slot-limit" &&
        output.find("icon=") != std::string::npos) return 11;
  }
  return 0;
}
