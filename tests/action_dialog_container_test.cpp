#include <action_dialog_container_fixture.hpp>

#include <array>
#include <string>

int main() {
  using namespace action_dialog_container_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_dialog_container.tsv");
  if (vectors.size() != 4U) return 1;
  constexpr std::array<const char*, 8> order = {{
      "init=0000000c;", "init=000000e0;", "init=000001b0;",
      "init=0000027c;", "store-primary=0000000c:000001b0;",
      "store-secondary=000001b0:0000000c;", "return=1;", "state=",
  }};
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    const auto text = output.events + "state=" + hex32(output.state);
    std::size_t previous = 0;
    for (const char* token : order) {
      const auto position = text.find(token, previous);
      if (position == std::string::npos) return 2;
      previous = position + 1U;
    }
  }
  return 0;
}
