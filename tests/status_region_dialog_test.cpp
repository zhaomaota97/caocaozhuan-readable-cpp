#include "support/status_region_dialog_fixture.hpp"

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
  using namespace status_region_dialog_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/status_region_dialog.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(),
                          [name](const auto& vector) {
                            return vector.name == name;
                          });
    };

    if (!has(run(*find("editor-inactive")), "trace= frames=")) return 10;
    if (!has(run(*find("stage-threshold")), "trace= frames=")) return 11;

    const auto normal = run(*find("normal"));
    if (!has(normal,
             "hide;title;dialog=7374617475732d7469746c65:0048e138:00000000;"
             "release;release;center=00000000;show;") ||
        !has(normal, "frames=00000000")) {
      return 12;
    }

    const auto below = run(*find("below-threshold"));
    if (!has(below, "dialog=7374617475732d7469746c65:")) return 13;

    const auto empty = run(*find("empty"));
    if (!has(empty,
             "dialog=cfd6d4dacedeb7a8cfd4cabe:0048e138:00000000;")) {
      return 14;
    }

    const auto length_249 = run(*find("length-249"));
    const auto length_250 = run(*find("length-250"));
    if (!has(length_249, "dialog=4141") ||
        !has(length_250, "dialog=cfd6d4dacedeb7a8cfd4cabe:")) {
      return 15;
    }

    const auto no_frames = run(*find("no-frames"));
    if (count(no_frames, "release;") != 0U ||
        !has(no_frames, "center=00000000;show;")) {
      return 16;
    }
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
