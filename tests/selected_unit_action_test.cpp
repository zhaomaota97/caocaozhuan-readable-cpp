#include <selected_unit_action_fixture.hpp>

#include <iostream>
#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

}  // namespace

int main() {
  const auto vectors = selected_unit_action_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/selected_unit_action.tsv");
  if (vectors.size() != 8U) return 1;

  const auto rejected = selected_unit_action_test_support::run(vectors[0]);
  if (!contains(rejected, "visible:00;") ||
      !contains(rejected, "target:00000000;") ||
      !contains(rejected, "result=00000000") ||
      contains(rejected, "initialize-map;")) return 2;

  const auto cancelled = selected_unit_action_test_support::run(vectors[1]);
  if (!contains(cancelled, "select-identity:00000011;") ||
      !contains(cancelled, "input:ff;") ||
      !contains(cancelled, "clear:04;") ||
      !contains(cancelled, "dispatch:0504:00000000:00000000;") ||
      !contains(cancelled, "image:00000001;") ||
      !contains(cancelled, "result=00000000")) return 3;

  const auto complete = selected_unit_action_test_support::run(vectors[2]);
  if (!contains(complete, "mask:02:02:00000001;") ||
      contains(complete, "input:") || contains(complete, "clear:04;") ||
      contains(complete, "image:")) return 4;

  const auto source_scan =
      selected_unit_action_test_support::run(vectors[3]);
  if (!contains(source_scan, "marker:00000005:05:01;") ||
      !contains(source_scan, "limit:00000012:01;") ||
      !contains(source_scan, "action-available:004b5e98:00000001;") ||
      !contains(source_scan, "loyalty-ready:004b5e98:00000001;") ||
      !contains(source_scan, "command-ready:004b5e98:00000001;") ||
      !contains(source_scan, "complete:06;") ||
      !contains(source_scan, "flags=06") ||
      !contains(source_scan, "result=00000001")) return 5;

  const auto neighbor_scan =
      selected_unit_action_test_support::run(vectors[4]);
  if (!contains(neighbor_scan, "neighbor:0505:00;") ||
      !contains(neighbor_scan, "occupant:0505:07;") ||
      !contains(neighbor_scan, "marker-present:33:01;") ||
      !contains(neighbor_scan, "marker:00000003:21:01;") ||
      !contains(neighbor_scan, "result=00000001")) return 6;

  const auto special = selected_unit_action_test_support::run(vectors[5]);
  if (!contains(special, "special;") || !contains(special, "image:00000000;") ||
      !contains(special, "coords=0504") || !contains(special, "facing=03")) return 7;

  const auto field = selected_unit_action_test_support::run(vectors[6]);
  if (!contains(field, "field;") || !contains(field, "clear:04;")) return 8;

  const auto text = selected_unit_action_test_support::run(vectors[7]);
  if (!contains(text, "text;") || !contains(text, "image:00000001;")) return 9;

  for (const auto& vector : vectors) {
    const auto output = selected_unit_action_test_support::run(vector);
    if (!contains(output, "name=" + vector.name + " result=")) {
      std::cerr << vector.name << " malformed output\n" << output << '\n';
      return 10;
    }
  }
  return 0;
}
