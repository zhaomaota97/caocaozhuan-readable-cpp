#include <action_dialog_visibility_mode_fixture.hpp>

#include <array>
#include <cstddef>
#include <string>

struct Expected {
  const char* name;
  const char* events;
};

int main() {
  using namespace action_dialog_visibility_mode_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_dialog_visibility_mode.tsv");
  constexpr std::array<Expected, 9> expected = {{
      {"unchanged-visible-zero", "set=000001b0:00000001;field=000000e0;"
                                "show=11111111:00000000;field=0000000c;"
                                "show=22222222:00000005;state=00000000;"},
      {"changed-visible-zero", "visible=33333333;sound;set=000001b0:00000001;"
                              "field=000000e0;show=11111111:00000000;"
                              "field=0000000c;show=22222222:00000005;"
                              "state=00000000;"},
      {"changed-invisible-zero", "visible=33333333;set=000001b0:00000001;"
                                "field=000000e0;show=11111111:00000000;"
                                "field=0000000c;show=22222222:00000005;"
                                "state=00000000;"},
      {"changed-visible-one", "visible=33333333;sound;set=000001b0:00000000;"
                             "field=0000000c;show=22222222:00000000;"
                             "field=000000e0;show=11111111:00000005;"
                             "state=00000001;"},
      {"unchanged-invisible-one", "set=000001b0:00000000;field=0000000c;"
                                 "show=22222222:00000000;field=000000e0;"
                                 "show=11111111:00000005;state=00000001;"},
      {"other-mode", "visible=33333333;sound;state=00000002;"},
      {"other-unchanged", "state=00000002;"},
      {"wrapped-high", "visible=33333333;sound;set=000001b0:00000001;"
                      "field=000000e0;show=11111111:00000000;"
                      "field=0000000c;show=22222222:00000005;"
                      "state=00000000;"},
      {"negative-other", "visible=33333333;state=000000ff;"},
  }};
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    for (std::size_t index = 0; index < expected.size(); ++index) {
      if (vector.name == expected[index].name &&
          output != expected[index].events) {
        return 10 + static_cast<int>(index);
      }
    }
  }
  return 0;
}
