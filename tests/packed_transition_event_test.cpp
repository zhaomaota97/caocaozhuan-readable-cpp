#include "support/packed_transition_event_fixture.hpp"

#include <iostream>
#include <string>

namespace {

int failures = 0;

void check(bool condition, const std::string& message) {
  if (condition) return;
  std::cerr << "FAILED: " << message << '\n';
  failures += 1;
}

}  // namespace

int main() {
  using namespace packed_transition_event_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/packed_transition_event.tsv");
  check(vectors.size() == 12U, "expected twelve transition-event vectors");
  if (vectors.size() != 12U) return 1;

  const auto reject_action = run(vectors[0]);
  check(reject_action.find("result=00000005 events=select=1:00000002:"
                           "00008000;") != std::string::npos,
        "selector two 0x8000 rejects after the first read");

  const auto reject_event = run(vectors[1]);
  check(reject_event.find("select=1:00000046:00008000;") !=
            std::string::npos && reject_event.find("event=") == std::string::npos,
        "selector 0x46 0x8000 rejects before later reads");

  const auto shortcut = run(vectors[4]);
  check(shortcut.find("result=00000001") != std::string::npos &&
        shortcut.find("select=1:00000026:") != std::string::npos &&
        shortcut.find("event=") == std::string::npos,
        "selector 0x46 0xFFFF still reads both 0x26 values and skips events");

  const auto normal = run(vectors[5]);
  check(normal.find("event=1:00000001:00000002:00000000:00000000;") !=
            std::string::npos,
        "normal fields dispatch action, event and both false flags");

  const auto truncation = run(vectors[6]);
  check(truncation.find("event=1:00000005:000000ab:00000001:00000000;") !=
            std::string::npos,
        "action uses low word, event uses low byte and flags compare low word");

  const auto normalized = run(vectors[7]);
  check(normalized.find("event=1:00000001:0000ff01:00000001:00000001;") !=
            std::string::npos,
        "both 0xFFFF flags normalize and finish high byte remains in EAX");

  const auto not_sentinel = run(vectors[9]);
  check(not_sentinel.find("result=00000001") != std::string::npos &&
        not_sentinel.find("event=1:00008001:00008001:00000000:00000000;") !=
            std::string::npos,
        "0x8001 is not a sentinel and its high byte remains in EAX");

  if (failures != 0) return 1;
  std::cout << "packed transition event tests passed\n";
  return 0;
}
