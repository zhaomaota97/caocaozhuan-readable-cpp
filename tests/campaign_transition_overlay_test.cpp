#include "support/campaign_transition_overlay_fixture.hpp"

#include <algorithm>
#include <exception>
#include <string>

namespace {

bool has(const std::string& text, const char* fragment) {
  return text.find(fragment) != std::string::npos;
}

std::size_t count(const std::string& text, const char* fragment) {
  std::size_t total = 0U;
  std::size_t offset = 0U;
  while ((offset = text.find(fragment, offset)) != std::string::npos) {
    ++total;
    offset += std::char_traits<char>::length(fragment);
  }
  return total;
}

}  // namespace

int main() {
  using namespace campaign_transition_overlay_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/campaign_transition_overlay.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(), [name](const auto& v) {
        return v.name == name;
      });
    };

    const auto full = run(*find("full-one-reward"));
    if (!has(full, "checkerboard=0000001f;") ||
        !has(full, "refresh=00000000:00000000:00000001:00000002;") ||
        !has(full, "refresh=0000000d:00000000:00000001:00000002;") ||
        !has(full, "forward=004b69b8:00000009;") ||
        !has(full, "d7f7d5bdbde1caf8") ||
        !has(full, "format=b3eabdf0202020253575:00000001;") ||
        !has(full, "item=71000000:00000000:000000c0:00000280:000001e0:00000030:00000007:000000ff:00000009;") ||
        count(full, "refresh=") != 16U ||
        count(full, "deadline=") != 2U || count(full, "delay=") != 1U) {
      return 10;
    }

    const auto alternate = run(*find("alternate-threshold-high"));
    if (!has(alternate, "c8abb3ccd7f7d5bdbde1caf8") ||
        !has(alternate, "b9a7bad8c4facab5cfd6cdb3d2bbb4f3d2b5") ||
        has(alternate, "format=") || has(alternate, "item=") ||
        !has(alternate, "deadline=0000000a;")) {
      return 11;
    }

    const auto low = run(*find("full-width-threshold-2cf"));
    const auto high = run(*find("full-width-threshold-2d0"));
    if (!has(low, ":00000030:00000002:00000018:") ||
        !has(high, ":00000040:00000002:00000018:") ||
        !has(low, "draw=00000000:00000010:00000280:000001e0:00000018:00000030:")) {
      return 12;
    }

    const auto wide = run(*find("full-width-threshold-3c0"));
    if (!has(wide, ":00000040:00000002:00000018:")) return 13;

    const auto odd = run(*find("full-odd-five"));
    if (!has(odd, "refresh=00000002:00000000:00000001:00000003;") ||
        count(odd, "pump;") != 8U) {
      return 14;
    }

    const auto even = run(*find("full-even-six"));
    if (count(even, "refresh=") != 8U || count(even, "pump;") != 8U) {
      return 15;
    }

    const auto zero_columns = run(*find("full-zero-columns"));
    const auto zero_rows = run(*find("full-zero-rows"));
    if (!has(zero_columns, "checkerboard=0000001f;") ||
        count(zero_columns, "refresh=") != 2U ||
        !has(zero_rows, "refresh=00000000:00000000:00000001:00000000;")) {
      return 16;
    }

    const auto negative = run(*find("full-negative-one-column"));
    if (!has(negative, "refresh=00000000:00000000:00000001:00000002;") ||
        !has(negative, "refresh=000000fd:00000000:00000001:00000002;") ||
        !has(negative, "refresh=0000007f:00000000:00000001:00000002;")) {
      return 17;
    }

    const auto wrapped = run(*find("alternate-wrapped-top"));
    if (!has(wrapped,
             "offset=80000000:800000f0:7fffffff:7fffffff:00000040:00000002:000000ad:")) {
      return 18;
    }

    const auto begin = run_begin(*find("full-one-reward"));
    if (!has(begin, "checkerboard=0000001f;") ||
        !has(begin, "bfaacabcd7f7d5bd") ||
        count(begin, "retain;") != 1U || count(begin, "release;") != 1U ||
        count(begin, "deadline=00000014;") != 1U ||
        !has(begin, "refresh=00000000:00000000:0000000e:00000001;") ||
        !has(begin, "refresh=00000000:00000001:0000000e:00000001;") ||
        has(begin, "forward=") || has(begin, "item=") ||
        has(begin, "format=") || has(begin, "delay=")) {
      return 19;
    }

    const auto begin_odd = run_begin(*find("full-odd-five"));
    const auto begin_zero = run_begin(*find("full-zero-columns"));
    if (!has(begin_odd, "refresh=00000002:00000000:00000001:00000003;") ||
        count(begin_zero, "refresh=") != 2U) {
      return 20;
    }

    const auto victory = run_victory(*find("victory-short-line"));
    if (!has(victory, "checkerboard=0000001f;") ||
        !has(victory, "caa4c0fbccf5bcfe") ||
        !has(victory, ":00000020:00000002:0000002a:") ||
        !has(victory, "2020d5bdc0fbc1f5") ||
        !has(victory, "format=cfded6c6bbd8bacfcafd253375:00000001;") ||
        count(victory, "retain;") != 3U || count(victory, "release;") != 3U ||
        count(victory, "deadline=00000014;") != 3U ||
        count(victory, "delay=00000014;") != 1U ||
        count(victory, "refresh=") != 4U ||
        has(victory, "forward=") || has(victory, "item=")) {
      return 21;
    }

    const auto breaks = run_victory(*find("victory-line-breaks"));
    const auto embedded = run_victory(*find("victory-embedded-null"));
    const auto turn_max = run_victory(*find("victory-turn-max"));
    if (count(breaks, "retain;") != 5U ||
        !has(breaks, "20204142") || !has(breaks, "20204344") ||
        !has(breaks, "202045") || count(embedded, "retain;") != 3U ||
        !has(embedded, "2020414243") ||
        !has(turn_max, "cfded6c6bbd8bacfcafd323535")) {
      return 22;
    }
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
