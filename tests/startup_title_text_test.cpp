#include <support/startup_title_text_fixture.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <string>

int main() {
  using namespace startup_title_text_test_support;

  std::array<char, 64> fullwidth{};
  caocao::native::format_fullwidth_decimal_42f114(
      fullwidth.data(), 42U);
  const char expected_fullwidth[] = {
      static_cast<char>(0xA2), static_cast<char>(0xB3),
      static_cast<char>(0xA2), static_cast<char>(0xB1), '\0'};
  if (std::memcmp(fullwidth.data(), expected_fullwidth,
                  sizeof(expected_fullwidth)) != 0) {
    return 10;
  }

  std::string vector_path;
  const char vector_suffix[] = {
      't', 'e', 's', 't', 's', '/', 'v', 'e', 'c', 't', 'o', 'r', 's',
      '/', 's', 't', 'a', 'r', 't', 'u', 'p', '_', 't', 'i', 't', 'l',
      'e', '_', 't', 'e', 'x', 't', '.', 't', 's', 'v', '\0'};
  vector_path += vector_suffix;
  const auto vectors = load_vectors(vector_path.c_str());
  if (vectors.size() != 16U) return 11;
  for (const auto& vector : vectors) {
    if (run(vector).empty()) return 12;
  }

  return 0;
}
