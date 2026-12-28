#include <battle_action_order_assignment_fixture.hpp>

#include <iostream>
#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

}  // namespace

int main() {
  using namespace battle_action_order_assignment_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/battle_action_order_assignment.tsv");
  if (vectors.size() != 12U) return 1;

  const auto first_side = run(vectors[0]);
  if (!contains(first_side, "store:23:ff;") ||
      contains(first_side, "store:22:ff;")) return 2;

  const auto second_side = run(vectors[1]);
  if (!contains(second_side, "store:00:ff;") ||
      !contains(second_side, "store:22:ff;") ||
      contains(second_side, "store:23:ff;")) return 3;

  const auto disabled = run(vectors[2]);
  if (!contains(disabled, "cfg:00:01;") ||
      contains(disabled, "coord:00:")) return 4;

  const auto tile = run(vectors[3]);
  if (!contains(tile, "tile:04:") || !contains(tile, "store:04:00;")) return 5;

  const auto affordable = run(vectors[4]);
  if (!contains(affordable, "afford:10:01;") ||
      !contains(affordable, "store:10:00;")) return 6;

  const auto rejected = run(vectors[5]);
  if (!contains(rejected, "classify:11:05:09;") ||
      contains(rejected, "classify:11:05:09;order:11:")) return 7;

  const auto unaffordable = run(vectors[6]);
  if (!contains(unaffordable, "afford:10:00;") ||
      contains(unaffordable, "afford:10:00;order:10:")) return 8;

  const auto source = run(vectors[7]);
  if (!contains(source, "source:10:01;") || !contains(source, "store:10:00;")) {
    return 9;
  }

  const auto physical = run(vectors[8]);
  if (!contains(physical, "physical:11:01;") ||
      !contains(physical, "store:11:00;")) return 10;

  const auto fallback = run(vectors[9]);
  if (!contains(fallback, "order:16:ff;store:16:16;")) return 11;

  const auto priority = run(vectors[10]);
  if (!contains(priority, "store:04:00;") ||
      !contains(priority, "store:05:01;")) return 12;

  const auto cumulative = run(vectors[11]);
  if (!contains(cumulative, "store:23:00;") ||
      !contains(cumulative, "store:24:01;") ||
      !contains(cumulative, "store:25:02;")) return 13;

  for (const auto& vector : vectors) {
    const auto output = run(vector);
    if (!contains(output, "name=" + vector.name + " events=")) {
      std::cerr << vector.name << " malformed output\n";
      return 14;
    }
  }
  std::array<std::uint8_t, 0x24> record{};
  record[0x0BU] = 0xA5U;
  record[0x0EU] = 0x5AU;
  const auto& defaults =
      caocao::native::battle_action_order_assignment_default_dependencies();
  if (defaults.action_order(record.data(), nullptr) != 0xA5U) return 14;
  defaults.store_action_order(record.data(), nullptr, 0x3CU);
  if (record[0x0BU] != 0x3CU || record[0x0EU] != 0x5AU) return 15;
  return 0;
}
