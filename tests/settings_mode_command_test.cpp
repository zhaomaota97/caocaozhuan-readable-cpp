#include <settings_mode_command_fixture.hpp>

#include <string>

int main() {
  using namespace settings_mode_command_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/settings_mode_command.tsv");
  if (vectors.size() != 8U) return 1;
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    if (output.events.find("dispatch=00000000:" + hex32(vector.message) + ':' +
                           hex32(vector.wparam) + ':' + hex32(vector.lparam) +
                           ';') == std::string::npos) return 2;
    if (output.events.find("return=" + hex32(vector.dispatch_result) + ';') ==
        std::string::npos) return 3;
    if (vector.message == 0x111U) {
      std::uint32_t expected_mode = 0;
      switch (vector.wparam & 0xFFFFU) {
        case 0x507U: expected_mode = 1; break;
        case 0x508U: expected_mode = 2; break;
        case 0x509U: expected_mode = 3; break;
        case 0x50BU: expected_mode = 4; break;
        default: break;
      }
      const auto mode = expected_mode == 0U ? std::string{} :
          "mode=00000024:" + hex32(expected_mode) + ';';
      if (output.events.find(mode) == std::string::npos) return 4;
    } else if (output.events.find("mode=") != std::string::npos) {
      return 5;
    }
  }
  return 0;
}
