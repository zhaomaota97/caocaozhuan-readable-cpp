#include <action_dialog_list_finalize_fixture.hpp>

#include <array>
#include <cstddef>
#include <string>

int main() {
  using namespace action_dialog_list_finalize_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_dialog_list_finalize.tsv");
  if (vectors.size() != 4U) return 1;
  constexpr std::array<const char*, 7> kOrder = {{
      "attachlist=", "get=", "attachitem=", "primary=", "prepare=",
      "finish=", "attach=",
  }};
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    std::size_t previous = 0;
    for (const char* token : kOrder) {
      const auto position = output.find(token, previous);
      if (position == std::string::npos) return 2;
      previous = position + 1U;
    }
  }
  return 0;
}
