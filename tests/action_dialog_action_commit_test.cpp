#include <action_dialog_action_commit_fixture.hpp>

#include <string>

int main() {
  using namespace action_dialog_action_commit_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_dialog_action_commit.tsv");
  if (vectors.size() != 9U) return 1;
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    if (output.state == 0U) return 2;
    if (vector.name == "action-three" && !output.events.empty()) return 3;
    if (vector.name == "negative-action" && !output.events.empty()) return 4;
    if (vector.name == "lookup-ff" &&
        output.events != "lookup=00000100:00000001;") return 5;
    if (vector.name == "remove-failure" &&
        output.events.find("sound=00000000;") == std::string::npos) return 6;
    if (vector.name == "remove-failure" &&
        output.events.find("notify=") != std::string::npos) return 7;
    if (vector.name == "limit-199" &&
        output.events.find("sound=00000000;") != std::string::npos) return 8;
    if (vector.name == "success-limit-200" &&
        output.events !=
            "lookup=00000100:00000001;count;sound=00000000;"
            "remove=00000000:00000001;sound=00000001;"
            "notify=00000000:00000001;overview=00000000;"
            "word=00000100;toggle=00000abc;layout=00000500;") {
      return 9;
    }
  }
  return 0;
}
