#include <battle_status_action_list_fixture.hpp>

#include <iostream>
#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

}  // namespace

int main() {
  using namespace battle_status_action_list_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/battle_status_action_list.tsv");
  if (vectors.size() != 6U) {
    std::cerr << "expected 6 vectors, got " << vectors.size() << "\n";
    return 1;
  }

  const auto inactive = run(vectors[0]);
  if (!contains(inactive, "m:00001009:00000000:00000000/") ||
      !contains(inactive, "c:s/1/") || !contains(inactive, "v:00000033/") ||
      contains(inactive, "uc/") || !contains(inactive, "at/") ||
      !contains(inactive, "lay/")) return 2;

  const auto active = run(vectors[1]);
  if (!contains(active, "al:00000003:00000000:00000001:00000002/") ||
      !contains(active, "rc/") || contains(active, "m:00001009:")) return 3;

  const auto selected = run(vectors[2]);
  if (!contains(selected, "uc/") || !contains(selected, "t:00000000:000000ff/") ||
      !contains(selected, "a:00000000:00000000/") ||
      !contains(selected, "a:00000001:00000004/") ||
      !contains(selected, "w:") || !contains(selected, "sp:000095cd:00000000:00009701:")) {
    std::cerr << selected << "\n";
    return 4;
  }

  const auto neighbors = run(vectors[3]);
  if (!contains(neighbors, "t:00000000:00000004/") ||
      !contains(neighbors, "t:00000001:000000ff/") ||
      !contains(neighbors, "c:o:004b2ce0/") ||
      !contains(neighbors, "l:00000008/") ||
      !contains(neighbors, "a:00000000:00000000/")) return 5;

  const auto boundary = run(vectors[4]);
  if (!contains(boundary, "b:00000043:00000001/") ||
      !contains(boundary, "a:00000000:00000043/")) return 6;

  const auto fields = run(vectors[5]);
  if (!contains(fields, "f/f/") ||
      !contains(fields, "w:22222222:11111111:a5a5a5a5/") ||
      !contains(fields, "fields=22222222:11111111:a5a5a5a5")) return 7;

  for (const auto& vector : vectors) {
    const auto output = run(vector);
    if (!contains(output, "name=" + vector.name + " result=")) {
      std::cerr << vector.name << " malformed output\n";
      return 8;
    }
  }
  return 0;
}
