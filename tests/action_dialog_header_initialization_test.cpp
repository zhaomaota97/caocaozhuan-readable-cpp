#include <action_dialog_header_initialization_fixture.hpp>

#include <string>

int main() {
  using namespace action_dialog_header_initialization_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR
      "/tests/vectors/action_dialog_header_initialization.tsv");
  if (vectors.size() != 4U) return 1;
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto& vector = vectors[index];
    const auto expected =
        "center=" + hex32(vector.parent) + ':' + hex32(vector.anchor) + ';' +
        "get=00000405:" + hex32(vector.header) + ';' +
        "attach=00000e8c:" + hex32(vector.header) + ';' +
        "get=000005b1:" + hex32(vector.first_column) + ';' +
        "get=000003eb:" + hex32(vector.second_column) + ';' +
        "layout=" + hex32(vector.header) + ":00486ca0:" +
        hex32(vector.first_column) + ':' + hex32(vector.second_column) + ';' +
        "send=" + hex32(vector.header) + ":0000130c:00000000:00000000;";
    if (run(vector) != expected) return 10 + static_cast<int>(index);
  }
  return 0;
}
