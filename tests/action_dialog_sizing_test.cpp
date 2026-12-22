#include <action_dialog_sizing_fixture.hpp>

#include <array>
#include <cstddef>
#include <string>

struct Expected {
  const char* name;
  const char* events;
};

int main() {
  using namespace action_dialog_sizing_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_dialog_sizing.tsv");
  constexpr std::array<Expected, 7> expected = {{
      {"unknown", "result=00000000;width=feedface;height=deadbeef;"},
      {"normal", "get=0000044a;client=5000044a:0000000a:00000014:0000006e:"
                 "000000dc;dc=11111111;caps=60000000:0000005a;"
                 "mul=00000009:00000060:00000048;"
                 "release=11111111:60000000;result=00000001;width=00000064;"
                 "height=00000014;"},
      {"zero", "get=0000044a;client=5000044a:00000000:00000000:00000000:"
               "00000000;dc=11111111;caps=60000000:0000005a;"
               "mul=00000009:00000000:00000048;"
               "release=11111111:60000000;result=00000001;width=00000000;"
               "height=00000002;"},
      {"negative-size", "get=0000044a;client=5000044a:0000006e:000000dc:"
                        "0000000a:00000014;dc=11111111;"
                        "caps=60000000:0000005a;"
                        "mul=00000009:00000060:00000048;"
                        "release=11111111:60000000;result=00000001;"
                        "width=ffffff9c;height=ffffffff;"},
      {"wrapped-width", "get=0000044a;client=5000044a:7fffffff:00000000:"
                        "80000000:00000000;dc=11111111;"
                        "caps=60000000:0000005a;"
                        "mul=00000009:00000060:00000048;"
                        "release=11111111:60000000;result=00000001;"
                        "width=00000001;height=80000001;"},
      {"high-selector", "result=00000000;width=feedface;height=deadbeef;"},
      {"negative-caps", "get=0000044a;client=5000044a:0000000a:00000014:"
                        "0000006e:000000dc;dc=11111111;"
                        "caps=60000000:0000005a;"
                        "mul=00000009:80000000:00000048;"
                        "release=11111111:60000000;result=00000001;"
                        "width=00000064;height=00000002;"},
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
