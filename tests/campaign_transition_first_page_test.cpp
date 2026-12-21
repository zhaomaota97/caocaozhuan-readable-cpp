#include "support/campaign_transition_first_page_fixture.hpp"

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
  using namespace campaign_transition_first_page_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/campaign_transition_first_page.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(), [name](const auto& v) {
        return v.name == name;
      });
    };

    const auto origin = run(*find("origin"));
    if (!has(origin, "pair;restore=004b5df0:0048cc98:0000009d;") ||
        !has(origin, "mark=00000001;select=004b5df0:0000009d:0000ffff:00000001:00000000:00000001:00000001;") ||
        !has(origin, "select=004b5df0:0000009d:0000ffff:00000002:00000000:00000001:00000001;") ||
        !has(origin, "clear=00000001;mark=00000101;deadline=00000004;wait;") ||
        !has(origin, "clear=00000601;restore=004b5df0:0048ce24:0000009d;") ||
        !has(origin, "reset=11223344;") ||
        !has(origin, "event=004b5df0:0000009d:00000001:00000001:00000001;") ||
        !has(origin, "event=004b5df0:0000009d:00000002:00000001:00000001;") ||
        !has(origin, "event=004b5df0:0000009d:00000000:00000001:00000001;") ||
        !has(origin, "refresh=004b4250;") ||
        count(origin, "restore=") != 10U || count(origin, "mark=") != 7U ||
        count(origin, "clear=") != 7U || count(origin, "wait;") != 6U ||
        count(origin, "select=") != 2U || count(origin, "event=") != 3U ||
        !has(origin, "coordinate=00000601 object=11223344")) {
      return 10;
    }

    const auto x_wrap = run(*find("x-wrap"));
    if (!has(x_wrap, "mark=000000f1;") ||
        !has(x_wrap, "coordinate=000006f1 object=00000000")) {
      return 11;
    }

    const auto y_wrap = run(*find("y-wrap"));
    if (!has(y_wrap, "mark=0000ff01;") ||
        !has(y_wrap, "coordinate=00000501 object=7fffffff")) {
      return 12;
    }

    const auto both = run(*find("both-wrap"));
    if (!has(both, "mark=00000000;") ||
        !has(both, "clear=00000500;") ||
        !has(both, "coordinate=00000500 object=deadbeef")) {
      return 13;
    }
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
