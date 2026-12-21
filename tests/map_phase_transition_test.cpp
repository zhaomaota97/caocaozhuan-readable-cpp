#include "support/map_phase_transition_fixture.hpp"

#include <algorithm>
#include <exception>

namespace {

bool has(const std::string& text, const char* fragment) {
  return text.find(fragment) != std::string::npos;
}

std::size_t count(const std::string& text, const char* fragment) {
  std::size_t result = 0U;
  std::size_t offset = 0U;
  while ((offset = text.find(fragment, offset)) != std::string::npos) {
    ++result;
    offset += std::char_traits<char>::length(fragment);
  }
  return result;
}

}  // namespace

int main() {
  using namespace map_phase_transition_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/map_phase_transition.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(),
                          [name](const auto& vector) {
                            return vector.name == name;
                          });
    };

    const auto* const short_stage = &*find("friendly-short-stage");
    const auto short_row = run(*short_stage);
    if (!has(short_row, "checkerboard=0000002d;") ||
        !has(short_row, "refresh=00000000:00000000:00000001:00000002;") ||
        !has(short_row, "refresh=00000002:00000000:00000001:00000002;") ||
        !has(short_row, "configure=00000004:00000012:00000000;") ||
        !has(short_row, "b5da2037bbd8bacf") ||
        !has(short_row, ":000000ff units=")) {
      return 10;
    }
    if (count(short_row, "refresh=") != 6U ||
        count(short_row, "clear;") != 0x73U) {
      return 11;
    }

    const auto threshold_14 = run(*find("friendly-threshold-14"));
    const auto threshold_15 = run(*find("friendly-threshold-15"));
    const auto wide = run(*find("friendly-wide"));
    if (!has(threshold_14, ":00000030:00000002:") ||
        !has(threshold_15, ":00000040:00000002:") ||
        !has(wide, ":00000040:00000002:")) {
      return 12;
    }

    const auto final_row = run(*find("friendly-final"));
    const auto two_digit = run(*find("friendly-two-digit"));
    if (!has(final_row, "d7eed6d5bbd8bacf") ||
        !has(two_digit, "b5da3130bbd8bacf")) {
      return 13;
    }

    const auto enemy = run(*find("enemy-one"));
    if (!has(enemy, "checkerboard=0000003f;") ||
        !has(enemy, "refresh=00000002:00000000:00000001:00000002;") ||
        !has(enemy, "refresh=00000000:00000000:00000001:00000002;") ||
        !has(enemy, "b5d0befcbdd7b6ce") ||
        has(enemy, "deadline=0000000a;")) {
      return 14;
    }

    const auto preserve = run(*find("friendly-preserve"));
    if (count(preserve, "clear;") != 0U ||
        has(preserve, "units=a5a5a5a5")) {
      return 15;
    }

    const auto negative = run(*find("signed-negative-camera"));
    if (!has(negative, "refresh=00000000:00000000:00000001:000000fe;") ||
        !has(negative, "refresh=000000fe:00000000:00000001:000000fe;") ||
        !has(negative, ":00000040:00000002:")) {
      return 16;
    }

    const auto wrapped = run(*find("friendly-top-wrap"));
    if (!has(wrapped,
             "offset=00000000:80000060:00000280:000001e0:00000030:")) {
      return 17;
    }
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
