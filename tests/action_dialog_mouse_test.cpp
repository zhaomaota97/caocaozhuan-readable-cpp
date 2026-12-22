#include <action_dialog_mouse_fixture.hpp>

#include <string>

int main() {
  using namespace action_dialog_mouse_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_dialog_mouse.tsv");
  if (vectors.size() != 14U) return 1;

  if (run(vectors[0]).result != 1U || run(vectors[1]).result != 0U ||
      run(vectors[2]).result != 1U || run(vectors[3]).result != 0U) return 2;
  if (run(vectors[3]).events.find("owner=") != std::string::npos) return 3;

  const auto begin = run(vectors[4]);
  if (begin.result != 1U ||
      begin.events.find("hit=00000000;") == std::string::npos ||
      begin.events.find("virtual=00000000:00000000;") ==
          std::string::npos ||
      begin.events.find("set-capture=00000300;") == std::string::npos) return 4;
  if (run(vectors[5]).result != 1U || run(vectors[6]).result != 0U ||
      run(vectors[7]).result != 0U) return 5;
  if (run(vectors[6]).events.find("set-capture=") != std::string::npos ||
      run(vectors[7]).events.find("hit=") != std::string::npos) return 6;
  if (run(vectors[8]).result != 1U || run(vectors[9]).result != 1U) return 7;

  const auto no_capture = run(vectors[10]);
  if (no_capture.result != 0U ||
      no_capture.events.find("hit=") != std::string::npos) return 8;
  const auto move_first = run(vectors[11]);
  const auto move_third = run(vectors[12]);
  if (move_first.result != 0U || move_third.result != 0U ||
      move_first.events.find("virtual=00000000:00000000;") ==
          std::string::npos ||
      move_third.events.find("release-capture;") != std::string::npos) return 9;

  const auto move_no_hit = run(vectors[13]);
  if (move_no_hit.result != 0U ||
      move_no_hit.events.find("virtual=00000000:00000003;") ==
          std::string::npos ||
      move_no_hit.events.find("release-capture;") == std::string::npos) return 10;
  return 0;
}
