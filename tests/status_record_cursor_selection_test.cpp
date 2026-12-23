#include "support/status_record_cursor_selection_fixture.hpp"

#include <iostream>
#include <string>

int main() {
  using namespace status_record_cursor_selection_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR
      "/tests/vectors/status_record_cursor_selection.tsv");
  if (vectors.size() != 14U) {
    std::cerr << "unexpected vector count: " << vectors.size() << '\n';
    return 10;
  }

  const auto gated = run(vectors[0]);
  if (gated.find("time;cursor-x;cursor-y;gate;state=") ==
          std::string::npos ||
      gated.find("record=") != std::string::npos) return 11;

  const auto empty = run(vectors[1]);
  if (empty.find("gate;state=") == std::string::npos ||
      empty.find("record=") != std::string::npos) return 12;

  const auto reverse = run(vectors[2]);
  if (reverse.find("gate;flag=0003:8003;"
                   "status=0003:1007;classify=1007:1000;coordinates=0003:"
                   "0050:0060;status=0003:1007;lookup=1007:0042;"
                   "release=1007:00abcdef;") == std::string::npos ||
      reverse.find("state=0000002c:00abcdef:0042;") ==
          std::string::npos) return 13;

  const auto skipped = run(vectors[3]);
  if (skipped.find("status=0003:3001;classify=3001:3000;flag=0002:") ==
          std::string::npos ||
      skipped.find("lookup=2004:0001;") == std::string::npos) return 14;

  const auto sentinel_pair = run(vectors[4]);
  if (sentinel_pair.find("coordinates=0002:ffff:ffff;flag=0001:") ==
          std::string::npos) return 15;

  const auto sentinel_one = run(vectors[5]);
  if (sentinel_one.find("coordinates=0002:ffff:0000;status=0002:1006;") ==
          std::string::npos) return 16;

  const auto wrapped = run(vectors[6]);
  if (wrapped.find("coordinates=0002:fff0:fff0;status=0002:1001;"
                   "lookup=1001:0002;") == std::string::npos) return 17;

  const auto inclusive = run(vectors[7]);
  if (inclusive.find("coordinates=0002:0010:0020;status=0002:1002;") ==
      std::string::npos) return 18;

  const auto outside = run(vectors[8]);
  if (outside.find("coordinates=0002:00ff:00ff;flag=0001:") ==
      std::string::npos) return 19;

  const auto missing = run(vectors[9]);
  if (missing.find("lookup=1009:ffff;state=") == std::string::npos ||
      missing.find("release=") != std::string::npos ||
      missing.find(":00000000:ffff;") == std::string::npos) return 20;

  const auto no_scan = run(vectors[10]);
  if (no_scan.find("coordinates=0001:0010:0020;state=") ==
          std::string::npos ||
      no_scan.find("lookup=") != std::string::npos) return 21;

  const auto one = run(vectors[11]);
  if (one.find("gate;flag=0001:") == std::string::npos) return 22;

  const auto left = run(vectors[12]);
  if (left.find("coordinates=0001:0010:0020;state=") ==
          std::string::npos ||
      left.find("lookup=") != std::string::npos) return 23;

  const auto bottom = run(vectors[13]);
  if (bottom.find("coordinates=0001:0010:0020;state=") ==
          std::string::npos ||
      bottom.find("lookup=") != std::string::npos) return 24;
  return 0;
}
