#include "support/surface_rectangle_fixture.hpp"

#include <algorithm>
#include <string>

namespace {

bool has_rectangle(const std::string& row, const char* rectangle) {
  return row.find(rectangle) != std::string::npos;
}

int check(const std::string& row, const char* rectangle) {
  return has_rectangle(row, rectangle) ? 0 : 1;
}

}  // namespace

int main() {
  using namespace surface_rectangle_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/surface_rectangle.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(),
                          [name](const auto& vector) {
                            return vector.name == name;
                          });
    };
    const auto solid = find("solid-basic");
    if (solid == vectors.end() || check(run(*solid),
        "rect=00000002,00000003,00000005,00000003")) return 10;
    const auto clipped = find("solid-clipped");
    if (clipped == vectors.end() || check(run(*clipped),
        "rect=00000001,00000002,00000007,00000005")) return 11;
    const auto dispatch_solid = find("dispatch-solid");
    if (dispatch_solid == vectors.end() || check(run(*dispatch_solid),
        "rect=00000005,00000005,00000007,00000004")) return 12;
    const auto dispatch_outline = find("dispatch-outline");
    if (dispatch_outline == vectors.end() || check(run(*dispatch_outline),
        "rect=00000005,00000005,00000008,00000005")) return 13;
    const auto invalid = find("dispatch-invalid");
    if (invalid == vectors.end() || check(run(*invalid),
        "rect=00000000,00000000,00000000,00000000")) return 14;
  } catch (const std::exception&) {
    return 20;
  }
  return 0;
}
