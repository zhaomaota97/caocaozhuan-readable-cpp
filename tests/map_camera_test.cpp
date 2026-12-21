#include "support/map_camera_fixture.hpp"

#include <algorithm>
#include <exception>

namespace {

bool has(const std::string& text, const char* fragment) {
  return text.find(fragment) != std::string::npos;
}

}  // namespace

int main() {
  using namespace map_camera_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/map_camera.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(),
                          [name](const auto& vector) {
                            return vector.name == name;
                          });
    };

    const auto absent = find("absent");
    if (absent == vectors.end()) return 10;
    const auto absent_row = run(*absent);
    if (!has(absent_row,
             "send:41000000:00000005:11111111:00050004/")
        || has(absent_row, "refresh:")
        || has(absent_row, "move:")
        || has(absent_row, "invalidate:")) return 11;

    const auto no_refresh = find("no-refresh");
    if (no_refresh == vectors.end()) return 12;
    const auto no_refresh_row = run(*no_refresh);
    if (!has(no_refresh_row, "move:004b4250:00000000:00000001:00000000/")
        || has(no_refresh_row, "refresh:")
        || !has(no_refresh_row,
                "invalidate:40000000:00000000:00000001/update:40000000/")) {
      return 13;
    }

    const auto refresh = find("refresh");
    if (refresh == vectors.end()) return 14;
    const auto refresh_row = run(*refresh);
    if (!has(refresh_row,
             "send:41000000:00000005:11111111:00050004/refresh:004b4250/move:")) {
      return 15;
    }

    const auto horizontal = find("horizontal-clamp");
    if (horizontal == vectors.end()) return 16;
    const auto horizontal_row = run(*horizontal);
    if (!has(horizontal_row,
             "fields=00000001:000000f0:00000030:00000004:00000008:00000100:000000f0:00000028:00000000")) {
      return 17;
    }

    const auto vertical = find("vertical-clamp");
    if (vertical == vectors.end()) return 18;
    const auto vertical_row = run(*vertical);
    if (!has(vertical_row,
             "fields=00000001:00000020:00000038:00000004:000000c8:00000100:000000f0:00000028:00000000")) {
      return 19;
    }

    const auto zero = find("zero-extent");
    if (zero == vectors.end()) return 20;
    const auto zero_row = run(*zero);
    if (!has(zero_row,
             "send:41000000:00000005:00000000:00000000/move:004b4250:00000000:00000000:00000000/")) {
      return 21;
    }

    const auto negative = find("negative-division");
    if (negative == vectors.end()) return 22;
    const auto negative_row = run(*negative);
    if (!has(negative_row,
             "move:004b4250:ffffffff:ffffffff:00000000/")) {
      return 23;
    }
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
