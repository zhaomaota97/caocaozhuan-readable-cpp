#include "support/map_reachable_area_fixture.hpp"

#include <algorithm>
#include <exception>

namespace {

bool has(const std::string& text, const char* fragment) {
  return text.find(fragment) != std::string::npos;
}

std::size_t count(const std::string& text, const char* fragment) {
  std::size_t total = 0;
  std::size_t position = 0;
  while ((position = text.find(fragment, position)) != std::string::npos) {
    ++total;
    position += std::char_traits<char>::length(fragment);
  }
  return total;
}

}  // namespace

int main() {
  using namespace map_reachable_area_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/map_reachable_area.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(),
                          [name](const auto& vector) {
                            return vector.name == name;
                          });
    };

    const auto none = find("no-configured-units");
    if (none == vectors.end() || run(*none) !=
        "name=no-configured-units trace=select=00000003;mode=00000007;"
        "configure=00000004:0000001f:00000000;select=00000000;") {
      return 10;
    }

    const auto group_zero = find("group-zero-plain");
    if (group_zero == vectors.end()) return 11;
    const auto group_zero_row = run(*group_zero);
    if (!has(group_zero_row,
             "configure=00000004:0000002a:00000000;"
             "rectangle=00000000:00000000:00000004:00000004:00000000;") ||
        has(group_zero_row, "0000002e")) {
      return 12;
    }

    const auto mask_two = find("group-zero-mask-two");
    if (mask_two == vectors.end() || has(run(*mask_two), "0000002e")) {
      return 13;
    }
    const auto mask_four = find("group-zero-mask-four");
    if (mask_four == vectors.end() || has(run(*mask_four), "0000002e")) {
      return 14;
    }

    const auto overlay = find("group-zero-overlay");
    if (overlay == vectors.end()) return 15;
    const auto overlay_row = run(*overlay);
    if (!has(overlay_row,
             "rectangle=00000006:0000000c:0000000a:00000010:00000000;"
             "configure=00000004:0000002e:00000000;"
             "rectangle=00000007:0000000d:00000009:0000000f:00000000;")) {
      return 16;
    }

    const auto group_one = find("group-one-and-two");
    if (group_one == vectors.end()) return 17;
    const auto group_one_row = run(*group_one);
    if (!has(group_one_row, "configure=00000004:000000ad:00000000;") ||
        !has(group_one_row, "configure=00000004:000000ac:00000000;") ||
        has(group_one_row, "0000002e")) {
      return 18;
    }

    const auto overflow = find("group-four-becomes-zero");
    if (overflow == vectors.end()) return 19;
    const auto overflow_row = run(*overflow);
    if (!has(overflow_row, "configure=00000004:0000002a:00000000;") ||
        !has(overflow_row, "configure=00000004:0000002e:00000000;")) {
      return 20;
    }

    const auto mixed = find("mixed-and-last-record");
    if (mixed == vectors.end()) return 21;
    const auto mixed_row = run(*mixed);
    if (count(mixed_row, "rectangle=") != 7U ||
        !has(mixed_row,
             "rectangle=00000041:00000048:00000045:0000004c:00000000;")) {
      return 22;
    }

    const auto filtered = find("filtered-types-with-last-record");
    if (filtered == vectors.end()) return 23;
    const auto filtered_row = run(*filtered);
    if (count(filtered_row, "rectangle=") != 1U ||
        !has(filtered_row, "configure=00000004:000000ac:00000000;")) {
      return 24;
    }
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
