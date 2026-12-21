#include "support/campaign_transition_initialization_fixture.hpp"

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
  using namespace campaign_transition_initialization_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/campaign_transition_initialization.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(), [name](const auto& v) {
        return v.name == name;
      });
    };

    const auto origin = run(*find("origin"));
    if (!has(origin, "lookup=004a4790:02;lookup=004a1b68:03;lookup=004a2468:04;") ||
        !has(origin, "coordinates=004b2c98;copy=12:34;") ||
        !has(origin, "resource=00000000:01;resource=00000001:00;resource=00000002:01;") ||
        count(origin, "lookup=") != 3U || count(origin, "resource=") != 3U ||
        !has(origin, "coordinate=00003412 object0c=004b2cbc object04=004b2ce0 record=004b2c98 flag10=02 flag08=00000001")) {
      return 10;
    }

    const auto all_resources = run(*find("all-resources"));
    if (!has(all_resources, "lookup=004a4790:00;lookup=004a1b68:72;lookup=004a2468:ff;") ||
        !has(all_resources, "copy=cd:ab;") ||
        !has(all_resources, "object0c=004b3c58 object04=004b502c record=004b2c50 flag10=03")) {
      return 11;
    }

    const auto first = run(*find("hit-first"));
    if (!has(first, "resource=00000003:00;") ||
        !has(first, "coordinate=00000102 object0c=004b2c98 object04=004b2cbc record=004b2c74 flag10=00 flag08=00000000")) {
      return 12;
    }

    const auto last = run(*find("hit-last"));
    if (!has(last, "resource=0000006a:00;") ||
        !has(last, "coordinate=0000ff00 object0c=004b2d28 object04=004b2d4c record=004b2d04 flag10=00 flag08=00000000")) {
      return 13;
    }

    const auto continuation = run(*find("hit-continue"));
    if (!has(continuation, "resource=00000008:01;") ||
        count(continuation, "resource=") != 4U ||
        !has(continuation, "flag10=03 flag08=00000001")) {
      return 14;
    }

    const auto two_hits = run(*find("two-hits"));
    if (!has(two_hits, "lookup=004a4790:fe;lookup=004a1b68:ff;lookup=004a2468:00;") ||
        !has(two_hits, "resource=00000008:01;resource=0000000d:00;") ||
        !has(two_hits, "record=004b5008 flag10=01 flag08=00000000")) {
      return 15;
    }
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
