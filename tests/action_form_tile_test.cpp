#include "support/action_form_tile_fixture.hpp"

#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

std::size_t count(const std::string& text, const std::string& part) {
  std::size_t result = 0U;
  for (std::size_t offset = 0U;
       (offset = text.find(part, offset)) != std::string::npos;
       offset += part.size()) {
    ++result;
  }
  return result;
}

}  // namespace

int main() {
  const auto vectors = action_form_tile_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_form_tile.tsv");
  if (vectors.size() != 11U) return 10;

  const auto first = action_form_tile_test_support::run(vectors[0]);
  if (!contains(first, "lookup:object=004ae4a8:offset=00000900:") ||
      !contains(first,
          "draw:x=00000000:y=00000038:width=00000030:height=00000030:") ||
      count(first, "retain;") != 1U || count(first, "release;") != 1U) {
    return 11;
  }

  const auto truncation = action_form_tile_test_support::run(vectors[1]);
  if (!contains(truncation,
      "lookup:object=004ae4a8:offset=0000b400:")) return 12;

  const auto negative_small = action_form_tile_test_support::run(vectors[2]);
  if (!contains(negative_small, "camera-x:result=fffffffe;") ||
      !contains(negative_small, "camera-y:result=ffffffa0;") ||
      !contains(negative_small,
          "lookup:object=004ae4a8:offset=ffff8200:")) return 13;

  const auto negative_cells = action_form_tile_test_support::run(vectors[3]);
  if (!contains(negative_cells,
      "lookup:object=004ae4a8:offset=fffa7200:")) return 14;

  const auto zero_width = action_form_tile_test_support::run(vectors[6]);
  if (!contains(zero_width, "offset=00002d00:")) return 15;

  const auto high_width = action_form_tile_test_support::run(vectors[7]);
  if (!contains(high_width, "offset=00090000:")) return 16;

  const auto negative_draw = action_form_tile_test_support::run(vectors[5]);
  if (!contains(negative_draw, "draw:x=ffffffa0:y=fffffee8:")) return 17;

  for (const auto& vector : vectors) {
    const auto output = action_form_tile_test_support::run(vector);
    if (!contains(output, "name=" + vector.name + " events=") ||
        count(output, "camera-x:") != 1U ||
        count(output, "camera-y:") != 1U ||
        count(output, "lookup:") != 1U ||
        count(output, "draw:") != 1U) return 18;
  }
  return 0;
}
