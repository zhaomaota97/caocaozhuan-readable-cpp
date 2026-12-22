#include <action_dialog_window_procedure_fixture.hpp>

#include <string>

int main() {
  using namespace action_dialog_window_procedure_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_dialog_window_procedure.tsv");
  if (vectors.size() != 25U) return 1;
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    if (vector.name == "init" &&
        (output.events.find("initialize=00000000;") == std::string::npos ||
         output.events.find("window=000000e0:00000300:00000110:11223344:000003eb") ==
             std::string::npos ||
         output.events.find("window=0000000c:00000300:00000110:11223344:000005b1") ==
             std::string::npos ||
         output.events.find("close=00000000:00000000;") == std::string::npos)) {
      return 2;
    }
    if (vector.name == "front-handled" && output.result != 1U) return 3;
    if (vector.name == "back-handled" && output.result != 1U) return 4;
    if (vector.name == "paint" && output.result != 0xCAFEBABEU) return 5;
    if (vector.name == "sizing-true" && output.result != 1U) return 6;
    if (vector.name == "command-previous" &&
        output.events.find("step=000001b0:ffffffff;") == std::string::npos) {
      return 7;
    }
    if (vector.name == "command-end" &&
        output.events.find("end-dialog=00000300:00000000;") == std::string::npos) {
      return 8;
    }
    if (vector.name == "command-notify-highbit" &&
        output.events.find("notify=000001b0:00008000:00000300;") ==
            std::string::npos) {
      return 9;
    }
    if (vector.name == "left-up-match" &&
        output.events.find("left-up=000001b0:00000002;") == std::string::npos) {
      return 10;
    }
    if (vector.name == "right-up-match" &&
        output.events.find("right-up=000001b0:00000003;") == std::string::npos) {
      return 11;
    }
    if (vector.name == "left-up-no-capture" &&
        output.events.find("get-capture;") == std::string::npos) {
      return 12;
    }
  }
  return 0;
}
