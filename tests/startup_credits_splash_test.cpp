#include "support/startup_credits_splash_fixture.hpp"

#include <exception>
#include <string>

namespace {

std::size_t count(const std::string& text, const char* fragment) {
  std::size_t total = 0U;
  std::size_t offset = 0U;
  while ((offset = text.find(fragment, offset)) != std::string::npos) {
    ++total;
    offset += std::char_traits<char>::length(fragment);
  }
  return total;
}

bool has(const std::string& text, const char* fragment) {
  return text.find(fragment) != std::string::npos;
}

}  // namespace

int main() {
  using namespace startup_credits_splash_test_support;
  try {
    const auto title = run_title("unit");
    constexpr char title_gbk[] =
        "c8fdb9fad6beb2dcb2d9b4ab";
    constexpr char group_gbk[] = "2020d6c6d7f7c8ba2020";
    if (!has(title,
             "bitmap=00000000:00000028:00000280:00000190:71000000;") ||
        !has(title,
             "offset=00000080:00000064:00000200:000000a4:00000040:00000001:00000015:") ||
        !has(title, title_gbk) || !has(title, group_gbk) ||
        !has(title, ":00000003:000000ac:2020d6c6d7f7c8ba2020:00000000;") ||
        !has(title, ":00000002:0000003a:2020d6c6d7f7c8ba2020:00000000;") ||
        !has(title, ":00000001:00000035:2020d6c6d7f7c8ba2020:00000000;") ||
        count(title, "retain;") != 2U || count(title, "release;") != 2U ||
        count(title, "restore;") != 1U || count(title, "wait;") != 1U ||
        has(title, "deadline=00000050;")) {
      return 10;
    }

    const auto credits = run_credits("unit");
    if (!has(credits,
             "draw=00000064:00000082:000001e4:000000c2:00000010:00000020:d6d0cec4bcf2cce5b0e6:00000000:00000001:00000000;") ||
        !has(credits,
             "draw=0000002e:000000c3:0000014e:00000103:00000020:00000040:202020202020ccecbdf2b9e2c8d920202020:00000000:00000001:00000000;") ||
        !has(credits,
             "draw=0000002e:00000104:0000014e:00000144:00000020:00000040:20202020c8edbcfed3d0cfdeb9abcbbe20202020:00000000:00000001:00000000;") ||
        !has(credits, "deadline=00000014;") ||
        !has(credits, "deadline=00000050;") ||
        count(credits, "retain;") != 3U ||
        count(credits, "release;") != 3U ||
        count(credits, "configure=00000004:00000012:00000000;") != 3U ||
        count(credits, "wait;") != 2U || has(credits, "offset=") ||
        has(credits, "restore;")) {
      return 11;
    }
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
