#include "support/rich_edit_mode_switch_fixture.hpp"

#include <cstdint>
#include <iostream>
#include <string>

namespace {

using rich_edit_mode_switch_test_support::hex32;

void append_switch_events(
    std::string& events,
    const rich_edit_mode_switch_test_support::Vector& vector) {
  std::uint32_t hidden = 0;
  std::uint32_t shown = 0;
  bool visible = false;
  if (vector.mode == 0U) {
    hidden = vector.second_editor;
    shown = vector.first_editor;
    visible = vector.visible_second != 0U;
  } else if (vector.mode == 1U) {
    hidden = vector.first_editor;
    shown = vector.second_editor;
    visible = vector.visible_first != 0U;
  } else {
    return;
  }
  events += "visible:window=" + hex32(hidden) + ";";
  if (visible) events += "bold;";
  events += "show:window=" + hex32(hidden) + ":command=00000000;show:window=" +
      hex32(shown) + ":command=00000005;";
}

std::string expected_output(
    const rich_edit_mode_switch_test_support::Vector& vector) {
  std::string events;
  std::uint32_t result = 0;
  const auto editor_event = [&](std::uint32_t index, std::uint32_t returned) {
    events += "editor:index=" + hex32(index) + ":object=" +
        hex32(vector.receiver) + ":window=" + hex32(vector.window) +
        ":message=" + hex32(vector.message) + ":wparam=" +
        hex32(vector.wparam) + ":lparam=" + hex32(vector.notify_window) +
        ";";
    return returned;
  };
  if (vector.operation == 0x0046EDBAU) {
    append_switch_events(events, vector);
  } else {
    if (editor_event(1, vector.nested1_result) != 0U) {
      result = 1;
    } else if (editor_event(2, vector.nested2_result) != 0U) {
      result = 1;
    } else {
      if (vector.message == 0x4eU &&
          vector.notify_code == 0xfffffdd9U) {
        events += "send:window=" + hex32(vector.notify_window) +
            ":message=0000130b:wparam=00000000:lparam=00000000;";
        auto switch_vector = vector;
        switch_vector.mode = vector.send_result & 0xffU;
        append_switch_events(events, switch_vector);
      }
      events += "outer:object=" + hex32(vector.receiver) + ":message=" +
          hex32(vector.message) + ":wparam=" + hex32(vector.wparam) +
          ":lparam=" + hex32(vector.notify_window) + ";";
      result = vector.outer_result;
    }
  }
  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + events;
}

}  // namespace

int main() {
  using namespace rich_edit_mode_switch_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/rich_edit_mode_switch.tsv");
  if (vectors.size() != 11U) return 10;
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto expected = expected_output(vectors[index]);
    const auto actual = run(vectors[index]);
    if (actual == expected) continue;
    std::cerr << "mismatch at row " << index + 2U << '\n';
    std::cerr << "expected: " << expected << '\n';
    std::cerr << "actual:   " << actual << '\n';
    return 12;
  }
  return 0;
}
