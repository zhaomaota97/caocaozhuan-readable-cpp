#include "support/action_panel_render_fixture.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
  using namespace action_panel_render_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_panel_render.tsv");
  if (vectors.size() != 5U) {
    std::cerr << "unexpected vector count\n";
    return 1;
  }
  const std::vector<std::string> expected = {
      "name=normal-no-prompt byte1=03 events=attack;state:17;select:03:05;"
      "special:00000000;store:17;select:03:ff;coordinates;follow:34:12:03;"
      "finish;",
      "name=prompt-random-fail byte1=07 events=attack;state:28;select:07:09;"
      "special:00000000;store:28;select:07:ff;coordinates;follow:cd:ab:07;"
      "random:00000019:00;finish;",
      "name=prompt-formats byte1=02 events=attack;state:3c;select:02:04;"
      "special:00000000;store:3c;select:02:ff;coordinates;follow:dc:fe:02;"
      "random:00000019:01;format:33333333;refresh;"
      "restore:hook-text:33333333;finish;",
      "name=high-values byte1=ff events=attack;state:80;select:ff:fe;"
      "special:00000000;store:80;select:ff:ff;coordinates;follow:ff:00:ff;"
      "random:00000019:01;format:89abcdef;refresh;"
      "restore:hook-text:89abcdef;finish;",
      "name=zero-coordinates byte1=00 events=attack;state:00;select:00:00;"
      "special:00000000;store:00;select:00:ff;coordinates;follow:00:00:00;"
      "random:00000019:01;format:00000000;refresh;"
      "restore:hook-text:00000000;finish;",
  };
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto actual = run(vectors[index]);
    if (actual != expected[index]) {
      std::cerr << actual << "\nexpected:\n" << expected[index] << '\n';
      return 1;
    }
  }
  return 0;
}
