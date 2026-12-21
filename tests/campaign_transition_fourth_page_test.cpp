#include "support/campaign_transition_fourth_page_fixture.hpp"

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
  using namespace campaign_transition_fourth_page_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/campaign_transition_fourth_page.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(), [name](const auto& v) {
        return v.name == name;
      });
    };

    const auto origin = run(*find("origin"));
    if (!has(origin, "pair;mark=00001200;event=004b5df0:0000009d:00000000:00000001:00000001;restore=004b5df0:0048d4a8:0000009d;") ||
        !has(origin, "select=004b5df0:0000009d:0000ffff:00000001:00000000:00000001:00000001;select=004b5df0:0000009d:0000ffff:00000002:00000000:00000001:00000001;select=004b5df0:0000009d:0000ffff:00000003:00000000:00000001:00000001;") ||
        !has(origin, "clear=00001200;mark=00001100;deadline=00000004;wait;") ||
        !has(origin, "clear=00001100;mark=00001000;deadline=00000004;wait;") ||
        !has(origin, "clear=00001000;mark=00001001;") ||
        !has(origin, "clear=00001001;hover=004b4250:01:10:00000000;mark=00001001;") ||
        !has(origin, "sound=004b69b0:00000000:00000001;") ||
        !has(origin, "event=004b5df0:0000009d:00000005:00000001:00000001;") ||
        !has(origin, "coordinates=55667788;copy=12:34;action-restore=004b5df0:0000009d:00000013:00000034:0000ffff;") ||
        !has(origin, "clear=00001001;mark=00001000;deadline=00000004;wait;clear=00001000;mark=000010ff;") ||
        !has(origin, "clear=000011ff;mark=000012ff;deadline=00000004;wait;reset=11223344;") ||
        !has(origin, "clear=000012ff;restore=004b5df0:0048d83c:0000009d;select=004b5df0:0000009d:0000ffff:00000000:00000000:00000001:00000001;") ||
        count(origin, "restore=004b5df0") != 26U || count(origin, "select=") != 11U ||
        count(origin, "event=") != 14U || count(origin, "mark=") != 9U ||
        count(origin, "clear=") != 9U || count(origin, "deadline=") != 6U ||
        count(origin, "wait;") != 6U || count(origin, "sound=") != 2U ||
        count(origin, "hover=") != 1U || count(origin, "refresh-state=") != 2U ||
        count(origin, "refresh-region=") != 1U || count(origin, "action-restore=") != 1U ||
        count(origin, "reset=") != 1U ||
        !has(origin, "coordinate=000012ff object=11223344 record=55667788")) {
      return 10;
    }

    const auto low_wrap = run(*find("low-wrap"));
    if (!has(low_wrap, "clear=00000000;mark=0000ff00;") ||
        !has(low_wrap, "hover=004b4250:01:fe:00000000;") ||
        !has(low_wrap, "action-restore=004b5df0:0000009d:00000000:00000000:0000ffff;") ||
        !has(low_wrap, "clear=0000ffff;mark=000000ff;") ||
        !has(low_wrap, "coordinate=000000ff object=00000000 record=deadbeef")) {
      return 11;
    }

    const auto low_overflow = run(*find("low-overflow"));
    if (!has(low_overflow, "action-restore=004b5df0:0000009d:00000000:000000ff:0000ffff;") ||
        !has(low_overflow, "hover=004b4250:00:fe:00000000;") ||
        !has(low_overflow, "coordinate=000000fe object=7fffffff record=80000000")) {
      return 12;
    }

    const auto high_wrap = run(*find("high-wrap"));
    if (!has(high_wrap, "clear=0000ff00;mark=0000fe00;") ||
        !has(high_wrap, "clear=0000feff;mark=0000ffff;") ||
        !has(high_wrap, "coordinate=0000ffff object=deadbeef record=00000000")) {
      return 13;
    }

    const auto both_wrap = run(*find("both-wrap"));
    if (!has(both_wrap, "mark=0000ffff;") ||
        !has(both_wrap, "clear=0000ffff;mark=0000feff;") ||
        !has(both_wrap, "clear=0000fffe;") ||
        !has(both_wrap, "coordinate=0000fffe object=feedface record=81234567")) {
      return 14;
    }

    const auto zero = run(*find("zero-pointers"));
    if (!has(zero, "coordinates=00000000;copy=00:00;") ||
        !has(zero, "action-restore=004b5df0:0000009d:00000001:00000000:0000ffff;") ||
        !has(zero, "reset=00000000;") ||
        !has(zero, "coordinate=00001233 object=00000000 record=00000000")) {
      return 15;
    }
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
