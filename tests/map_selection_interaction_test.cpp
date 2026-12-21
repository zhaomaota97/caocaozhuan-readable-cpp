#include "support/map_selection_interaction_fixture.hpp"

#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

}  // namespace

int main() {
  using namespace map_selection_interaction_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/map_selection_interaction.tsv");
  if (vectors.size() != 14U) return 10;

  const auto immediate = run(vectors[0]);
  if (!contains(immediate.trace,
      "init:static;exit:4544ce;refresh-state;refresh-cursor;"
      "update:03:04;copy:03:04;occupant:03:04:05;")) return 11;
  if (immediate.coordinate != std::array<std::uint8_t, 2>{0x03U, 0x04U})
    return 12;

  const auto exit_two = run(vectors[1]);
  if (!contains(exit_two.trace,
      "send:305419896:514:0:0;query:2;pump;refresh-cursor;"
      "map-state:0;timing:0;"
      "update:06:07;copy:06:07;occupant:06:07:05;query:2;"))
    return 13;
  if (exit_two.coordinate[0] != 0xFFU) return 14;

  const auto delayed = run(vectors[2]);
  if (!contains(delayed.trace,
      "map-state:0;timing:1;increment;refresh-map;delay:4;"))
    return 15;

  const auto blocked = run(vectors[3]);
  if (!contains(blocked.trace, "map-state:1;") ||
      contains(blocked.trace, "increment;")) return 16;

  const auto empty = run(vectors[4]);
  if (!contains(empty.trace,
      "update:02:02;copy:02:02;occupant:02:02:06;refresh-state;"
      "config:06;lookup:4822:0:4;reset:06;")) return 17;

  const auto mode_one = run(vectors[5]);
  if (!contains(mode_one.trace, "flag:05:01;flag:05:01;reset:05;"))
    return 18;

  const auto rendered = run(vectors[6]);
  if (!contains(rendered.trace,
      "render:05:03:05:05;visible:2271560481;identity:05:42;select:42;"))
    return 19;

  const auto cross_group = run(vectors[7]);
  if (!contains(cross_group.trace,
      "flag:05:01;flag:07:00;render:07:00:05:05;")) return 20;

  const auto same_group = run(vectors[8]);
  if (!contains(same_group.trace,
      "flag:05:01;flag:08:01;reset:08;")) return 21;

  const auto invalid = run(vectors[9]);
  if (!contains(invalid.trace,
      "occupant:02:02:ff;refresh-state;query:2;") ||
      contains(invalid.trace, "lookup:")) return 22;

  const auto non_unit = run(vectors[10]);
  if (!contains(non_unit.trace, "config:06;query:2;") ||
      contains(non_unit.trace, "lookup:")) return 23;

  const auto hidden = run(vectors[11]);
  if (!contains(hidden.trace, "visible:2271560481;") ||
      contains(hidden.trace, "identity:")) return 24;

  const auto initialized = run(vectors[12]);
  if (contains(initialized.trace, "init:") ||
      initialized.initialization_flags != 1U) return 25;

  const auto edge = run(vectors[13]);
  if (contains(edge.trace, "pump;") == false ||
      contains(edge.trace, "query:1;query:1;query:2;")) return 26;
  if (edge.initialization_flags != 5U || edge.edge_state != 1U) return 27;
  return 0;
}
