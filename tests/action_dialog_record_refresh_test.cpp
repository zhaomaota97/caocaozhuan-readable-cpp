#include <action_dialog_record_refresh_fixture.hpp>

#include <algorithm>
#include <cstddef>
#include <string>

int main() {
  using namespace action_dialog_record_refresh_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_dialog_record_refresh.tsv");
  if (vectors.size() != 4U) return 1;
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    std::size_t expected_calls = 0;
    for (std::size_t index = 0; index < 200U; ++index) {
      const auto action = static_cast<std::uint8_t>(
          index * vector.multiplier + vector.offset);
      if (action != 0xffU) ++expected_calls;
    }
    const auto occurrences = [&output](const std::string& needle) {
      std::size_t count = 0;
      for (auto position = output.events.find(needle); position !=
           std::string::npos; position = output.events.find(
               needle, position + needle.size())) {
        ++count;
      }
      return count;
    };
    if (occurrences("field=") != 1U) return 2;
    if (occurrences("eval=") != expected_calls) return 3;
    if (occurrences("refresh=1;") != 1U) return 4;
    if (output.state == 0U) return 5;
  }
  return 0;
}
