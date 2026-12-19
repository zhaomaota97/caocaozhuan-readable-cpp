#include "support/renderer_registration_fixture.hpp"

#include <algorithm>
#include <exception>
#include <string>

namespace {

bool has(const std::string& row, const char* fragment) {
  return row.find(fragment) != std::string::npos;
}

}  // namespace

int main() {
  using namespace renderer_registration_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/renderer_registration.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(),
                          [name](const auto& vector) {
                            return vector.name == name;
                          });
    };

    const auto first = find("register-first");
    if (first == vectors.end()) return 10;
    const auto first_row = run(*first);
    if (!has(first_row, "result=00000000 count=00000001 selected=00000000") ||
        !has(first_row, "widths=ffffffff,") ||
        !has(first_row, "windows=11111111,") ||
        !has(first_row, "events=surface:00000140:000000c8/"
                         "window:00000140:000000c8:00008000/")) {
      return 11;
    }

    const auto second = find("register-second");
    if (second == vectors.end()) return 12;
    const auto second_row = run(*second);
    if (!has(second_row, "result=00000001 count=00000002 selected=00000001") ||
        !has(second_row, "widths=20203020,ffffffff,") ||
        !has(second_row, "windows=20205020,22222222,") ||
        !has(second_row, "window:0000012c:000000b4:00000001/")) {
      return 13;
    }

    const auto fourth = find("register-fourth");
    if (fourth == vectors.end()) return 14;
    const auto fourth_row = run(*fourth);
    if (!has(fourth_row, "result=00000003 count=00000004 selected=00000003") ||
        !has(fourth_row, "widths=30304030,30304131,30304232,ffffffff,") ||
        !has(fourth_row, "windows=30306030,30306131,30306232,33333333,") ||
        !has(fourth_row, "window:00000280:000001e0:00000001/")) {
      return 15;
    }

    const auto fifteenth = find("register-fifteenth");
    if (fifteenth == vectors.end()) return 16;
    const auto fifteenth_row = run(*fifteenth);
    if (!has(fifteenth_row, "result=0000000f count=00000010 selected=0000000f") ||
        !has(fifteenth_row, "windows=40407040,") ||
        !has(fifteenth_row, ",44444444 events=") ||
        !has(fifteenth_row, "window:00000320:00000258:00000001/")) {
      return 17;
    }

    const auto negative = find("register-negative-size");
    if (negative == vectors.end()) return 18;
    const auto negative_row = run(*negative);
    if (!has(negative_row, "result=00000002 count=00000003 selected=00000002") ||
        !has(negative_row, "events=surface:fffffff0:ffffff00/"
                           "window:fffffff0:ffffff00:00000001/")) {
      return 19;
    }

    const auto zero = find("register-zero-size");
    if (zero == vectors.end()) return 20;
    const auto zero_row = run(*zero);
    if (!has(zero_row, "result=00000000 count=00000001 selected=00000000") ||
        !has(zero_row, "events=surface:00000000:00000000/"
                       "window:00000000:00000000:00008000/")) {
      return 21;
    }
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
