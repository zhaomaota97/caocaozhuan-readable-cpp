#include <battle_unit_record_build_fixture.hpp>

#include <iostream>
#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

}  // namespace

int main() {
  const auto vectors = battle_unit_record_build_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/battle_unit_record_build.tsv");
  if (vectors.size() != 3U) return 1;

  const auto empty = battle_unit_record_build_test_support::run(vectors[0]);
  if (!contains(empty, "extent:00001000;") ||
      !contains(empty, "resource:00000000:00001000;") ||
      contains(empty, "init:")) return 2;

  const auto ordinary = battle_unit_record_build_test_support::run(vectors[1]);
  if (!contains(ordinary, "init:00000000:00000011:00000000:0102;") ||
      contains(ordinary, "commit:")) return 3;

  const auto mixed = battle_unit_record_build_test_support::run(vectors[2]);
  if (!contains(mixed, "init:00000000:00000011:00000000:0102;") ||
      !contains(mixed, "init:0000021c:00000022:00000002:0304;") ||
      !contains(mixed, "commit:004b5df0:00000022:0c:0000000e:0e:00;") ||
      !contains(mixed, "init:000004ec:00000033:00000001:0708;") ||
      !contains(mixed, "growth:000004ec:09:0a;") ||
      !contains(mixed, "request:000004ec:01:0000000d:0e;") ||
      !contains(mixed, "cap500:000004ec:00000111;") ||
      !contains(mixed, "cap250:000004ec:00000222;") ||
      !contains(mixed, "init:00000240:00000044:00000002:090a;") ||
      !contains(mixed, "init:00000510:00000055:00000005:0b0c;") ||
      !contains(mixed, "init:00000264:00000066:00000002:0d0e;") ||
      !contains(mixed, "init:00000024:00000077:00000000:0f10;")) return 4;

  for (const auto& vector : vectors) {
    const auto output = battle_unit_record_build_test_support::run(vector);
    if (!contains(output, "name=" + vector.name + " events=")) {
      std::cerr << vector.name << " malformed output\n";
      return 5;
    }
  }
  return 0;
}
