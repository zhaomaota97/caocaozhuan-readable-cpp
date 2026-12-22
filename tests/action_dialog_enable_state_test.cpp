#include <action_dialog_enable_state_fixture.hpp>

#include <string>

int main() {
  using namespace action_dialog_enable_state_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_dialog_enable_state.tsv");
  if (vectors.size() != 6U) return 1;
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    if (output.state == 0U) return 2;
    if (vector.name == "disabled" &&
        (output.events.find("show=00000000;") == std::string::npos ||
         output.events.find("refresh=") != std::string::npos ||
         output.events.find("message=") != std::string::npos)) return 3;
    if (vector.name == "enabled-one" &&
        (output.events.find("show=00000005;refresh=00000000;") ==
             std::string::npos ||
         output.events.find("message=00002128:00000147:00000000:00000000;"
                            "message=00002128:00000146:00000000:00000000;") ==
             std::string::npos ||
         output.events.find("enable=0000200c:00000001;") == std::string::npos ||
         output.events.find("enable=00002010:00000001;") == std::string::npos)) {
      return 4;
    }
    if (vector.name == "enabled-last" &&
        output.events.find("enable=00002010:00000000;") == std::string::npos) {
      return 5;
    }
    if (vector.name == "enabled-out-of-range" &&
        output.events.find("enable=00002010:00000000;") == std::string::npos) {
      return 6;
    }
  }
  return 0;
}
