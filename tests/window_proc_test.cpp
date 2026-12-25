#include "support/window_proc_fixture.hpp"

#include <algorithm>
#include <exception>
#include <string>

namespace {

bool has(const std::string& row, const char* fragment) {
  return row.find(fragment) != std::string::npos;
}

bool has(const std::string& row, const std::string& fragment) {
  return row.find(fragment) != std::string::npos;
}

}  // namespace

int main() {
  using namespace window_proc_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/window_proc.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(),
                          [name](const auto& vector) {
                            return vector.name == name;
                          });
    };

    const auto paint = find("paint");
    if (paint == vectors.end() || !has(run(*paint),
        "begin:40000000/select:70000000:21000000:00000000/realize:70000000/end:40000000/"))
      return 10;
    const auto close = find("close-callback");
    if (close == vectors.end() || !has(run(*close), "callback-none/"))
      return 11;
    const auto activate = find("activate-callback");
    if (activate == vectors.end() || !has(run(*activate), "callback-bool:00000001/"))
      return 12;
    struct MouseCase {
      const char* name;
      const char* input_state;
    };
    const MouseCase mouse_cases[] = {
        {"left-button-down", "00000001"},
        {"left-button-up", "00000000"},
        {"right-button-down", "00000002"},
        {"right-button-up", "00000000"},
    };
    for (const auto& test : mouse_cases) {
      const auto mouse = find(test.name);
      if (mouse == vectors.end()) return 16;
      const auto output = run(*mouse);
      if (!has(output, "result=deadbeef") ||
          !has(output, "events=def:40000000:") ||
          !has(output, std::string("input_state=") + test.input_state))
        return 17;
    }
    const auto mouse_move = find("mouse-move-default");
    if (mouse_move == vectors.end()) return 18;
    const auto mouse_move_output = run(*mouse_move);
    if (!has(mouse_move_output, "result=deadbeef") ||
        !has(mouse_move_output,
             "events=def:40000000:00000200:00000001:00120034/") ||
        !has(mouse_move_output, "input_state=00000000"))
      return 19;
    const auto mouse_wheel = find("mouse-wheel-default");
    if (mouse_wheel == vectors.end()) return 20;
    const auto mouse_wheel_output = run(*mouse_wheel);
    if (!has(mouse_wheel_output, "result=deadbeef") ||
        !has(mouse_wheel_output,
             "events=def:40000000:00000206:00000001:00120034/") ||
        !has(mouse_wheel_output, "input_state=00000000"))
      return 21;
    const auto keydown_left = find("keydown-left");
    if (keydown_left == vectors.end()) return 22;
    const auto keydown_left_output = run(*keydown_left);
    if (!has(keydown_left_output, "result=00000000") ||
        !has(keydown_left_output, "input_count=00000001") ||
        !has(keydown_left_output, "i0=00004b00"))
      return 23;
    const auto keydown_f1 = find("keydown-f1");
    if (keydown_f1 == vectors.end()) return 24;
    const auto keydown_f1_output = run(*keydown_f1);
    if (!has(keydown_f1_output, "result=00000000") ||
        !has(keydown_f1_output, "input_count=00000001") ||
        !has(keydown_f1_output, "i0=00003b00"))
      return 25;
    const auto char_a = find("char-a");
    if (char_a == vectors.end()) return 26;
    const auto char_a_output = run(*char_a);
    if (!has(char_a_output, "result=00000000") ||
        !has(char_a_output, "input_count=00000001") ||
        !has(char_a_output, "i0=00000041"))
      return 27;
    const auto erase = find("erase-background-no-op");
    if (erase == vectors.end()) return 28;
    const auto erase_output = run(*erase);
    if (!has(erase_output, "result=00000000") ||
        !has(erase_output, "events= callback=0"))
      return 29;
    const auto palette = find("palette-changed");
    if (palette == vectors.end() || !has(run(*palette), "dib:31000000:00000000:00000100/") ||
        !has(run(*palette), "invalidate:40000000:00000000:00000001/"))
      return 13;
    const auto terminate = find("terminate");
    if (terminate == vectors.end() || !has(run(*terminate),
        "destroy:40000000/exit:00000007/"))
      return 14;
    const auto terminated = find("terminate-already-started");
    if (terminated == vectors.end() || has(run(*terminated), "exit:"))
      return 15;
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
