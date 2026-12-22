#include <action_dialog_action_selection_fixture.hpp>

#include <array>
#include <string>

struct Expected {
  const char* name;
  const char* events;
};

int main() {
  using namespace action_dialog_action_selection_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_dialog_action_selection.tsv");
  constexpr std::array<Expected, 12> expected = {{
      {"selection-0-success",
       "lookup=00000200:00000000:00000001:aa000011;"
       "state-30=00000200:00000000:55000066;"
       "state-2f=00000200:00000000:33000044;"
       "lookup=00000200:00000000:00000002:bb000022;"
       "commit=00000300:00000022:00000044:00000066;unchanged=1;"},
      {"selection-1-success",
       "lookup=00000200:00000001:00000001:11020304;"
       "state-30=00000200:00000001:0c0d0e0f;"
       "state-2f=00000200:00000001:08090a0b;"
       "lookup=00000200:00000001:00000002:22050607;"
       "commit=00000300:00000007:0000000b:0000000f;unchanged=1;"},
      {"selection-2-success",
       "lookup=00000200:00000002:00000001:fe000011;"
       "state-30=00000200:00000002:fb000044;"
       "state-2f=00000200:00000002:fc000033;"
       "lookup=00000200:00000002:00000002:fd000022;"
       "commit=00000300:00000022:00000033:00000044;unchanged=1;"},
      {"selection-3-early", "unchanged=1;"},
      {"selection-high-byte-ignored",
       "lookup=00000200:00000001:00000001:aa000011;"
       "state-30=00000200:00000001:55000066;"
       "state-2f=00000200:00000001:33000044;"
       "lookup=00000200:00000001:00000002:bb000022;"
       "commit=00000300:00000022:00000044:00000066;unchanged=1;"},
      {"lookup-ff-short-circuit",
       "lookup=00000200:00000000:00000001:000000ff;unchanged=1;"},
      {"lookup-high-bits-ignored",
       "lookup=00000200:00000000:00000001:ab00ff00;"
       "state-30=00000200:00000000:55000066;"
       "state-2f=00000200:00000000:33000044;"
       "lookup=00000200:00000000:00000002:cd00ee11;"
       "commit=00000300:00000011:00000044:00000066;unchanged=1;"},
      {"state-high-bits-truncated",
       "lookup=00000200:00000002:00000001:11000000;"
       "state-30=00000200:00000002:12345666;"
       "state-2f=00000200:00000002:abcdef44;"
       "lookup=00000200:00000002:00000002:22000000;"
       "commit=00000300:00000000:00000044:00000066;unchanged=1;"},
      {"second-lookup-reused-never",
       "lookup=00000200:00000001:00000001:aa000001;"
       "state-30=00000200:00000001:44005566;"
       "state-2f=00000200:00000001:11002233;"
       "lookup=00000200:00000001:00000002:bb00cc22;"
       "commit=00000300:00000022:00000033:00000066;unchanged=1;"},
      {"null-controller",
       "lookup=00000000:00000000:00000001:aa000011;"
       "state-30=00000000:00000000:55000066;"
       "state-2f=00000000:00000000:33000044;"
       "lookup=00000000:00000000:00000002:bb000022;"
       "commit=00000300:00000022:00000044:00000066;unchanged=1;"},
      {"selection-ffff-early", "unchanged=1;"},
      {"lookup-ff-high-byte-not-gate",
       "lookup=00000200:00000000:00000001:ff000000;"
       "state-30=00000200:00000000:55000066;"
       "state-2f=00000200:00000000:33000044;"
       "lookup=00000200:00000000:00000002:bb000022;"
       "commit=00000300:00000022:00000044:00000066;unchanged=1;"},
  }};
  if (vectors.size() != expected.size()) return 1;
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    if (vectors[index].name != expected[index].name ||
        run(vectors[index]).events != expected[index].events) {
      return 10 + static_cast<int>(index);
    }
  }
  return 0;
}
