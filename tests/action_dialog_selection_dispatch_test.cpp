#include <action_dialog_selection_dispatch_fixture.hpp>

#include <array>
#include <cstddef>
#include <string>

struct Expected {
  const char* name;
  const char* events;
};

int main() {
  using namespace action_dialog_selection_dispatch_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_dialog_selection_dispatch.tsv");
  constexpr std::array<Expected, 8> expected = {{
      {"gate-blocked", "select=00000000;gate=00000000:00000000;"},
      {"gate-allowed", "select=00000001;gate=00000001:00000001;sound;"
                       "affordability=010203;"},
      {"gate-negative", "select=ffffffff;gate=ffffffff:00000001;sound;"
                        "affordability=ff0000;"},
      {"gate-high-index", "select=00010007;gate=00010007:80000000;sound;"
                          "affordability=0a0b0c;"},
      {"quantity-blocked", "select=ffffffff;gate=ffffffff:00000000;"},
      {"quantity-allowed", "select=00000009;gate=00000009:00000001;"
                           "sound;quantity=000102;"},
      {"quantity-negative-index", "select=ffffffff;gate=ffffffff:00000001;"
                                  "sound;quantity=f10203;"},
      {"quantity-high-index", "select=00010001;gate=00010001:00000001;"
                              "sound;quantity=010102;"},
  }};
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    for (std::size_t index = 0; index < expected.size(); ++index) {
      if (vector.name == expected[index].name &&
          output != expected[index].events) return 10 + static_cast<int>(index);
    }
  }
  return 0;
}
