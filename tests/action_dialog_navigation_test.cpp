#include <action_dialog_navigation_fixture.hpp>

#include <string>

int main() {
  using namespace action_dialog_navigation_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_dialog_navigation.tsv");
  if (vectors.size() != 8U) return 1;
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    if (output.state == 0U) return 2;
    if (output.events.find("item=00000300:0000044a;message=00002128:00000147:") !=
        0U) return 3;
    if (output.events.find("message=00002128:00000146:") ==
        std::string::npos) return 4;
    const bool changed = output.events.find("notify=00000000:00000009:00000000;") !=
        std::string::npos;
    if ((vector.name == "unchanged" || vector.name == "past-last" ||
         vector.name == "wrap-negative") && changed) return 5;
    if ((vector.name == "negative" || vector.name == "last" ||
         vector.name == "empty" || vector.name == "already-negative" ||
         vector.name == "wrap-positive") && !changed) return 6;
    if (vector.name == "empty" &&
        output.events.find("message=00002128:0000014e:ffffffff:00000000;") ==
            std::string::npos) return 7;
  }
  return 0;
}
