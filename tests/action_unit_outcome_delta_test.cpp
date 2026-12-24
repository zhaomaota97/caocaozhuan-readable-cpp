#include <action_unit_outcome_delta_fixture.hpp>

#include <iostream>
#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

}  // namespace

int main() {
  const auto vectors =
      action_unit_outcome_delta_test_support::load_vectors(
          CAOCAO_SOURCE_DIR "/tests/vectors/action_unit_outcome_delta.tsv");
  if (vectors.size() != 18U) return 1;

  const auto non_class = action_unit_outcome_delta_test_support::run(vectors[0]);
  if (!contains(non_class, "class:action:01;") ||
      contains(non_class, "code:") || contains(non_class, "set:")) return 2;

  const auto inactive = action_unit_outcome_delta_test_support::run(vectors[1]);
  if (!contains(inactive, "marker:12:00000000:") ||
      !contains(inactive, "marker:13:00000000:") ||
      !contains(inactive, "active:") || contains(inactive, "marker:15:") ||
      contains(inactive, "card:") || contains(inactive, "map:")) return 3;

  const auto marker_outside = action_unit_outcome_delta_test_support::run(vectors[2]);
  if (!contains(marker_outside, "code:08:09:17;") ||
      !contains(marker_outside, "range:08:09:00000000;") ||
      !contains(marker_outside, "card:07:ff:ffffffce:00000000:") ||
      !contains(marker_outside, "field10=00000032")) return 4;

  const auto weighted = action_unit_outcome_delta_test_support::run(vectors[3]);
  if (!contains(weighted, "weight:12:00000019;") ||
      !contains(weighted, "card:07:ff:ffffffe7:00000000:") ||
      !contains(weighted, "field10=00000019")) return 5;

  const auto marker_attack = action_unit_outcome_delta_test_support::run(vectors[4]);
  if (!contains(marker_attack, "marker:12:00000001:") ||
      !contains(marker_attack, "card:07:ff:ffffffd3:00000000:") ||
      !contains(marker_attack, "field10=0000002d")) return 6;

  const auto attack_clamp = action_unit_outcome_delta_test_support::run(vectors[5]);
  if (!contains(attack_clamp, "card:07:ff:fffffff6:00000000:") ||
      !contains(attack_clamp, "field10=00000064")) return 7;

  const auto marker_clamp = action_unit_outcome_delta_test_support::run(vectors[6]);
  if (!contains(marker_clamp, "card:07:ff:fffffffb:00000000:") ||
      !contains(marker_clamp, "field10=00000064")) return 8;

  const auto movement = action_unit_outcome_delta_test_support::run(vectors[7]);
  if (!contains(movement, "score250:action:00000014;") ||
      !contains(movement, "card:07:ff:00000000:fffffff9:") ||
      !contains(movement, "field14=00000011")) return 9;

  const auto movement_clamp = action_unit_outcome_delta_test_support::run(vectors[8]);
  if (!contains(movement_clamp, "card:07:ff:00000000:fffffffe:") ||
      !contains(movement_clamp, "field14=00000014")) return 10;

  const auto actives = action_unit_outcome_delta_test_support::run(vectors[9]);
  if (!contains(actives, "marker:15:00000001:") ||
      !contains(actives, "marker:16:00000001:") ||
      !contains(actives, "marker:17:00000001:") ||
      !contains(actives, "card:07:ff:00000000:00000000:00000006:00000008:0000000a:00000001;") ||
      !contains(actives, "set:00000033:00000001:action;") ||
      !contains(actives, "secondary:00000000:00000008:") ||
      !contains(actives, "secondary:00000001:0000000a:")) return 11;

  const auto inactive_markers = action_unit_outcome_delta_test_support::run(vectors[13]);
  if (contains(inactive_markers, "marker:15:") ||
      contains(inactive_markers, "floor:") || contains(inactive_markers, "card:")) {
    return 12;
  }

  const auto zero_floor = action_unit_outcome_delta_test_support::run(vectors[14]);
  if (!contains(zero_floor, "floor:action:00;") ||
      contains(zero_floor, "card:") ||
      !contains(zero_floor, "secondary:00000000:00000000:")) return 13;

  const auto combined = action_unit_outcome_delta_test_support::run(vectors[15]);
  if (!contains(combined, "card:2a:ff:ffffff8c:fffffffb:00000001:00000001:00000001:00000001;") ||
      !contains(combined, "field10=00000092") ||
      !contains(combined, "field14=00000025") ||
      !contains(combined, "set:00000032:00000001:action;")) return 14;

  for (const auto& vector : vectors) {
    const auto output = action_unit_outcome_delta_test_support::run(vector);
    const auto expected_field_10 = action_unit_outcome_delta_test_support::hex32(
        vector.field_10 + vector.attack_delta);
    const auto expected_field_14 = action_unit_outcome_delta_test_support::hex32(
        vector.field_14 + vector.movement_delta);
    if (!contains(output, "name=" + vector.name + " field10=" +
                         expected_field_10 + " field14=" +
                         expected_field_14)) {
      std::cerr << vector.name << " unexpected fields\n" << output << '\n';
      return 15;
    }
    if ((vector.expected_card != 0U) != contains(output, "card:")) {
      std::cerr << vector.name << " unexpected card state\n" << output << '\n';
      return 16;
    }
  }
  return 0;
}
