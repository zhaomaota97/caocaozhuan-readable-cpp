#include "support/window_geometry_fixture.hpp"

#include <algorithm>
#include <exception>
#include <string>

namespace {

bool has(const std::string& row, const char* fragment) {
  return row.find(fragment) != std::string::npos;
}

}  // namespace

int main() {
  using namespace window_geometry_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/window_geometry.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(),
                          [name](const auto& vector) {
                            return vector.name == name;
                          });
    };

    const auto work = find("query-workarea");
    if (work == vectors.end() || !has(run(*work),
        "width=00000780 height=000003f1") ||
        !has(run(*work), "events=spi:00000030:00000000:00000000/"))
      return 10;

    const auto fallback = find("query-screen-fallback");
    if (fallback == vectors.end() ||
        !has(run(*fallback), "width=00000556 height=000002e1") ||
        !has(run(*fallback), "metric:00000000/") ||
        !has(run(*fallback), "metric:0000000f/") ||
        !has(run(*fallback), "metric:00000004/"))
      return 11;

    const auto blocked = find("resize-block-copy-disabled");
    if (blocked == vectors.end() ||
        !has(run(*blocked), "requested_width=00000320") ||
        !has(run(*blocked), "requested_height=00000258") ||
        !has(run(*blocked), "events="))
      return 12;

    const auto centered = find("resize-immediate-center");
    if (centered == vectors.end() ||
        !has(run(*centered),
             "move:12345678:00000280:0000010e:00000280:000001f4:00000001/"))
      return 13;

    const auto corrected = find("resize-correct-client-size");
    if (corrected == vectors.end() ||
        !has(run(*corrected), "client:00000258:000001cc/") ||
        !has(run(*corrected), "client:00000280:000001e0/") ||
        !has(run(*corrected),
             "move:12345678:0000026c:00000109:000002a8:000001fe:00000001/"))
      return 14;

    const auto stalled = find("resize-stalled-client");
    if (stalled == vectors.end() ||
        !has(run(*stalled), "client:00000258:000001cc/") ||
        !has(run(*stalled), "move:12345678:00000280:0000010e:00000280:000001f4"))
      return 15;

    const auto bottom_right = find("resize-bottom-right");
    if (bottom_right == vectors.end() ||
        !has(run(*bottom_right),
             "move:12345678:000003e8:000001b8:00000320:00000258:00000001/"))
      return 16;

    const auto clamped = find("resize-clamp-to-surface");
    if (clamped == vectors.end() ||
        !has(run(*clamped),
             "set:87654321:00000000:00000000:00000000:00000500:000002d0:00000006/") ||
        !has(run(*clamped),
             "set:87654321:00000000:00000000:00000000:000007d0:000005dc:00000006/") ||
        !has(run(*clamped),
             "move:87654321:0000010e:0000006e:00000564:00000334:00000001/"))
      return 17;

    const auto default_pos = find("resize-default-position");
    if (default_pos == vectors.end() ||
        !has(run(*default_pos),
             "move:12345678:0000007b:000001c8:00000320:00000258:00000001/"))
      return 18;
  } catch (const std::exception&) {
    return 20;
  }
  return 0;
}
