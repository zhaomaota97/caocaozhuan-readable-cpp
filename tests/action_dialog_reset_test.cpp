#include <action_dialog_reset_fixture.hpp>

#include <string>

int main() {
  using namespace action_dialog_reset_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_dialog_reset.tsv");
  if (vectors.size() != 4U) return 1;
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto& vector = vectors[index];
    const auto expected = "show=" + hex32(vector.overlay) + ":00000000;"
        "surface=00000010;refresh;configure=00000000:0000001f:00000000;"
        "surface=00000000;parent=" + hex32(vector.overlay) + ':' +
        hex32(vector.game_window) + ';';
    if (run(vector) != expected) return 10 + static_cast<int>(index);
  }
  return 0;
}
