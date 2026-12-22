#include <list_control_initialization_fixture.hpp>

#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

}  // namespace

int main() {
  using namespace list_control_initialization_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/list_control_initialization.tsv");
  if (vectors.size() != 8U) return 1;
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto& vector = vectors[index];
    const auto output = run(vector);
    if (output.result != vector.final_result) return 10 +
        static_cast<int>(index);
    if (load_u32(output, 0x08U) != 0U) return 20 +
        static_cast<int>(index);
    if (!contains(output.events,
                  "store:object=51000000:value=00000000;"
                  "dialog:object=004b6930:x=00000001:y=00000001:"
                  "w=" + fixed(static_cast<std::uint32_t>(vector.width - 4)) +
                  ":h=" + fixed(static_cast<std::uint32_t>(vector.height - 4)) +
                  ":style=00000000:mode=00000014;"
                  "surface=00000014;frame+;")) return 30 +
        static_cast<int>(index);
    if (!contains(output.events,
                  "primary:state=00000004:color=0000001f:tail=00000000;") ||
        !contains(output.events,
                  "fill:x=00000071:y=0000001b:w=" +
                  fixed(static_cast<std::uint32_t>(vector.width - 0x94)) +
                  ":h=00000040:mode=00000000:color=00000012;") ||
        !contains(output.events, "frame-;surface=00000000;")) return 40 +
        static_cast<int>(index);
    if (!contains(output.events,
                  "parent:window=" + fixed(vector.list_window) +
                  ":parent=" + fixed(vector.window) +
                  ";movewindow:window=" + fixed(vector.list_window) +
                  ":x=00000000:y=00000000:"
                  "w=" + fixed(static_cast<std::uint32_t>(vector.width)) +
                  ":h=" + fixed(static_cast<std::uint32_t>(vector.height)) +
                  ":repaint=00000000;"
                  "show:window=" + fixed(vector.list_window) +
                  ":command=00000005;client:window=" +
                  fixed(vector.main_window) +
                  ":x=00000010:y=00000038;")) return 50 +
        static_cast<int>(index);
    if (!contains(output.events,
                  "bitmap:x=" +
                  fixed(static_cast<std::uint32_t>(vector.width - 0x23)) +
                  ":y=0000001b:w=00000010:h=00000040:") ||
        !contains(output.events,
                  "windowpos:window=" + fixed(vector.window) +
                  ":after=00000000:x=" + fixed(vector.point_x) + ":y=" +
                  fixed(vector.point_y) + ":w=" +
                  fixed(static_cast<std::uint32_t>(vector.width)) + ":h=" +
                  fixed(static_cast<std::uint32_t>(vector.height)) +
                  ":flags=00000004;")) return 60 +
        static_cast<int>(index);
  }
  const auto& first = vectors[0];
  const auto output = run(first);
  if (!contains(output.events,
                "record:object=004a1b68:width=00000070;"
                "decode:object=004ac538:index=00000070:output=51001000:size=00000800;")) {
    return 70;
  }
  if (!contains(output.events,
                "windowpos:window=50000000:after=00000000:x=00000020:y=00000070:"
                "w=000001b4:h=00000064:flags=00000004;")) return 71;
  return 0;
}
