#include <action_dialog_selection_notification_fixture.hpp>

#include <string>

int main() {
  using namespace action_dialog_selection_notification_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR
      "/tests/vectors/action_dialog_selection_notification.tsv");
  if (vectors.size() != 12U) return 1;
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    if (vector.name == "code7-null" &&
        (output.events.find("item=00000300:0000044a;") != 0U ||
         output.events.find("sound=00000000;") == std::string::npos)) return 2;
    if (vector.name == "code10-focus" &&
        output.events.find("sound=00000001;") == std::string::npos) return 3;
    if (vector.name == "code10-other" &&
        output.events.find("sound=") != std::string::npos) return 4;
    if (vector.name == "empty" &&
        output.events.find("setEnabled=00000000:00000000;") ==
            std::string::npos) return 5;
    if (vector.name == "change-owner" &&
        (output.events.find("sound=00000000;") == std::string::npos ||
         output.events.find("details=00000000:00000000;") ==
             std::string::npos)) return 6;
    if (vector.name == "change-null" &&
        output.events.find("sound=") != std::string::npos) return 7;
    if ((vector.name == "same" || vector.name == "reject") &&
        output.events.find("overview=") != std::string::npos) return 8;
    if (vector.name == "change-owner" &&
        (output.selected != vector.item_state ||
         output.events.find("virtual=00000900;") == std::string::npos)) return 9;
  }
  return 0;
}
