#include <quantity_dialog_runtime_fixture.hpp>

#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

}  // namespace

int main() {
  using namespace quantity_dialog_runtime_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/quantity_dialog_runtime.tsv");
  if (vectors.size() != 10U) return 1;
  const auto plain = run(vectors[0]);
  if (plain.result != 0 ||
      load_u32(plain, 0x3CU) != vectors[0].flag ||
      contains(plain.events, "render:") ||
      contains(plain.events, "pump:") ||
      !contains(plain.events, "destroy:object=5100000c;")) return 2;
  const auto text = run(vectors[3]);
  if (text.result != -1 ||
      !contains(text.events, "render:text=71000000;") ||
      !contains(text.events, "open:object=51000000:resource=00000143:parent=62000003;")) {
    return 3;
  }
  const auto cleanup = run(vectors[4]);
  if (!contains(cleanup.events, "pump:object=5100000c;") ||
      !contains(cleanup.events, "destroy:object=5100000c;") ||
      load_u32(cleanup, 0x38U) != 0U) return 4;
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    if (output.result != vector.result) return 5;
    if (load_u32(output, 0x3CU) != vector.flag) return 6;
    if (!contains(output.events, "class:object=004b0770;")) return 7;
    if (!contains(output.events, "field:object=" +
                  format_fixed(std::uint32_t{0x004AEB68U} +
                      (vector.class_value & 0xFFU) * 0x28U) + ";")) return 8;
    if (!contains(output.events, "create:object=5100000c:")) return 9;
    if (!contains(output.events, "open:object=51000000:")) return 10;
  }
  return 0;
}
