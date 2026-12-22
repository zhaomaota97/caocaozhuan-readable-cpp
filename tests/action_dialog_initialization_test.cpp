#include <action_dialog_initialization_fixture.hpp>

#include <array>
#include <cstddef>
#include <string>

struct Expected {
  const char* name;
  const char* events;
};

int main() {
  using namespace action_dialog_initialization_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_dialog_initialization.tsv");
  constexpr std::array<Expected, 4> expected = {{
      {"default", "center=11111111:22222222;query=004b0770;"
                  "set=11111111:00000475:12345678:00000000;get=0000056d;"
                  "attachsub=0000027c:5000056d;get=000005b1;get=000003eb;"
                  "configure=5000056d:00486c60:500005b1:500003eb;"
                  "send=5000056d:0000130c:00000000:00000000;"},
      {"zeros", "center=00000000:00000000;query=004b0770;"
                "set=00000000:00000475:00000000:00000000;get=0000056d;"
                "attachsub=0000027c:5000056d;get=000005b1;get=000003eb;"
                "configure=5000056d:00486c60:500005b1:500003eb;"
                "send=5000056d:0000130c:00000000:00000000;"},
      {"high-bits", "center=ffffffff:deadbeef;query=004b0770;"
                    "set=ffffffff:00000475:fedcba98:00000000;get=0000056d;"
                    "attachsub=0000027c:5000056d;get=000005b1;get=000003eb;"
                    "configure=5000056d:00486c60:500005b1:500003eb;"
                    "send=5000056d:0000130c:00000000:00000000;"},
      {"sign-bit", "center=80000000:00000001;query=004b0770;"
                   "set=80000000:00000475:80000001:00000000;get=0000056d;"
                   "attachsub=0000027c:5000056d;get=000005b1;get=000003eb;"
                   "configure=5000056d:00486c60:500005b1:500003eb;"
                   "send=5000056d:0000130c:00000000:00000000;"},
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
