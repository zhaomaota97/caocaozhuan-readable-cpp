#include <action_dialog_setup_fixture.hpp>

#include <cstddef>
#include <string>

int main() {
  using namespace action_dialog_setup_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_dialog_setup.tsv");
  if (vectors.size() != 4U) return 1;
  for (const auto& vector : vectors) {
    const auto output = run_record_order(vector);
    const bool mode_zero = (vector.mode & 0xffU) == 0U;
    const auto actions = output.events.find(
        "actions=00000054:000000ff:00000000:00000001;");
    if (actions == std::string::npos) return 2;
    if (output.events.find("actions-receiver=00000000;") ==
        std::string::npos) return 3;
    const auto current = output.events.find("current=00000000:00000000;");
    if (current == std::string::npos) return 4;
    const auto layout = output.events.find("layout=1;");
    if (layout == std::string::npos) return 5;
    if (current < actions || layout < current) return 6;
    if (output.events.find("records=") != std::string::npos) return 7;
    if (output.events.find("focus=") != std::string::npos) return 8;
    if (mode_zero) {
      const auto init = output.events.find(
          "init=00000007:000000000300000008000000050000000b00000007000000"
          "06000000receiver=00000000;");
      const auto reset = output.events.find("reset=1;");
      if (init == std::string::npos || reset == std::string::npos) return 9;
      if (init > reset || reset > actions) return 10;
      if (output.events.find("send=") != std::string::npos) return 11;
    } else {
      const auto send = output.events.find("send=");
      if (send == std::string::npos || send > actions) return 12;
      if (output.events.find("init=") != std::string::npos) return 13;
      if (output.events.find("reset=1;") != std::string::npos) return 14;
    }
    if (output.state == 0U) return 15;
  }
  return 0;
}
