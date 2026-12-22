#include <action_record_delta_selection_fixture.hpp>

#include <string>

int main() {
  using namespace action_record_delta_selection_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_record_delta_selection.tsv");
  if (vectors.size() != 6U) return 1;
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    const auto select = output.events.find("select=");
    if (vector.index < 0) {
      if (select != std::string::npos) return 2;
      if (output.events.find(
              "display=synthetic:ff00000100000000:controller=51515151;") ==
          std::string::npos) return 3;
    } else {
      if (output.events.find(
              "select=00000000:" +
              hex32(static_cast<std::uint32_t>(vector.index)) + ';') ==
          std::string::npos) return 4;
      if (output.events.find(
              "display=selected:" + hex32(vector.selected_address) +
              ":controller=51515151;") == std::string::npos) return 5;
      if (select > output.events.find("display=")) return 6;
    }
    if (output.state == 0U) return 7;
  }
  return 0;
}
