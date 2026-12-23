#include "support/side_unit_damage_fixture.hpp"

#include <iostream>

int main() {
  using namespace side_unit_damage_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/side_unit_damage.tsv");
  if (vectors.size() != 10U) return 10;
  for (const auto& vector : vectors) {
    const auto actual = run(vector);
    if (actual.rfind(vector.name + '|', 0U) != 0U) return 11;
  }

  const auto none = run(vectors[0]);
  if (none.find("scratch;") == std::string::npos ||
      none.find("bits=") == std::string::npos ||
      none.find("card=") != std::string::npos) return 12;

  const auto friendly = run(vectors[2]);
  if (friendly.find("card=00000022:000000ff:00000031:00000000:") ==
          std::string::npos ||
      friendly.find("cap=+000004c8:00000001;") == std::string::npos) return 13;

  const auto enemy = run(vectors[4]);
  if (enemy.find("card=00000072:000000ff:0000000a:00000000:") ==
          std::string::npos) return 14;

  const auto underflow = run(vectors[9]);
  if (underflow.find("card=00000030:000000ff:ffffffff:") ==
          std::string::npos ||
      underflow.find("cap=+000006c0:00000001;") == std::string::npos ||
      underflow.find("select=00000009;") == std::string::npos) return 15;
  return 0;
}
