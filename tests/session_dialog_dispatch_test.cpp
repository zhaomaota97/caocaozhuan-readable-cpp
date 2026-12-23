#include <session_dialog_dispatch_fixture.hpp>

#include <string>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       session_dialog_dispatch_test_support::load_vectors(argv[1])) {
    const auto row = session_dialog_dispatch_test_support::run(vector);
    const std::string prefix = vector.name + '|';
    if (row.compare(0, prefix.size(), prefix) != 0) return 1;
    if (vector.name == "initialize") {
      const std::string expected =
          prefix +
          "I7f010000|A7f020000,7f010000|G7f020000|R7f020000|"
          "U7f020000|S7f020000|D7f020000|C7f010000,7f030000";
      if (row != expected) return 2;
    } else if (vector.name == "confirm") {
      const std::string expected =
          prefix +
          "B004b1b18,00000002|T|P004b69b0,00000005,00000001|"
          "X|E7f010003,00000000";
      if (row != expected) return 3;
    } else if (vector.name == "cancel") {
      const std::string expected =
          prefix +
          "Z7f020005,000000ff|K7f020005|X|H76543210|"
          "E7f010005,00000000";
      if (row != expected) return 4;
    } else if (vector.name == "static-colour") {
      if (row.find("|Y7f0b0000,7f0c0000,1,00000000|"
                   "J7f020009,7f0b0000,7f0c0000") == std::string::npos) {
        return 5;
      }
    } else if (vector.name == "edit-colour") {
      if (row.find("|F7f090000,7f0a0000,1,00000000") == std::string::npos) {
        return 7;
      }
    } else if (vector.name == "unknown-message" ||
               vector.name == "destroy-message") {
      if (row != prefix) return 6;
    }
  }
  return 0;
}
