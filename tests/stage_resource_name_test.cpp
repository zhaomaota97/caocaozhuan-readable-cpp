#include <stage_resource_name_fixture.hpp>

int main() {
  using namespace stage_resource_name_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/stage_resource_name.tsv");
  if (vectors.size() != 11U) return 1;
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    if (run(vectors[index]) != format_bytes(vectors[index].expected)) {
      return 10 + static_cast<int>(index);
    }
  }
  return 0;
}
