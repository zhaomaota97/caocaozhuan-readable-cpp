#include "support/map_region_center_fixture.hpp"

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
  using namespace map_region_center_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/map_region_center.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(),
                          [name](const auto& vector) {
                            return vector.name == name;
                          });
    };

    const auto inactive = run(*find("inactive"));
    if (!has(inactive, "trace= fields=")) return 10;

    const auto forced = run(*find("forced"));
    if (!has(forced, "origin=00000003:00000005;") ||
        !has(forced, "region=00000000:00000000:00000004:00000005;") ||
        count(forced, "checkerboard=00000028;") != 3U ||
        count(forced, "wait;") != 6U) {
      return 11;
    }

    const auto active = run(*find("active-flag"));
    if (!has(active, "origin=00000005:00000005;") ||
        !has(active, "region=00000000:00000001:00000008:00000006;")) {
      return 12;
    }

    const auto clamped = run(*find("clamped"));
    if (!has(clamped, "origin=00000009:00000007;") ||
        !has(clamped, "region=00000009:00000007:00000001:00000001;")) {
      return 13;
    }

    const auto reverse_x = run(*find("reverse-x"));
    const auto reverse_y = run(*find("reverse-y"));
    if (!has(reverse_x, "trace= fields=") ||
        !has(reverse_y, "trace= fields=")) {
      return 14;
    }

    const auto even_center = run(*find("center-difference-two"));
    const auto odd_center = run(*find("center-difference-three"));
    if (!has(even_center, "origin=00000002:00000002;") ||
        !has(odd_center, "origin=00000004:00000004;")) {
      return 15;
    }

    const auto negative = run(*find("negative-camera"));
    if (!has(negative, "region=00000000:00000000:00000001:00000001;")) {
      return 16;
    }

    const auto zero_dimension = run(*find("zero-dimension"));
    if (!has(zero_dimension, "origin=000000ff:000000ff;") ||
        !has(zero_dimension, "region=000000ff:000000ff:00000001:00000001;")) {
      return 17;
    }
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
