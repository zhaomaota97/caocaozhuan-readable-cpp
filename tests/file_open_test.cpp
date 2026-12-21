#include "support/file_open_fixture.hpp"

#include <algorithm>
#include <string>

namespace {

std::size_t count_trace(const std::string& text, const std::string& token) {
  std::size_t count = 0;
  std::size_t offset = 0;
  while ((offset = text.find(token, offset)) != std::string::npos) {
    ++count;
    offset += token.size();
  }
  return count;
}

bool contains(const std::string& text, const std::string& token) {
  return text.find(token) != std::string::npos;
}

}  // namespace

int main() {
  using namespace file_open_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/file_open.tsv");
  if (vectors.size() != 22U) return 10;
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    if (vector.name == "append-basic" && !contains(output, "result=ABCDEF")) {
      return 11;
    }
    if (vector.name == "join-prefix" &&
        !contains(output, "result=C:\\GAME\\IMSG.E5")) return 12;
    if (vector.name == "cwd-root" &&
        !contains(output, "result=C:\\GAME\\MARK.E5")) return 13;
    if (vector.name == "relative-root" &&
        !contains(output, "result=.\\IMSG.E5")) return 14;
    if (vector.name == "open-mode-three-read" &&
        (!contains(output, "create:CUR/IMSG.E5:80000000:00000001:00000003:00000080;") ||
         count_trace(output, "create:") != 1U)) return 15;
    if (vector.name == "open-write-seven-failures" &&
        (count_trace(output, "create:") != 7U ||
         !contains(output, "result=00000000"))) return 16;
    if (vector.name == "open-read-fallback-success" &&
        (count_trace(output, "create:") != 8U ||
         !contains(output, "relative:IMSG.E5;") ||
         !contains(output, "result=00000001"))) return 17;
    if (vector.name == "open-existing" &&
        count_trace(output, "create:") != 0U) return 18;
  }

  using namespace caocao::native;
  reset_file_path_state();
  (void)build_game_path_418e90("A", "B");
  if (std::string(build_game_path_418e90(nullptr, "C")) != "A\\BC") return 19;
  return 0;
}
