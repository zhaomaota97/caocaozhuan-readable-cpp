#include <action_dialog_constructor_fixture.hpp>

#include <array>
#include <string>

int main() {
  using namespace action_dialog_constructor_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_dialog_constructor.tsv");
  if (vectors.size() != 4U) return 1;
  constexpr std::array<const char*, 6> kOrder = {{
      "init=00000008;", "init=000006a0;", "store-primary=00000008:000006a0;",
      "store-secondary=000006a0:00000008;", "return=1;", "state=",
  }};
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    const auto text = output.events + "state=" + hex32(output.state);
    std::size_t previous = 0;
    for (const char* token : kOrder) {
      const auto position = text.find(token, previous);
      if (position == std::string::npos) return 2;
      previous = position + 1U;
    }
  }
  return 0;
}
