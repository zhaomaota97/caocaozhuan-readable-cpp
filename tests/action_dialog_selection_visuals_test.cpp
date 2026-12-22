#include <action_dialog_selection_visuals_fixture.hpp>

#include <array>
#include <cstddef>
#include <string>

struct Expected {
  const char* name;
  const char* events;
};

int main() {
  using namespace action_dialog_selection_visuals_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_dialog_selection_visuals.tsv");
  constexpr std::array<Expected, 9> expected = {{
      {"state-unchanged", "state=00000001;"},
      {"state-inactive-to-zero", "item=0000056f;redraw=0000356f:00000005;"
                                 "record=ff00000000000000;state=00000000;"},
      {"state-zero-to-two", "item=0000056f;redraw=0000356f:00000005;"
                            "item=00000575;redraw=00003575:00000005;"
                            "record=ff00000000000000;state=00000002;"},
      {"state-one-to-inactive", "item=00000572;redraw=00003572:00000005;"
                                "record=ff00000000000000;state=00000004;"},
      {"state-wrapped-high", "item=00000572;redraw=00003572:00000005;"
                             "item=0000056f;redraw=0000356f:00000005;"
                             "record=ff00000000000000;state=00000000;"},
      {"draw-default", "color=0000000f;color=00000008;"
                       "styled=0000010f:00000108:00000001;detail;"},
      {"draw-match", "color=0000000f;color=00000008;control=0000056f;"
                     "color=0000000d;color=0000000e;"
                     "styled=0000010d:0000010e:00000001;detail;"},
      {"draw-mismatch", "color=0000000f;color=00000008;control=00000570;"
                        "styled=0000010f:00000108:00000001;detail;"},
      {"draw-wrapped-high", "color=0000000f;color=00000008;control=0000056f;"
                            "color=0000000d;color=0000000e;"
                            "styled=0000010d:0000010e:00000001;detail;"},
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
