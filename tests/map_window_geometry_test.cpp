#include "support/map_window_geometry_fixture.hpp"

#include <algorithm>
#include <exception>
#include <string>

namespace {

bool has(const std::string& text, const char* fragment) {
  return text.find(fragment) != std::string::npos;
}

}  // namespace

int main() {
  using namespace map_window_geometry_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/map_window_geometry.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(),
                          [name](const auto& vector) {
                            return vector.name == name;
                          });
    };

    const auto normal = find("normal-correction");
    if (normal == vectors.end()) return 1;
    const auto normal_row = run(*normal);
    if (!has(normal_row,
             "trace=construct;screen=11000000:00000064:00000000;"
             "style=22000000:fffffff0;adjust=94c80000:00000095:"
             "00000070:00000000;") ||
        !has(normal_row,
             "move=22000000:000001e6:0000000a:0000009a:0000009b:"
             "00000000;") ||
        !has(normal_row,
             "client=22000000;dc=22000000;metrics=70000000:"
             "0000000d:00000002;release=22000000:70000000;") ||
        !has(normal_row,
             "move=22000000:000001e6:0000000a:0000009a:000000aa:"
             "00000000;")) {
      return 2;
    }
    if (!has(normal_row,
             "open=0048bba8;lookup=00000000:00000000:00000004;"
             "decode=00000011:50000000;close;destroy;")) {
      return 3;
    }
    if (!has(normal_row, ":00000011:00000000:00000000")) return 4;

    const auto no_correction = find("no-correction");
    if (no_correction == vectors.end()) return 5;
    const auto no_correction_row = run(*no_correction);
    const auto first_move = no_correction_row.find("move=");
    const auto second_move = first_move == std::string::npos
                                 ? std::string::npos
                                 : no_correction_row.find(
                                       "move=", first_move + 5);
    if (first_move == std::string::npos || second_move != std::string::npos ||
        has(no_correction_row, "metrics=") ||
        !has(no_correction_row,
             "move=22000000:000001f4:0000000a:0000009a:0000009b:"
             "00000000;")) {
      return 6;
    }

    const auto threshold_minus_one = find("threshold-minus-one");
    const auto threshold_exact = find("threshold-exact");
    if (threshold_minus_one == vectors.end() ||
        threshold_exact == vectors.end()) {
      return 7;
    }
    if (!has(run(*threshold_minus_one), "metrics=") ||
        has(run(*threshold_exact), "metrics=")) {
      return 8;
    }

    const auto clamp_right = find("clamp-right");
    if (clamp_right == vectors.end()) return 9;
    const auto clamp_row = run(*clamp_right);
    if (!has(clamp_row,
             "move=22000000:fffffffe:fffffffe:0000000c:0000000c:"
             "00000000;") ||
        has(clamp_row, "metrics=")) {
      return 10;
    }

    const auto negative_extents = find("negative-map-extents");
    if (negative_extents == vectors.end()) return 11;
    const auto negative_row = run(*negative_extents);
    if (!has(negative_row,
             "adjust=94c80000:00000000:fffffff4:00000000;") ||
        !has(negative_row,
             "decode=00000017:56000000;close;destroy;")) {
      return 12;
    }

    const auto wrapped = find("wrapped-adjusted-rect");
    if (wrapped == vectors.end()) return 13;
    const auto wrapped_row = run(*wrapped);
    if (!has(wrapped_row,
             "move=22000000:ffffffff:00000001:00000000:00000000:"
             "00000000;") ||
        !has(wrapped_row, "metrics=70000000:7fffffff:00000001;") ||
        !has(wrapped_row,
             "move=22000000:ffffffff:00000001:00000000:80000000:"
             "00000000;")) {
      return 14;
    }

    const auto low_byte = find("low-byte-resource-index");
    if (low_byte == vectors.end()) return 15;
    const auto low_byte_row = run(*low_byte);
    if (!has(low_byte_row, "decode=000000ff:59000000;") ||
        !has(low_byte_row,
             ":000000ff:00000000:00000000")) {
      return 16;
    }
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
