#include "support/map_interaction_state_fixture.hpp"

#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

}  // namespace

int main() {
  using namespace map_interaction_state_test_support;
  const auto vectors = map_interaction_state_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/map_interaction_state.tsv");
  if (vectors.size() != 17U) return 10;

  const auto hit = run(vectors[0]);
  if (!contains(hit.trace,
      "init;update;copy:11:22;client:287454020;hit;style:0c;") ||
      hit.value != 0 || hit.edge_state != 0) return 11;

  const auto top_band = run(vectors[1]);
  if (!contains(top_band.trace, "hit;style:0c;") ||
      contains(top_band.trace, "active;")) return 12;

  const auto inactive = run(vectors[2]);
  if (!contains(inactive.trace, "hit;active;") ||
      contains(inactive.trace, "style:") || inactive.value != 0) return 13;

  const auto left = run(vectors[3]);
  if (!contains(left.trace,
      "style:06;query;deadline:2;refresh;move:0:1:00;wait;") ||
      left.value != 1 || left.edge_state != 6U) return 14;

  const auto top = run(vectors[4]);
  if (!contains(top.trace, "style:04;query;deadline:2;refresh;"
      "move:1:0:00;wait;") || top.edge_state != 4U) return 15;

  const auto right = run(vectors[5]);
  if (!contains(right.trace, "style:02;query;deadline:2;refresh;"
      "move:3:2:00;wait;") || right.edge_state != 2U) return 16;

  const auto bottom = run(vectors[6]);
  if (!contains(bottom.trace, "style:08;query;deadline:2;refresh;"
      "move:2:3:00;wait;") || bottom.edge_state != 8U) return 17;

  const auto right_bottom = run(vectors[7]);
  if (!contains(right_bottom.trace, "style:09;query;deadline:2;refresh;"
      "move:3:3:00;wait;") || right_bottom.edge_state != 9U) return 18;

  const auto left_top = run(vectors[8]);
  if (!contains(left_top.trace, "style:05;query;deadline:2;refresh;"
      "move:0:0:00;wait;") || left_top.edge_state != 5U) return 19;

  const auto left_bottom = run(vectors[9]);
  if (!contains(left_bottom.trace, "style:07;query;deadline:2;refresh;"
      "move:0:2:00;wait;") || left_bottom.edge_state != 7U) return 20;

  const auto right_top = run(vectors[10]);
  if (!contains(right_top.trace, "style:03;query;deadline:2;refresh;"
      "move:3:1:00;wait;") || right_top.edge_state != 3U) return 21;

  const auto fast_left = run(vectors[11]);
  if (!contains(fast_left.trace, "style:06;query;deadline:2;refresh;"
      "move:2:10:00;wait;")) return 22;

  const auto right_cap = run(vectors[12]);
  if (!contains(right_cap.trace, "style:02;query;deadline:2;refresh;"
      "move:8:2:00;wait;")) return 23;

  const auto left_cap = run(vectors[13]);
  if (!contains(left_cap.trace, "style:06;query;deadline:2;refresh;"
      "move:0:2:00;wait;")) return 24;

  const auto bottom_cap = run(vectors[14]);
  if (!contains(bottom_cap.trace, "style:08;query;deadline:2;refresh;"
      "move:2:9:00;wait;")) return 25;

  const auto top_cap = run(vectors[15]);
  if (!contains(top_cap.trace, "style:04;query;deadline:2;refresh;"
      "move:2:0:00;wait;")) return 26;

  const auto no_edge = run(vectors[16]);
  if (!contains(no_edge.trace, "hit;active;style:00;query;") ||
      contains(no_edge.trace, "deadline:") || no_edge.value != 0 ||
      no_edge.edge_state != 0) return 27;
  return 0;
}
