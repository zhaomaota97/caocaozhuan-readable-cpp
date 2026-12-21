#include "support/map_unit_hover_fixture.hpp"

#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

}  // namespace

int main() {
  const auto vectors = map_unit_hover_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/map_unit_hover.tsv");
  if (vectors.size() != 8U) return 10;

  if (map_unit_hover_test_support::run(vectors[0]) !=
      "name=early-skip trace=unit:18;") return 11;

  const auto negative = map_unit_hover_test_support::run(vectors[1]);
  if (!contains(negative, "unit:18;prepare;region:1:0:1:1;image;"
      "capture:304:512:48:48;cursor:0:1;retain;configure:2:0:3:2;")) {
    return 12;
  }
  if (!contains(negative, "text-move:52:524;text:record;"
      "text-move:52:552;type:1;text-set:53;text:player;text-set:18;")) {
    return 13;
  }
  if (!contains(negative, "first:1;lookup:107968;"
      "bitmap:368:580:16:16:4;")) return 14;
  if (!contains(negative, "lookup:107968;copy:256;gray:16:16;")) return 15;

  const auto adjusted = map_unit_hover_test_support::run(vectors[2]);
  if (!contains(adjusted, "region:4:4:1:1;image;capture:224:256:48:48;")) {
    return 16;
  }
  if (!contains(adjusted,
      "configure:1:3:3:2;image;bitmap:88:216:48:48:0;")) {
    return 17;
  }

  const auto command = map_unit_hover_test_support::run(vectors[4]);
  if (!contains(command, "type:0;command:1;text-set:21;text:command;")) {
    return 18;
  }
  const auto icons = map_unit_hover_test_support::run(vectors[5]);
  if (!contains(icons, "first:0;editable:1;lookup:108224;") ||
      !contains(icons, "selection:0;fourth:1;lookup:108736;")) return 19;

  const auto selection = map_unit_hover_test_support::run(vectors[6]);
  if (!contains(selection, "selection:1;lookup:108480;") ||
      !contains(selection,
      "fourth:1;lookup:108736;bitmap:480:644:16:16:4;release;pump;"
      "scroll;pump;state:1;refresh-state;")) return 20;

  const auto one_axis = map_unit_hover_test_support::run(vectors[7]);
  if (!contains(one_axis,
      "unit:0;prepare;region:255:2:1:1;image;capture:12368:288:48:48;")) {
    return 21;
  }
  return 0;
}
