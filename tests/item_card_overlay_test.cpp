#include "support/item_card_overlay_fixture.hpp"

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
  using namespace item_card_overlay_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/item_card_overlay.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(), [name](const auto& v) {
        return v.name == name;
      });
    };

    const auto none = run(*find("no-slots"));
    if (none.find("trace=construct;destroy=") == std::string::npos ||
        has(none, "retain;") || has(none, "open=") ||
        !has(none, "rect=00000000:00000040:00000280:000001e0")) {
      return 10;
    }

    const auto one = run(*find("one-middle"));
    if (!has(one, "trace=construct;refresh;retain;") ||
        !has(one, "offset=00000000:ffffff80:00000280:00000120:00000030:00000002:0000003a:d5bdc0fbc6b7:00000001;") ||
        !has(one, "title=00000000:ffffff80:00000280:00000120:00000018:00000030:d5bdc0fbc6b7:") ||
        count(one, "bitmap=") != 5U || count(one, ";line=") != 8U ||
        !has(one, "decode=00000007:") ||
        !has(one, "masked=000000d8:00000168:00000020:00000020:70006900:00000004;") ||
        !has(one, "move=00000023:00000170;") ||
        !has(one, "record=000000af;") ||
        !has(one, "rect=00000000:ffffff80:00000280:00000180")) {
      return 11;
    }
    if (count(one, "deadline=00000014;") != 2U ||
        count(one, "retain;") != 2U || count(one, "release;") != 2U ||
        count(one, "open=4954454d2e4535;") != 1U ||
        count(one, "formatted=000000af;") != 1U ||
        count(one, "text=") != 4U || !has(one, "delay=0000001e;")) {
      return 12;
    }

    const auto two = run(*find("two-first-last"));
    if (count(two, "bitmap=") != 10U || count(two, "open=") != 2U ||
        !has(two, "decode=00000007:") || !has(two, "decode=00000009:")) {
      return 13;
    }

    const auto three = run(*find("three-slots"));
    if (count(three, "bitmap=") != 15U || count(three, ";line=") != 24U ||
        count(three, "deadline=00000014;") != 4U ||
        !has(three, "decode=000000fe:") ||
        !has(three, "rect=00000000:ffffff80:00000280:00000180")) {
      return 14;
    }

    const auto negative = run(*find("negative-width"));
    if (!has(negative, "offset=00000000:00000080:00000281:00000221:fffffff0:") ||
        !has(negative, "title=00000000:00000080:00000281:00000221:fffffff8:fffffff0:")) {
      return 15;
    }

    const auto wrapped = run(*find("wrapped-rect"));
    if (!has(wrapped, "trace=construct;refresh;retain;") ||
        !has(wrapped, "rect=80000000:7fffff40:7fffffff:7fffff9f")) {
      return 16;
    }

    const auto mode_zero = run_offset(*find("odd-half"));
    const auto mode_one = run_offset(*find("one-middle"));
    if (!has(mode_zero, "clip=00000000:00000028:00000281:00000209;") ||
        !has(mode_one, "clip=00000000:00000038:00000280:00000218;") ||
        count(mode_zero, "primary=") != 2U ||
        !has(mode_zero, "bitmap=00000010:00000020:00000020:00000020:71000000;")) {
      return 17;
    }

    const auto focus = run_focus(*find("one-middle"));
    if (count(focus, "offset=") != 3U ||
        count(focus, "secondary=00000004:00000012:00000000;") != 1U ||
        count(focus, "title=") != 1U || count(focus, "retain;") != 1U ||
        count(focus, "release;") != 1U ||
        !has(focus, "offset=000000c8:000000e0:000001b8:00000140:") ||
        !has(focus, "title=000000c8:000000e0:000001b8:00000140:")) {
      return 18;
    }

    const auto restore = run_restore(*find("one-middle"));
    if (count(restore, "deadline=00000014;") != 2U ||
        count(restore, "deadline=0000000a;") != 1U ||
        count(restore, "wait;") != 3U || count(restore, "retain;") != 3U ||
        count(restore, "release;") != 3U || count(restore, "offset=") != 3U ||
        !has(restore, "lookup=004aab68:00000000:00000000:00000004;") ||
        !has(restore, "bitmap=00000000:00000040:00000270:00000180:70000000;")) {
      return 19;
    }
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
