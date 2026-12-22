#include <action_dialog_record_insert_fixture.hpp>

#include <string>

int main() {
  using namespace action_dialog_record_insert_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_dialog_record_insert.tsv");
  if (vectors.size() != 6U) return 1;
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    const bool eligible = (vector.index & 0xffU) < 200U;
    if (output.events.find("locate=") == std::string::npos) return 2;
    const bool submitted = output.events.find("submit=") != std::string::npos;
    if (submitted != eligible) return 3;
    const bool initialized = output.events.find("current=1;") !=
        std::string::npos;
    if (initialized != (eligible && vector.current == 0xffffffffU)) return 4;
    if (output.state == 0U) return 5;
  }
  return 0;
}
