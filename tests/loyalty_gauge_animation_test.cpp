#include <support/loyalty_gauge_animation_fixture.hpp>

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
  const auto vectors =
      loyalty_gauge_animation_test_support::load_vectors(argv[1]);
  if (vectors.size() != 28U) return 1;
  std::ostringstream snapshots;
  for (const auto& vector : vectors) {
    const auto output = loyalty_gauge_animation_test_support::run(vector);
    const auto expected = " current=" +
        loyalty_gauge_animation_test_support::hex8(vector.expected) +
        " events=";
    if (output.find(expected) == std::string::npos) {
      std::cerr << "loyalty gauge mismatch: " << output << '\n';
      return 1;
    }
    snapshots << output << '\n';
  }
  const auto text = snapshots.str();
  if (text.size() != 12912U || fnv1a(text) != 0x229B9608056BD2A8ULL) {
    std::cerr << text.size() << ' ' << std::hex << fnv1a(text) << std::dec
              << '\n' << text;
    return 1;
  }
  return 0;
}
