#include <action_dialog_hit_test_fixture.hpp>

#include <string>

int main() {
  using namespace action_dialog_hit_test_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_dialog_hit_test.tsv");
  if (vectors.size() != 13U) return 1;

  const auto disabled = run(vectors[0]);
  if (disabled.result != 3U ||
      disabled.events.find("enabled=") == std::string::npos ||
      disabled.events.find("rectangle=") != std::string::npos) return 2;

  const auto wrong_window = run(vectors[1]);
  if (wrong_window.result != 3U ||
      wrong_window.events.find("enabled=") == std::string::npos ||
      wrong_window.events.find("rectangle=") != std::string::npos) return 3;

  const auto parent_first = run(vectors[2]);
  if (parent_first.result != 0U ||
      parent_first.events.find("style=00000500:fffffff0:40000000;") ==
          std::string::npos ||
      parent_first.events.find("parent=00000500:00000300;") ==
          std::string::npos ||
      parent_first.events.find("item=00000300:00000590;") ==
          std::string::npos) return 4;

  if (run(vectors[3]).result != 0U || run(vectors[4]).result != 1U ||
      run(vectors[5]).result != 2U) return 5;
  if (run(vectors[6]).result != 3U || run(vectors[7]).result != 3U ||
      run(vectors[8]).result != 3U) return 6;

  const auto two_parents = run(vectors[9]);
  if (two_parents.result != 2U ||
      two_parents.events.find("parent=00000600:00000300;") ==
          std::string::npos ||
      two_parents.events.find("rectangle=00002648:0000000a:00000014:"
                              "0000000b:00000015;") ==
          std::string::npos) return 7;

  if (run(vectors[10]).result != 0U || run(vectors[11]).result != 3U ||
      run(vectors[12]).result != 0U) return 8;
  return 0;
}
