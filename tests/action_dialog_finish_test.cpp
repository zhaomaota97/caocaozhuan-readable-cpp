#include <action_dialog_finish_fixture.hpp>

#include <string>

int main() {
  using namespace action_dialog_finish_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_dialog_finish.tsv");
  if (vectors.size() != 12U) return 1;
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    if (output.find("get=dialog:00000582") == std::string::npos) return 2;
    if (output.find("attach=00000090:00000582") == std::string::npos) return 3;
    if (output.find("parent=434:overlay") == std::string::npos) return 4;
    if (output.find("message=44a:0000014e:00000000:null") ==
        std::string::npos) return 5;
    if (output.find("notify=receiver:00000009:null") == std::string::npos)
      return 6;
    if (output.find("muldiv=00000009:") == std::string::npos) return 7;
    if (output.find("message=44a:00000153:ffffffff:") ==
        std::string::npos) return 8;
  }
  return 0;
}
