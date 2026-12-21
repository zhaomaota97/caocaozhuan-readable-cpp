#include "support/map_viewport_fixture.hpp"

#include <algorithm>
#include <exception>

namespace {

bool has(const std::string& text, const char* fragment) {
  return text.find(fragment) != std::string::npos;
}

}  // namespace

int main() {
  using namespace map_viewport_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/map_viewport.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(),
                          [name](const auto& vector) {
                            return vector.name == name;
                          });
    };

    const auto capture = find("viewport-capture");
    if (capture == vectors.end()) return 10;
    const auto capture_row = run(*capture);
    if (!has(capture_row,
             "trace=surface/00000003/mode/00000007/visible/frame+/configure/00000000:00000012:00000000/lookup/00000000:00000000:00000004/")
        || !has(capture_row, "rectangle/00000006:00000009:0000002d:00000028:00000001/")
        || !has(capture_row, "configure/00000000:0000001f:00000000/frame-/surface/00000000/")
        || !has(capture_row, "fields=00000002:00000003:00000006:00000009:0000002d:00000028:00000001")) {
      return 11;
    }

    const auto restore = find("viewport-restore-then-capture");
    if (restore == vectors.end()) return 12;
    const auto restore_row = run(*restore);
    if (!has(restore_row, "bitmap/0000000a:00000014:00000015:00000001:50010e00/")
        || !has(restore_row, "bitmap/0000000a:00000028:00000015:00000001:50011300/")
        || !has(restore_row, "bitmap/0000000a:00000014:00000001:00000015:50011800/")
        || !has(restore_row, "bitmap/0000001e:00000014:00000001:00000015:50011d00/")
        || !has(restore_row, "rectangle/0000000a:00000013:0000002d:00000030:00000001/")) {
      return 13;
    }

    const auto hidden = find("border-hidden");
    if (hidden == vectors.end() || !has(run(*hidden), "trace=visible/ fields=")) {
      return 14;
    }

    const auto border = find("border-capture");
    if (border == vectors.end()) return 15;
    const auto border_row = run(*border);
    if (!has(border_row, "trace=visible/frame+/configure/")
        || !has(border_row, "capture/00000005:00000007:00000009:00000001:50010e00/")
        || !has(border_row, "capture/0000000d:00000007:00000001:0000000d:50011d00/")
        || !has(border_row, "rectangle/00000005:00000007:0000000d:00000013:00000001/configure/00000000:0000001f:00000000/frame-/")) {
      return 16;
    }
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
