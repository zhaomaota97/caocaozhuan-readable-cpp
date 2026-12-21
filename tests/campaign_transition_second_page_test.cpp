#include "support/campaign_transition_second_page_fixture.hpp"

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
  using namespace campaign_transition_second_page_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/campaign_transition_second_page.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(), [name](const auto& v) {
        return v.name == name;
      });
    };

    const auto origin = run(*find("origin"));
    if (!has(origin, "pair;restore=004b5df0:0048ce3c:0000009d;mark=00001200;") ||
        !has(origin, "coordinates=55667788;copy=12:34;") ||
        !has(origin, "action-restore=004b5df0:0000009d:00000013:00000034:0000ffff;") ||
        !has(origin, "select=004b5df0:0000009d:0000ffff:00000003:00000000:00000001:00000001;") ||
        !has(origin, "restore=004b5df0:0048ce58:0000009d;deadline=00000004;wait;") ||
        !has(origin, "clear=00001200;mark=000012ff;reset=11223344;") ||
        !has(origin, "sound=004b69b0:00000000:00000001;") ||
        !has(origin, "score=11223344;coordinates=11223344;render=11223344:12:34:0000005a:00000000:000000ff:000000ff:00000001;") ||
        !has(origin, "store=004b4250:00000001;variant=11223344;coordinates=11223344;outline=004b4250:00003412:0000002a:00000000;") ||
        !has(origin, "refresh-state=004b4250;refresh-region=004b4250;") ||
        !has(origin, "sound=004b69b0:00000002:00000001;store=004b4250:00000000;") ||
        !has(origin, "outline=004b4250:00003412:000000ff:00000000;refresh-region=004b4250;") ||
        !has(origin, "clear=000012ff;event=004b5df0:0000009d:00000000:00000001:00000001;restore=004b5df0:0048d158:0000009d;") ||
        count(origin, ";restore=") != 16U || count(origin, "select=") != 4U ||
        count(origin, "event=") != 8U || count(origin, "mark=") != 2U ||
        count(origin, "clear=") != 2U || count(origin, "coordinates=") != 4U ||
        count(origin, "sound=") != 2U || count(origin, "outline=") != 2U ||
        count(origin, "refresh-region=") != 2U ||
        !has(origin, "coordinate=000012ff object=11223344 record=55667788")) {
      return 10;
    }

    const auto low_wrap = run(*find("low-wrap"));
    if (!has(low_wrap, "mark=00000000;") ||
        !has(low_wrap, "clear=00000000;mark=000000ff;") ||
        !has(low_wrap, "action-restore=004b5df0:0000009d:00000100:00000000:0000ffff;") ||
        !has(low_wrap, "coordinate=000000ff object=00000000 record=deadbeef")) {
      return 11;
    }

    const auto high_wrap = run(*find("high-wrap"));
    if (!has(high_wrap, "mark=0000ff00;") ||
        !has(high_wrap, "clear=0000ff00;mark=0000ffff;") ||
        !has(high_wrap, "coordinate=0000ffff object=7fffffff record=80000000")) {
      return 12;
    }

    const auto both_wrap = run(*find("both-wrap"));
    if (!has(both_wrap, "mark=0000ffff;") ||
        !has(both_wrap, "clear=0000ffff;mark=0000fffe;") ||
        !has(both_wrap, "coordinate=0000fffe object=deadbeef record=00000000")) {
      return 13;
    }

    const auto zero = run(*find("zero-pointers"));
    if (!has(zero, "clear=00001234;mark=00001233;reset=00000000;") ||
        !has(zero, "score=00000000;coordinates=00000000;") ||
        !has(zero, "coordinate=00001233 object=00000000 record=00000000")) {
      return 14;
    }

    const auto high = run(*find("high-pointers"));
    if (!has(high, "render=feedface:cd:ab:0000007f:") ||
        !has(high, "coordinate=0000abcc object=feedface record=81234567")) {
      return 15;
    }
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
