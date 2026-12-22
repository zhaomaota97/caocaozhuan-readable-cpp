#include <action_dialog_detail_fixture.hpp>

#include <string>

int main() {
  using namespace action_dialog_detail_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_dialog_detail.tsv");
  if (vectors.size() != 8U) return 1;
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    if (output.find("get=dialog:0000058e") == std::string::npos) return 2;
    if (output.find("get=dialog:0000058f") == std::string::npos) return 3;
    if (vector.name == "first-enabled" &&
        output.find("render=00000030:dc:") == std::string::npos) return 4;
    if (vector.name == "second-enabled" &&
        output.find("render=00000050:dc:") == std::string::npos) return 5;
    if (vector.name == "first-disabled" &&
        output.find("client=") != std::string::npos) return 6;
    if (vector.name == "no-match" &&
        output.find("enabled=") != std::string::npos) return 7;
  }
  return 0;
}
