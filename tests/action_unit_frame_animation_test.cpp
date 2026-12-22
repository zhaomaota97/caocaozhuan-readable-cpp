#include <support/action_unit_frame_animation_fixture.hpp>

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
  const auto vectors = action_unit_frame_animation_test_support::load_vectors(
      argv[1]);
  if (vectors.size() != 12U) return 1;

  std::ostringstream output;
  for (const auto& vector : vectors) {
    output << action_unit_frame_animation_test_support::run(vector) << '\n';
  }
  const std::string text = output.str();
  if (text.size() != 62255U || fnv1a(text) != 0x84fb0b5d2a8b5220ULL) {
    std::cerr << text.size() << ' ' << std::hex << fnv1a(text) << std::dec
              << '\n';
    std::cerr << text;
    return 1;
  }
  return 0;
}
