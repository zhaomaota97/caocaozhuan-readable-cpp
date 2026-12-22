#include <support/unit_range_check_fixture.hpp>

#include <cstdint>
#include <iostream>
#include <sstream>
#include <string>
#include <string_view>

namespace {

std::uint64_t fnv1a(std::string_view text) {
  std::uint64_t value = 14695981039346656037ULL;
  for (const auto byte : text) {
    value ^= static_cast<unsigned char>(byte);
    value *= 1099511628211ULL;
  }
  return value;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  const auto vectors = unit_range_check_test_support::load_vectors(argv[1]);
  if (vectors.size() != 10U) return 1;
  std::ostringstream output;
  for (const auto& vector : vectors) {
    output << unit_range_check_test_support::run(vector) << '\n';
  }
  const std::string text = output.str();
  if (text.size() != 808U || fnv1a(text) != 0x0A2CD92CA5137570ULL) {
    std::cerr << text.size() << ' ' << std::hex << fnv1a(text) << std::dec
              << '\n' << text;
    return 1;
  }
  return 0;
}
