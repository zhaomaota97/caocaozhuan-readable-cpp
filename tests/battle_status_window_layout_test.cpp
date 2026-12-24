#include <battle_status_window_layout_fixture.hpp>

#include <iostream>
#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

}  // namespace

int main() {
  using namespace battle_status_window_layout_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/battle_status_window_layout.tsv");
  if (vectors.size() != 10U) return 1;

  const auto empty = run(vectors[0]);
  if (!contains(empty, "result=00000064:0000003c events=") ||
      !contains(empty, "c:00000000/") ||
      !contains(empty, "i:0000000f:00000000:00000000:00000000:00000000:ffffffff:00000020:ffffffff:00000000/") ||
      !contains(empty, "g/G:00000000:00000000:0000012c:00000014/") ||
      !contains(empty, "b:00000003:00000000/") ||
      contains(empty, "b:00000001:00000001/") ||
      contains(empty, "z/")) return 2;

  const auto five = run(vectors[1]);
  if (!contains(five, "b:00000003:00000000/") ||
      contains(five, "b:00000001:00000001/") ||
      contains(five, "z/") || !contains(five, "p:00006000:00000000:00000000:")) {
    return 3;
  }

  const auto capacity = run(vectors[2]);
  if (!contains(capacity, "b:00000001:00000001/") ||
      !contains(capacity, "result=00000064:0000012c events=") ||
      !contains(capacity, "p:00006000:00000000:00000000:00000190:00000258:0000000e/")) {
    return 4;
  }

  const auto minimum = run(vectors[3]);
  if (!contains(minimum, "result=00000064:0000003c events=") ||
      !contains(minimum, "p:00006000:00000000:00000000:00000190:00000104:0000000e/")) {
    return 5;
  }

  const auto right = run(vectors[4]);
  if (!contains(right, "result=0000003c:00000028 events=") ||
      !contains(right, "ct:00000df0:000000d2/") ||
      !contains(right, "p:00006000:00000df5:000000d8:00000000:00000000:0000000d/")) {
    return 6;
  }

  const auto bottom = run(vectors[5]);
  if (!contains(bottom, "result=00000028:00000000 events=") ||
      !contains(bottom, "ct:00000278:00000109/") ||
      !contains(bottom, "p:00006000:00000278:00000109:00000000:00000000:0000000d/")) {
    return 7;
  }

  const auto clamped = run(vectors[6]);
  if (!contains(clamped, "ct:00000000:00000000/") ||
      !contains(clamped, "p:00006000:00000000:00000000:00000000:00000000:0000000d/")) {
    return 8;
  }

  const auto failedRect = run(vectors[7]);
  if (!contains(failedRect, "result=unstable events=") ||
      contains(failedRect, "b:") || !contains(failedRect, "z/")) return 9;

  const auto signedGrids = run(vectors[8]);
  if (!contains(signedGrids, "result=00000032:0000003c events=") ||
      !contains(signedGrids, "ct:000000a0:00000000/") ||
      !contains(signedGrids, "p:00006000:000000c0:00000007:00000000:00000000:0000000d/")) {
    return 10;
  }

  const auto wrapping = run(vectors[9]);
  if (!contains(wrapping, "result=80000004:fffffffb events=") ||
      !contains(wrapping, "p:00006000:00000000:00000000:80000018:0000000f:0000000e/")) {
    return 11;
  }

  for (const auto& vector : vectors) {
    const auto output = run(vector);
    if (!contains(output, "name=" + vector.name + " result=")) {
      std::cerr << vector.name << " malformed output\n";
      return 12;
    }
  }
  return 0;
}
