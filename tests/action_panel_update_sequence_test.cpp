#include "support/action_panel_update_sequence_fixture.hpp"

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>

namespace {

using action_panel_update_sequence_test_support::hex16;
using action_panel_update_sequence_test_support::hex32;
using action_panel_update_sequence_test_support::hex8;
using action_panel_update_sequence_test_support::Vector;

std::string expected_output(const Vector& vector) {
  const auto mode = static_cast<std::uint8_t>(vector.mode);
  const auto unit = static_cast<std::uint8_t>(vector.unit_index);
  const auto selected = static_cast<std::uint8_t>(vector.selected_index);
  const auto coordinate = static_cast<std::uint16_t>(
      static_cast<std::uint16_t>(vector.coordinate_x) |
      static_cast<std::uint16_t>(vector.coordinate_y << 8U));
  std::string events;
  events += "configure:map:x=" + hex8(vector.coordinate_x) + ":y=" +
      hex8(vector.coordinate_y) + ";";
  events += "cursor:map:coordinate=" + hex8(vector.coordinate_x) +
      hex8(vector.coordinate_y) + ";";
  events += "mask:object:mask=00000004:result=" + hex32(vector.mask_result) +
      ";";
  if (vector.mask_result == 0U) events += "reset:object;";

  for (std::uint32_t iteration = 0; iteration < 2U; ++iteration) {
    if (mode == 0U && iteration == 1U) {
      events += "store:map:value=00000001;";
      events += "variant:object:call=0:result=" + hex8(vector.variant_result) +
          ";";
      if ((vector.variant_result & 0xFFU) != 0xFFU) {
        events += "variant:object:call=1:result=" +
            hex8(vector.variant_result) + ";";
        events += "display:map:coordinate=" + hex16(coordinate) + ":value=" +
            hex8(vector.variant_result) + ":selection=00000000;";
      }
    } else if (mode == 1U) {
      if (iteration == 0U) {
        events += "variant:object:call=0:result=" +
            hex8(vector.variant_result) + ";";
        if ((vector.variant_result & 0xFFU) != 0xFFU) {
          events += "variant:object:call=1:result=" +
              hex8(vector.variant_result) + ";";
          events += "display:map:coordinate=" + hex16(coordinate) + ":value=" +
              hex8(vector.variant_result) + ":selection=00000000;";
        }
      } else {
        events += "refresh-state:map;";
        events += "align:map:unit=" + hex32(vector.unit_index) +
            ":selection=00000000;";
        events += "select:map:unit=" + hex8(vector.unit_index) + ";";
        events += "render:unit:mode=01:unit=" +
            hex8(0x40U + vector.unit_index) + ":selected=ff;";
      }
    } else if (mode == 2U) {
      if (iteration == 0U) {
        events += "item:item:call=0:result=" + hex8(vector.item_result) + ";";
        if ((vector.item_result & 0xFFU) != 0xFFU) {
          events += "item:item:call=1:result=" + hex8(vector.item_result) + ";";
          events += "display:map:coordinate=" + hex16(coordinate) + ":value=" +
              hex8(vector.item_result) + ":selection=00000000;";
        }
      } else {
        events += "refresh-state:map;";
        events += "align:map:unit=" + hex32(vector.unit_index) +
            ":selection=00000000;";
        events += "select:map:unit=" + hex8(vector.unit_index) + ";";
        const auto selected_mode = static_cast<std::uint8_t>(
            selected >= 0x27U && selected <= 0x39U ? 3 : 2);
        events += "selected-mode:selected=" + hex8(vector.selected_index) +
            ":result=" + hex8(selected_mode) + ";";
        events += "render:unit:mode=" + hex8(selected_mode) + ":unit=" +
            hex8(0x40U + vector.unit_index) + ":selected=" + hex8(selected) +
            ";";
      }
    }
    events += "increment:record;refresh-region:map;";
    events += "cursor-code:result=" + hex32(vector.cursor_result) + ";";
    if (vector.cursor_result != 0U) break;
    events += "delay:iterations=00000004;";
  }

  events += "close:map;refresh-state:map;store:map:value=00000000;";
  events += "display:map:coordinate=" + hex16(coordinate) +
      ":value=ff:selection=00000000;";
  events += "refresh-region:map;";
  return "name=" + vector.name + " events=" + events;
}

}  // namespace

int main() {
  const auto vectors = action_panel_update_sequence_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_panel_update_sequence.tsv");
  if (vectors.size() != 10U) return 10;
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto expected = expected_output(vectors[index]);
    const auto actual = action_panel_update_sequence_test_support::run(
        vectors[index]);
    if (actual == expected) continue;
    std::cerr << "mismatch at row " << index + 2U << '\n';
    std::cerr << "expected: " << expected << '\n';
    std::cerr << "actual:   " << actual << '\n';
    return 12;
  }
  return 0;
}
