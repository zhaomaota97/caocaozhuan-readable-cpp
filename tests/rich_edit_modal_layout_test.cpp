#include "support/rich_edit_modal_layout_fixture.hpp"

#include <iostream>
#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

std::size_t occurrences(const std::string& text, const std::string& part) {
  std::size_t count = 0;
  for (std::size_t position = 0;
       (position = text.find(part, position)) != std::string::npos;
       position += part.size()) {
    ++count;
  }
  return count;
}

}  // namespace

int main() {
  using namespace rich_edit_modal_layout_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/rich_edit_modal_layout.tsv");
  if (vectors.size() != 8U) return 10;

  const auto no_buttons = run(vectors[0]);
  if (!contains(no_buttons, "extent:00000000:20000001:49:00000001:")) return 20;
  if (!contains(no_buttons,
                "pos:10002000:00000000:0000000a:00000018:00000078:0000000c:0000000c")) {
    return 21;
  }
  if (!contains(no_buttons, "setstyle:10002000:fffffff0:50010004")) return 22;
  if (!contains(no_buttons,
                "pos:10001000:00000000:00000000:00000000:0000012c:00000064:0000000e")) {
    return 23;
  }
  if (contains(no_buttons, "text:10001000:")) return 24;
  if (!contains(no_buttons, "center:10001000:10006000")) return 25;

  const auto one_button = run(vectors[1]);
  if (!contains(one_button,
                "pos:10002000:00000000:00000014:00000012:000000a0:00000018")) {
    return 30;
  }
  if (!contains(one_button,
                "pos:10001000:00000000:00000000:00000000:00000154:00000064")) {
    return 31;
  }
  if (!contains(one_button,
                "pos:10003000:00000000:0000006e:00000096:00000000:00000000:0000000d")) {
    return 32;
  }
  if (!contains(one_button, "focus:10003000")) return 33;
  if (!contains(one_button, "text:10001000:;")) return 34;

  const auto unsorted = run(vectors[2]);
  const auto first = unsorted.find("pos:10004000:");
  const auto second = unsorted.find("pos:10005000:");
  const auto third = unsorted.find("pos:10003000:");
  if (first == std::string::npos || second == std::string::npos ||
      third == std::string::npos || !(first < second && second < third)) {
    return 40;
  }
  if (occurrences(unsorted, "focus:") != 1U) return 41;
  if (!contains(unsorted, "text:10001000:5469746c65")) return 42;

  const auto mixed = run(vectors[3]);
  if (occurrences(mixed, "focus:") != 1U) return 50;
  if (!contains(mixed, "focus:10004000")) return 51;
  if (contains(mixed, "pos:10003000:")) return 52;
  if (contains(mixed, "pos:10005000:")) return 53;

  const auto trailing = run(vectors[4]);
  if (occurrences(trailing, "extent:") != 2U) return 60;
  if (!contains(trailing, "extent:00000001:20000001:49:00000001:")) return 61;
  if (!contains(trailing, "pos:10002000:00000000:00000014:00000016:00000078:00000010")) {
    return 62;
  }

  const auto doubled = run(vectors[5]);
  if (occurrences(doubled, "extent:") != 3U) return 70;
  if (!contains(doubled, "extent:00000002:20000001:42:00000001:")) return 71;
  if (!contains(doubled, "pos:10002000:00000000:00000014:00000011:00000078:0000001a")) {
    return 72;
  }

  const auto shrunk = run(vectors[6]);
  if (!contains(shrunk,
                "pos:10002000:00000000:00000064:00000046:0000001e:0000000a:0000000c")) {
    return 80;
  }
  if (!contains(shrunk,
                "pos:10001000:00000000:00000000:00000000:0000014a:00000064:0000000e")) {
    return 81;
  }

  const auto two_buttons = run(vectors[7]);
  if (occurrences(two_buttons, "focus:") != 2U) return 90;
  if (!contains(two_buttons, "focus:10004000")) return 91;
  if (!contains(two_buttons, "focus:10003000")) return 92;
  return 0;
}
