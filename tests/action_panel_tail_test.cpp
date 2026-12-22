#include "support/action_panel_tail_fixture.hpp"

#include <iostream>
#include <string>
#include <vector>

int main() {
  using namespace action_panel_tail_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_panel_tail.tsv");
  if (vectors.size() != 8U) {
    std::cerr << "unexpected vector count\n";
    return 1;
  }
  const std::vector<std::string> expected = {
      "name=gate-two-reset byte1=05 gate=00000000 selected=a5 events=",
      "name=gate-one-action-reject byte1=06 gate=00000000 selected=a5 "
      "events=class:00000008;marker:28:00;",
      "name=gate-one-field-reject byte1=07 gate=00000001 selected=05 "
      "events=class:00000009;marker:28:01;coordinates;copy:56:34;variant;"
      "field:00000000;",
      "name=gate-one-bit-reject byte1=08 gate=00000001 selected=06 "
      "events=class:0000000a;marker:28:01;coordinates;copy:67:45;variant;"
      "field:00000001;bits:00000008:01;",
      "name=gate-one-target-reject byte1=09 gate=00000001 selected=07 "
      "events=class:0000000b;marker:28:01;coordinates;copy:78:56;variant;"
      "field:00000001;bits:00000008:00;marker:2c:01;",
      "name=gate-one-range-reject byte1=0a gate=00000001 selected=08 "
      "events=class:0000000c;marker:28:01;coordinates;copy:89:67;variant;"
      "field:00000001;bits:00000008:00;marker:2c:00;"
      "range:89:67:0000005a:00:00:0b;",
      "name=gate-one-success byte1=0b gate=00000002 selected=09 "
      "events=class:0000000d;marker:28:01;coordinates;copy:9a:78;variant;"
      "field:00000001;bits:00000008:00;marker:2c:00;"
      "range:9a:78:0000005a:00:00:09;select:0b:09;run:0b:09;",
      "name=gate-zero-success byte1=0c gate=00000001 selected=0a "
      "events=coordinates;copy:ab:89;variant;field:00000001;"
      "bits:00000008:00;marker:2c:00;"
      "range:ab:89:0000005a:00:00:0a;select:0c:0a;run:0c:0a;",
  };
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto actual = run_vector(vectors[index]);
    if (actual != expected[index]) {
      std::cerr << actual << "\nexpected:\n" << expected[index] << '\n';
      return 1;
    }
  }
  return 0;
}
