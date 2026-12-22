#include "support/pause_transition_fixture.hpp"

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
  using namespace pause_transition_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/pause_transition.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(), [name](const auto& v) {
        return v.name == name;
      });
    };

    const auto direct_plain = run_direct(*find("direct-no-shade"));
    if (!has(direct_plain, "trace=configure=00000004:0000001f:00000000;retain;") ||
        !has(direct_plain, "width=00000060;cached=00000030:00000038:00000060;") ||
        count(direct_plain, "lookup=") != 0U ||
        count(direct_plain, "release;") != 1U ||
        !has(direct_plain, "width=a5a5a5a5")) {
      return 10;
    }

    const auto direct_shade = run_direct(*find("direct-back-shade"));
    if (!has(direct_shade, "width=00000060;cached=ffffffe0:ffffffd0:00000060;") ||
        !has(direct_shade, "lookup=image:00014000:00000000:00000004;") ||
        !has(direct_shade, "capture=ffffffe0:ffffffd0:00000040:00000050:70014000;") ||
        !has(direct_shade, "gray=70014000:00000040:00000050;") ||
        !has(direct_shade, "draw=ffffffe0:ffffffd0:00000040:00000050:70014000;")) {
      return 11;
    }

    const auto growing = run_transition(*find("compact-front-growing"));
    if (!has(growing, "deadline=00000014;wait;retain;") ||
        !has(growing, "copy=70020000:70018000:00004000;") ||
        !has(growing, "subtract=00000020:00000040=00000000;") ||
        !has(growing, "width=0000000a")) {
      return 12;
    }

    const auto equal = run_transition(*find("compact-front-equal-match"));
    if (!has(equal, "palette=00000020;") ||
        !has(equal, "subtract=00000020:00000000=00000020;") ||
        !has(equal, "width=00000040")) {
      return 13;
    }

    const auto back = run_transition(*find("standard-back"));
    if (!has(back, "copy=7001c000:70018000:00004000;") ||
        !has(back, "width=00000080;cached=00000040:00000044:00000080;") ||
        count(back, "state=") != 0U || !has(back, "width=a5a5a5a5")) {
      return 14;
    }
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
