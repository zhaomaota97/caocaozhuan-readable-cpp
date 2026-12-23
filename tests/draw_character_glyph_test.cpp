#include "support/draw_character_glyph_fixture.hpp"

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <string>

namespace {

void check(bool condition, int line) {
  if (condition) return;
  std::cerr << "check failed at line " << line << '\n';
  std::exit(1);
}

bool has(const std::string& row, const std::string& fragment) {
  return row.find(fragment) != std::string::npos;
}

}  // namespace

int main() {
  using namespace draw_character_glyph_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/draw_character_glyph.tsv");
  check(vectors.size() == 102U, __LINE__);
  const auto find = [&](const char* name) {
    return std::find_if(vectors.begin(), vectors.end(),
                        [name](const auto& vector) {
                          return vector.name == name;
                        });
  };

  auto vector = find("ascii-41");
  check(vector != vectors.end(), __LINE__);
  const auto ascii = run(*vector);
  check(has(ascii, "name=ascii-41 events=C:11223344:55667788:99aabbcc|"
                   "M:00000007:fffffff9:00000008:00000010:"
                   "00181824242424243c42424242420000"), __LINE__);
  check(!has(ascii, "D2:"), __LINE__);

  vector = find("ascii-20");
  check(vector != vectors.end(), __LINE__);
  const auto space = run(*vector);
  check(has(space, "M:00000007:fffffff9:00000008:00000010:"
                   "00000000000000000000000000000000"), __LINE__);

  vector = find("ascii-7f");
  check(vector != vectors.end(), __LINE__);
  const auto tilde = run(*vector);
  check(has(tilde, "M:00000007:fffffff9:00000008:00000010:"
                   "00000000000000000000000000000000"), __LINE__);

  vector = find("double-8041");
  check(vector != vectors.end(), __LINE__);
  const auto double_8041 = run(*vector);
  check(has(double_8041, "D2:00008041|C:0000000a:0000000b:0000000c|"
                         "M:00000001:00000002:00000010:00000010:"),
        __LINE__);

  vector = find("double-A1A1");
  check(vector != vectors.end(), __LINE__);
  const auto double_a1a1 = run(*vector);
  check(has(double_a1a1, "D2:0000a1a1|C:0000000d:0000000e:0000000f|"
                         "M:00000003:00000004:00000010:00000010:"
                         "46596c7f92a5b8cbdef104172a3d506376899cafc2d5e8fb0e2134475a6d8093"),
        __LINE__);

  vector = find("double-FE41");
  check(vector != vectors.end(), __LINE__);
  const auto double_fe41 = run(*vector);
  check(has(double_fe41, "D2:0000fe41|C:00000010:00000011:00000012|"
                         "M:00000005:00000006:00000010:00000010:"
                         "effb1c3f76cff8ffffb3edffdffff0073e7b7cdfe6ff99bfffc3fdeffe1f6077"),
        __LINE__);

  vector = find("double-stretch-A1A1");
  check(vector != vectors.end(), __LINE__);
  const auto stretched = run(*vector);
  check(has(stretched, "M:00000008:00000009:00000010:00000010:"
                       "cefbfcffb7eff9dffff30c3f7e7ff0e7ff9bbdffc7fff9ff1e637ccffeff81b7"),
        __LINE__);

  vector = find("invalid-low");
  check(vector != vectors.end(), __LINE__);
  check(has(run(*vector),
            "C:00000016:00000017:00000018|U:0000000b:0000000c:"
            "0000001f:00000010"), __LINE__);

  vector = find("invalid-ff-high");
  check(vector != vectors.end(), __LINE__);
  check(has(run(*vector),
            "C:00000019:0000001a:0000001b|U:0000000d:0000000e:"
            "ff000000:00000010"), __LINE__);
  return 0;
}
