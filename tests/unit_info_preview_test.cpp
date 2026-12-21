#include "support/unit_info_preview_fixture.hpp"

#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

namespace {

using namespace unit_info_preview_test_support;

void check(bool condition, const std::string& message) {
  if (!condition) {
    std::cerr << message << '\n';
    std::exit(1);
  }
}

}  // namespace

int main() {
  const auto vectors =
      load_vectors(CAOCAO_SOURCE_DIR "/tests/vectors/unit_info_preview.tsv");
  check(vectors.size() == 8U, "unexpected unit-info vector count");

  std::vector<std::string> rows;
  rows.reserve(vectors.size());
  for (const auto& vector : vectors) rows.push_back(run(vector));

  check(rows[0].find(
            "g=1315/t=1315:/n/g=1314/t=1314:554e49543033/"
            "g=1318/a=1318") != std::string::npos,
        "unit refresh text or tracker order differs");
  check(rows[0].find(
            "K=00000008/d=1023:b7c0d3f9cfc2bdb5/"
            "V=00000007/i=1010:7:0/F=00000003/g=1317/"
            "t=1317:4e414d453033") != std::string::npos,
        "unit refresh field order differs");
  check(rows[0].find("R1=HITAREA.E5/R2=18:hit/R3/S=hit:0") !=
            std::string::npos,
        "hit-area preview ordering differs");
  check(rows[0].find("R1=EFFAREA.E5/R2=35:effect/R3/S=effect:0") !=
            std::string::npos,
        "effect-area preview ordering differs");

  check(rows[2].find("H=000000ff/R1=HITAREA.E5/R2=16:hit") !=
            std::string::npos,
        "hit-area fallback differs");
  check(rows[4].find("E=000000ff/R1=EFFAREA.E5/R2=1:effect") !=
            std::string::npos,
        "effect-area fallback differs");

  check(rows[5].find(
            "Q=1319/g=1319/W=1319:130:222:19:36:0000000c/g=1319/"
            "A=hit:1319/U=hit:0:0:17:34:0") !=
            std::string::npos,
        "even preview centering differs");
  check(rows[5].find(
            "Q=1320/g=1320/W=1320:413:615:53:70:0000000c/g=1320/"
            "A=effect:1320/U=effect:0:0:51:68:0/"
            "S=hit:5/S=effect:5") !=
            std::string::npos,
        "effect preview centering or show order differs");

  check(rows[7].find("W=1319:-2147483650:") == std::string::npos,
        "negative layout arithmetic was widened");
  return 0;
}
