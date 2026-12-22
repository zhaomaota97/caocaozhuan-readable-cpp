#include <list_control_message_pump_fixture.hpp>

#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

}  // namespace

int main() {
  using namespace list_control_message_pump_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/list_control_message_pump.tsv");
  if (vectors.size() != 13U) return 1;

  const auto close = run(vectors[0]);
  if (close.result != vectors[0].kill_result ||
      load_u32(close, 0x28U) != 0U ||
      close.events !=
          "T50000000:00000000:0000012c:00000000;"
          "Sca000010;G00000001:00000001;S01234567;"
          "K50000000:91000000;") return 2;

  const auto dispatch = run(vectors[2]);
  if (!contains(dispatch.events,
                "Sca000010;G00000001:00000001;Sca000010;"
                "G00000001:00000000;"
                "S01234567;K50000000:91000000;")) return 3;

  const auto left_move = run(vectors[3]);
  if (!contains(left_move.events, "Sca000011;G00000001:00000000;") ||
      load_u32(left_move, 0x28U) != 1U) return 4;

  const auto set_cursor_close = run(vectors[7]);
  if (!contains(set_cursor_close.events,
                "G00000001:00000001;Sca000010;"
                "S01234567;K50000000:91000000;") ||
      contains(set_cursor_close.events, "M00000020;")) return 5;

  const auto toggle = run(vectors[11]);
  if (!contains(toggle.events,
                "Sca000011;M00000113;D00000113;"
                "G00000001:00000001;"
                "Sca000010;M00000113;D00000113;"
                "G00000001:00000000;")) return 6;

  const auto negative = run(vectors[12]);
  if (!contains(negative.events,
                "G00000001:ffffffff;M00000100;D00000100;"
                "G00000001:00000000;")) return 7;

  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto output = run(vectors[index]);
    if (output.result != vectors[index].kill_result) return 10 +
        static_cast<int>(index);
    if (load_u32(output, 0x28U) != vectors[index].final_state) return 30 +
        static_cast<int>(index);
    if (!contains(output.events,
                  "T50000000:00000000:0000012c:00000000;")) return 50 +
        static_cast<int>(index);
    if (!contains(output.events, "S01234567;K50000000:91000000;")) {
      return 70 + static_cast<int>(index);
    }
  }
  return 0;
}
