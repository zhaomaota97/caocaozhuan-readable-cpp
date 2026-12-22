#include <list_control_grade_fixture.hpp>

#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

}  // namespace

int main() {
  using namespace list_control_grade_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/list_control_grade.tsv");
  if (vectors.size() != 10U) return 1;
  const auto negative = run(vectors[0]);
  if (negative.result != 0x0100001EU ||
      !contains(negative.events, "format:0048e760")) return 2;
  const auto triangle = run(vectors[2]);
  if (triangle.result != 0x01000075U ||
      !contains(triangle.events, "format:0048e774") ||
      !contains(triangle.events, "query:00000002:00000003")) return 3;
  if (run(vectors[3]).result != 0x01000075U) return 4;
  if (run(vectors[4]).result != 0x0100003DU) return 5;
  if (run(vectors[5]).result != 0x0100005BU) return 6;
  if (run(vectors[6]).result != 0x01000026U) return 7;
  if (run(vectors[7]).result != 0x01000024U) return 8;
  if (run(vectors[8]).result != 0x01000024U) return 9;
  if (run(vectors[9]).result != 0x01000024U) return 10;
  return 0;
}
