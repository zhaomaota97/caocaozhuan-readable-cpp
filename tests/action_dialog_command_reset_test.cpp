#include <action_dialog_setup_fixture.hpp>

#include <cstddef>
#include <string>

int main() {
  using namespace action_dialog_setup_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_dialog_command_reset.tsv");
  if (vectors.size() != 4U) return 1;
  for (const auto& vector : vectors) {
    const auto output = run_command_reset(vector);
    const bool mode_zero = (vector.mode & 0xffU) == 0U;
    if (output.events.find("commands=00000050;commands-receiver=00000000;") ==
        std::string::npos) return 2;
    if (output.events.find("layout=1;") == std::string::npos) return 3;
    if (mode_zero) {
      if (output.events.find(
              "init=00000005:0000000004000000050000000b00000009000000") ==
          std::string::npos) return 4;
      if (output.events.find("reset=1;") == std::string::npos) return 5;
      if (output.events.find("send=") != std::string::npos) return 6;
    } else {
      if (output.events.find("send=") == std::string::npos) return 7;
      if (output.events.find("init=") != std::string::npos) return 8;
      if (output.events.find("reset=1;") != std::string::npos) return 9;
    }
    if (output.events.find("commands=") > output.events.find("layout=1;")) {
      return 10;
    }
    if (output.state == 0U) return 11;
  }
  return 0;
}
