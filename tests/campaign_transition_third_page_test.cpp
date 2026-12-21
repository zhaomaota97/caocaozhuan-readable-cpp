#include "support/campaign_transition_third_page_fixture.hpp"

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
  using namespace campaign_transition_third_page_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/campaign_transition_third_page.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(), [name](const auto& v) {
        return v.name == name;
      });
    };

    const auto origin = run(*find("origin"));
    if (!has(origin, "pair;coordinates=55667788;copy=12:34;") ||
        !has(origin, "action-restore=004b5df0:0000009d:00000011:00000034:0000ffff;") ||
        !has(origin, "select=004b5df0:0000009d:0000ffff:00000002:00000000:00000001:00000001;") ||
        !has(origin, "restore=004b5df0:0048d17c:0000009d;mark=00001200;deadline=00000004;wait;") ||
        !has(origin, "clear=00001200;mark=00001201;") ||
        !has(origin, "render=11223344:12:34:0000005a:00000000:000000ff:000000ff:00000001;") ||
        !has(origin, "mode=004b4250:00000001;variant=11223344;") ||
        !has(origin, "outline=004b4250:00003412:0000002a:00000000;") ||
        !has(origin, "refresh-state=004b4250;refresh-region=004b4250;") ||
        !has(origin, "clear=00001201;mark=00001101;deadline=00000004;wait;") ||
        !has(origin, "clear=00000d01;mark=00000c01;deadline=00000004;wait;") ||
        !has(origin, "action-restore=004b5df0:00000000:00000001:0000000c:0000ffff;") ||
        !has(origin, "dispatch=11223344:12:34:00000000:00000000;") ||
        !has(origin, "map-init=004b3d08;") ||
        !has(origin, "clear=00000c01;copy=12:34;restore=004b5df0:0048d34c:0000009d;mark=00003412;") ||
        !has(origin, "dialog-init=004b5e98:00000012:00000034;dialog38=004b5e98:00000001;dialog40=004b5e98:00000001;dialog-final;") ||
        !has(origin, "clear=00003412;event=004b5df0:0000009d:00000000:00000001:00000001;restore=004b5df0:0048d48c:0000009d;") ||
        count(origin, "restore=") != 19U || count(origin, "select=") != 5U ||
        count(origin, "event=") != 7U || count(origin, "mark=") != 10U ||
        count(origin, "clear=") != 10U || count(origin, "action-restore=") != 2U ||
        count(origin, "render=") != 2U || count(origin, "mode=") != 4U ||
        count(origin, "outline=") != 4U || count(origin, "refresh-region=") != 5U ||
        count(origin, "sound=") != 4U || count(origin, "coordinates=") != 8U ||
        count(origin, "copy=") != 3U || count(origin, "dialog") != 4U ||
        !has(origin, "coordinate=00003412 object=11223344 record=55667788")) {
      return 10;
    }

    const auto low_wrap = run(*find("low-wrap"));
    if (!has(low_wrap, "mark=00000000;") ||
        !has(low_wrap, "clear=00000001;mark=0000ff01;") ||
        !has(low_wrap, "clear=0000fa01;copy=ff:00;") ||
        !has(low_wrap, "action-restore=004b5df0:00000000:00000001:000000fa:0000ffff;") ||
        !has(low_wrap, "mark=000000ff;") ||
        !has(low_wrap, "dialog-init=004b5e98:000000ff:00000000;") ||
        !has(low_wrap, "coordinate=000000ff object=00000000 record=deadbeef")) {
      return 11;
    }

    const auto high_wrap = run(*find("high-wrap"));
    if (!has(high_wrap, "clear=0000ff00;mark=0000ff01;") ||
        !has(high_wrap, "clear=0000fa01;mark=0000f901;") ||
        !has(high_wrap, "clear=0000f901;copy=ff:00;") ||
        !has(high_wrap, "coordinate=000000ff object=7fffffff record=80000000")) {
      return 12;
    }

    const auto both_wrap = run(*find("both-wrap"));
    if (!has(both_wrap, "mark=0000ffff;") ||
        !has(both_wrap, "clear=0000ffff;mark=0000ff00;") ||
        !has(both_wrap, "clear=0000f900;copy=ff:7f;") ||
        !has(both_wrap, "coordinate=00007fff object=deadbeef record=00000000")) {
      return 13;
    }

    const auto zero = run(*find("zero-pointers"));
    if (!has(zero, "clear=00001234;mark=00001235;") ||
        !has(zero, "score=00000000;coordinates=00000000;") ||
        !has(zero, "dispatch=00000000:00:00:00000000:00000000;") ||
        !has(zero, "coordinate=00000000 object=00000000 record=00000000")) {
      return 14;
    }

    const auto high = run(*find("high-pointers"));
    if (!has(high, "render=feedface:cd:ab:0000007f:") ||
        !has(high, "outline=004b4250:0000abcd:00000080:00000000;") ||
        !has(high, "coordinate=0000abcd object=feedface record=81234567")) {
      return 15;
    }
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
