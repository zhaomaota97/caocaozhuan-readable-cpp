#include <action_dialog_width_query_fixture.hpp>

#include <cstddef>
#include <string>

int main() {
  using namespace action_dialog_width_query_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_dialog_width_query.tsv");
  if (vectors.size() != 6U) return 1;
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    std::int32_t expected = 0;
    std::size_t calls = 0;
    if (vector.mode != 0) {
      expected = add_wrapping(vector.first, 10);
      calls = 1U;
    } else {
      const auto shifted = add_wrapping(vector.first, 5);
      if (shifted < 0x33) expected = 0x33 + 0x36;
      else {
        expected = add_wrapping(add_wrapping(vector.second, 5), 0x36);
        calls = 2U;
      }
      if (shifted < 0x33) calls = 1U;
    }
    if (output.result != expected) return 2;
    std::size_t actual_calls = 0;
    for (auto position = output.events.find("send=");
         position != std::string::npos;
         position = output.events.find("send=", position + 5U)) {
      ++actual_calls;
    }
    if (actual_calls != calls) return 3;
  }
  return 0;
}
