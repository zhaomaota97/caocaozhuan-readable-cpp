#include <action_dialog_rectangle_refresh_fixture.hpp>

#include <string>

int main() {
  using namespace action_dialog_rectangle_refresh_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_dialog_rectangle_refresh.tsv");
  if (vectors.size() != 4U) return 1;
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    if (output.state == 0U) return 2;
    const std::string first_window = hex32(0x1000U + 0x58EU * 4U);
    const std::string second_window = hex32(0x1000U + 0x58FU * 4U);
    const std::string dialog = hex32(vector.dialog);
    if (output.events.find("item=" + dialog + ":0000058e;rect=00000000:" +
                           first_window + ";") != 0U) return 3;
    if (output.events.find("item=" + dialog + ":0000058f;rect=00000001:" +
                           second_window + ";") == std::string::npos) return 4;
    if (output.events.find("invalidate=" + dialog + ":") ==
            std::string::npos ||
        output.events.find("update=" + dialog + ";") == std::string::npos) {
      return 5;
    }
  }
  return 0;
}
