#include <action_dialog_paint_fixture.hpp>

#include <string>

int main() {
  using namespace action_dialog_paint_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_dialog_paint.tsv");
  if (vectors.size() != 16U) return 1;
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    if (vector.name == "initial" &&
        output.events.find("init=normal:00000002:00000005;") ==
            std::string::npos) {
      return 2;
    }
    if (vector.name == "initialized" &&
        output.events.find("init=") != std::string::npos) {
      return 3;
    }
    if (vector.name == "dark" &&
        output.events.find("text=record:ffffffff:") == std::string::npos) {
      return 4;
    }
    if (vector.name == "hover" &&
        output.events.find("tile=selected:010000aa:") == std::string::npos) {
      return 5;
    }
    if (vector.name == "disabled" &&
        output.events.find(":01000018:00ffffff:") == std::string::npos) {
      return 6;
    }
    if (vector.name == "window-mismatch" &&
        output.events.find("palette=") != std::string::npos) {
      return 7;
    }
    if (vector.name == "tile-fallback" &&
        output.events.find("brush=01000013;") == std::string::npos) {
      return 8;
    }
    if (vector.name == "item-height-minus-one" &&
        output.events.find("tile=normal:01000013:") == std::string::npos) {
      return 9;
    }
    if (vector.name == "record-failed" &&
        output.events.find("extract=") != std::string::npos) {
      return 10;
    }
    if (vector.name == "positive-left" &&
        output.events.find("region=00000001:00000002:00000066:00000035;") ==
            std::string::npos) {
      return 11;
    }
    if (vector.name == "qualified" &&
        output.events.find(":00000080:ffffffff:") == std::string::npos) {
      return 12;
    }
    if (vector.name == "hover-enabled" &&
        output.events.find("threshold=") != std::string::npos) {
      return 13;
    }
    if (output.result != 0U) return 14;
  }
  return 0;
}
