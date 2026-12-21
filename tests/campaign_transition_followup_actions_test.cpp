#include "support/campaign_transition_followup_actions_fixture.hpp"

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
  using namespace campaign_transition_followup_actions_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/campaign_transition_followup_actions.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(), [name](const auto& v) {
        return v.name == name;
      });
    };

    const auto none = run(*find("flag-zero"));
    if (!has(none, "trace=r=004b5df0:0048dd40:0000009d;")) return 10;

    const auto first = run(*find("case-one-success"));
    if (!has(first, "q=0048d9e0;r=004b5df0:0048da00:00000000;") ||
        !has(first, "e=004b5df0:0000009d:00000005:") ||
        !has(first, "a=004b69b0:00000027:00000001;") ||
        !has(first, "d=004b1b18:0000000a;w;") ||
        !has(first, "g=004a1b68:01:00000001;") ||
        !has(first, "l5=004a1b68;c5=004b2cbc:000001f4;") ||
        !has(first, "l2=004a1b68;c2=004b2cbc:000000a0;") ||
        !has(first, "e=004b5df0:00000000:00000000:00000001:00000001;") ||
        !has(first, "r=004b5df0:0048dd40:0000009d;")) return 11;

    const auto first_fail = run(*find("case-one-failure"));
    if (!has(first_fail, "r=004b5df0:0048da34:00000000;") ||
        !has(first_fail, "v=004b0770:000007d0;") ||
        !has(first_fail, "t=00000002:0048da88;") ||
        has(first_fail, ";g=") || has(first_fail, ";c5=")) return 12;

    const auto second = run(*find("case-two-success"));
    if (!has(second, "g=004a1b68:02:00000001;") ||
        !has(second, "r=004b5df0:0048db44:00000000;")) return 13;

    const auto third = run(*find("case-three-zero"));
    if (!has(third, "g=004a1b68:06:00000001;")) return 14;

    const auto third_one = run(*find("case-three-one"));
    if (!has(third_one, "g=004a1b68:03:00000001;")) return 15;

    const auto third_two = run(*find("case-three-failure"));
    if (!has(third_two, "v=004b0770:00002710;") ||
        !has(third_two, "t=00000002:0048dd2c;") || has(third_two, ";g=")) {
      return 16;
    }

    const auto third_other = run(*find("case-three-other"));
    if (count(third_other, "r=") != 4U || !has(third_other, ";q=") ||
        has(third_other, ";g=") || has(third_other, ";v=")) return 17;

    const auto table_fail = run(*find("table-failure"));
    if (!has(table_fail, "s=004b5df0:0000009d:0000ffff:00:00000000:00000001:00000001;") ||
        !has(table_fail, "s=004b5df0:0000009d:0000ffff:02:00000000:00000001:00000001;") ||
        !has(table_fail, "v=004b0770:00007530;") ||
        !has(table_fail, "t=00000002:0048df34;") || has(table_fail, ";b=")) {
      return 18;
    }

    const auto empty = run(*find("table-empty"));
    if (count(empty, "b=") != 0x68U || has(empty, ";i=") ||
        !has(empty, "a=004b69b0:0000000e:00000001;") ||
        !has(empty, "t=00000002:0048decc;")) return 19;

    const auto hits = run(*find("table-hits"));
    if (count(hits, "b=") != 0x68U || count(hits, "n=") != 3U ||
        !has(hits, "i=004b0770:00:ff:00;") ||
        !has(hits, "i=004b0770:05:03:00;") ||
        !has(hits, "i=004b0770:67:03:00;")) return 20;
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
