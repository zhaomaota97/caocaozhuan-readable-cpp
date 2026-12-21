#include "support/configuration_window_selection_fixture.hpp"

#include <cstdlib>
#include <iostream>
#include <string>

namespace {

int failures = 0;

void check(bool condition, const std::string& message) {
  if (condition) return;
  std::cerr << "FAILED: " << message << '\n';
  failures += 1;
}

std::size_t occurrences(const std::string& text, const std::string& needle) {
  std::size_t count = 0;
  std::size_t position = 0;
  while ((position = text.find(needle, position)) != std::string::npos) {
    ++count;
    position += needle.size();
  }
  return count;
}

}  // namespace

int main() {
  using namespace configuration_window_selection_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/configuration_window_selection.tsv");
  check(vectors.size() == 6U, "expected six configuration vectors");
  if (vectors.size() != 6U) return 1;

  const auto set_trace = run(vectors[0]);
  check(set_trace.find("get=00600000:0000040c;query=0070040c;"
                       "set=004b0770:00002000;") != std::string::npos,
        "checked item sets the exact state mask");

  const auto clear_trace = run(vectors[1]);
  check(clear_trace.find("get=00600000:0000040d;query=0070040d;"
                         "clear=004b0770:00001000;") != std::string::npos,
        "unchecked item clears the exact state mask");

  const auto high_trace = run(vectors[2]);
  check(high_trace.find("set=004b0770:00008000;") != std::string::npos,
        "high state mask is preserved without narrowing");

  const auto repaint_trace = run(vectors[3]);
  check(occurrences(repaint_trace, "get=") == 10U,
        "configuration scan resolves five, first choice, three types and mode");
  check(occurrences(repaint_trace, "set=") == 5U,
        "five checked state items set their masks");
  check(repaint_trace.find("choice=004b0770:00000000;") !=
            std::string::npos &&
        repaint_trace.find("type=004b0770:00000002;") !=
            std::string::npos,
        "first matching choice and type are stored");
  check(repaint_trace.find("word=004b0770:00000000;stop=004b69b0;"
                           "word=004b0770:00000000;close=004b69b8;") !=
            std::string::npos,
        "both zero audio flags run stop and close in native order");
  check(repaint_trace.find("sound=004b69b8:00000007;") !=
            std::string::npos,
        "sound choice is forwarded to the audio bridge");
  check(repaint_trace.find("mode-apply=00492e20:00000003:00000001;"
                           "visible=00650000:00000001;"
                           "invalidate=00650000:00000000:00000001;"
                           "update=00650000;") != std::string::npos,
        "mode change repaints a visible secondary window");

  const auto audio_trace = run(vectors[4]);
  check(audio_trace.find("stop=") == std::string::npos &&
        audio_trace.find("close=004b69b8;") != std::string::npos,
        "state bit 0x1000 suppresses only the stop call");
  check(audio_trace.find("mode-apply=") == std::string::npos &&
        audio_trace.find("visible=") == std::string::npos,
        "equal resource modes skip application and repaint");

  const auto hidden_trace = run(vectors[5]);
  check(hidden_trace.find("stop=") == std::string::npos &&
        hidden_trace.find("close=") == std::string::npos,
        "state bits 0x1000 and 0x2000 suppress both audio teardown calls");
  check(hidden_trace.find("mode-apply=00492e20:00000000:00000001;") !=
            std::string::npos &&
        hidden_trace.find("visible=00650000:00000000;") !=
            std::string::npos &&
        hidden_trace.find("invalidate=") == std::string::npos,
        "hidden secondary window is not repainted");

  if (failures != 0) return 1;
  std::cout << "configuration window selection tests passed\n";
  return 0;
}
