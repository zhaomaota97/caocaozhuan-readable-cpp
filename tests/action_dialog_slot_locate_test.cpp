#include <action_dialog_slot_locate_fixture.hpp>

#include <string>

int main() {
  using namespace action_dialog_slot_locate_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_dialog_slot_locate.tsv");
  if (vectors.size() != 6U) return 1;
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    if (vector.count < 200U) {
      const auto insert = output.events.find(
          "insert=004b0770:" +
          hex32(vector.source[0]) + ':' + hex32(vector.source[2]) + ':' +
          hex32(vector.source[3]) + ';');
      if (insert == std::string::npos) return 2;
      if (output.events.find("half=") != std::string::npos) return 3;
      if (output.events.find("identity=") != std::string::npos) return 4;
      if (output.events.find("dialog=") != std::string::npos) return 5;
      if (output.events.find(
              "return=" + hex32(vector.insert_result) + ';') ==
          std::string::npos) return 6;
    } else {
      const auto record_address = 0x004AEB68U +
          static_cast<std::uint32_t>(vector.half) * 0x28U;
      if (output.events.find("insert=") != std::string::npos) return 7;
      if (output.events.find(
              "half=004b0770:" + hex32(vector.half) + ';') ==
          std::string::npos) return 8;
      if (output.events.find(
              "identity=" + hex32(record_address) + ':' +
              hex32(vector.identity) + ';') == std::string::npos) return 9;
      if (output.events.find(
              "dialog=" + hex32(vector.window) + ':' +
              hex32(vector.identity) + ":0048e708:00000000;") ==
          std::string::npos) return 10;
      if (output.events.find("return=000000c8;") == std::string::npos) return 11;
    }
    if (output.state == 0U) return 12;
  }
  return 0;
}
