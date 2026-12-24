#include <battle_status_row_render_fixture.hpp>

#include <iostream>
#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

}  // namespace

int main() {
  using namespace battle_status_row_render_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/battle_status_row_render.tsv");
  if (vectors.size() != 12U) return 1;

  const auto empty = run(vectors[0]);
  if (!contains(empty, "r:00000000/p/") ||
      contains(empty, "q:00000000:")) return 2;

  const auto name0 = run(vectors[1]);
  if (!contains(name0, "q:00000000:00000001/w:00000000/") ||
      !contains(name0, "r:00000000/p/") ||
      !contains(name0, "w:00000000/n:00000000/") ||
      !contains(name0, "id:00009000:00000007:00006000:00000041:0000001c:") ||
      !contains(name0,
                "d:4865726f:00008024:00000051:00000020:00000045:00000028/")) {
    return 3;
  }

  const auto name1 = run(vectors[2]);
  if (!contains(name1, "d:4865726f:00008026:")) return 4;
  const auto name2 = run(vectors[3]);
  if (!contains(name2, "d:4865726f:00008025:")) return 5;
  const auto name3 = run(vectors[4]);
  if (!contains(name3, "d:4865726f:00008024:")) return 6;

  const auto class0 = run(vectors[5]);
  if (!contains(class0, "c/d:436176616c:") ||
      !contains(class0, "d:436176616c:00008024:00000045:")) return 7;
  const auto class1 = run(vectors[6]);
  if (!contains(class1, "d:436176616c:00008026:")) return 8;

  const auto noVirtual = run(vectors[7]);
  if (!contains(noVirtual, "v54/s/") ||
      contains(noVirtual, "v20:")) return 9;
  const auto nonzeroVirtual = run(vectors[8]);
  if (!contains(nonzeroVirtual, "v54/v20:0000000a/s/") ||
      contains(nonzeroVirtual, "tc:")) return 10;

  const auto grey = run(vectors[9]);
  if (!contains(grey, "v54/v20:00000005/tc:00000080/s/") ||
      !contains(grey, "d:323535:00008025:")) return 11;

  const auto mixed = run(vectors[10]);
  if (!contains(mixed, "id:00000000:000000fe:00006000:fffffff1:") ||
      !contains(mixed, "d:4865726f:00008024:00000001:fffffff0:") ||
      !contains(mixed, "d:436176616c:00008026:") ||
      !contains(mixed, "tc:00000080/") ||
      !contains(mixed, "d:323535:00008025:")) return 12;

  const auto widthWrap = run(vectors[11]);
  if (!contains(widthWrap, "d:436176616c:00008024:7ffffff5:") ||
      !contains(widthWrap, "d:4865726f:00008024:70000001:")) return 13;

  for (const auto& vector : vectors) {
    const auto output = run(vector);
    if (!contains(output, "name=" + vector.name + " events=")) {
      std::cerr << vector.name << " malformed output\n";
      return 14;
    }
  }
  return 0;
}
