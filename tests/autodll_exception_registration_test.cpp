#include <caocao/native/autodll_exception_registration.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iostream>
#include <string>

namespace {

std::string bytes_as_hex(const void* function, std::size_t size) {
  constexpr char digits[] = "0123456789abcdef";
  const auto* bytes = static_cast<const std::uint8_t*>(function);
  std::string output(size * 2U, '0');
  for (std::size_t index = 0; index < size; ++index) {
    output[index * 2U] = digits[bytes[index] >> 4U];
    output[index * 2U + 1U] = digits[bytes[index] & 0x0FU];
  }
  return output;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  std::ifstream stream(argv[1]);
  if (!stream) return 3;
  std::string header;
  if (!std::getline(stream, header)) return 4;
  std::string line;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto separator = line.find('\t');
    if (separator == std::string::npos) return 5;
    const auto name = line.substr(0, separator);
    const auto expected = line.substr(separator + 1);
    std::string actual;
    if (name == "seh_prolog_autodll") {
      actual = bytes_as_hex(
          reinterpret_cast<const void*>(&caocao::native::seh_prolog_autodll),
          expected.size() / 2U);
    } else if (name == "seh_epilog_autodll") {
      actual = bytes_as_hex(
          reinterpret_cast<const void*>(&caocao::native::seh_epilog_autodll),
          expected.size() / 2U);
    } else {
      return 6;
    }
    if (actual != expected) {
      std::cerr << "AutoDLL SEH bytes mismatch for " << name << '\n';
      std::cerr << "actual:   " << actual << '\n';
      std::cerr << "expected: " << expected << '\n';
      return 7;
    }
  }
  return 0;
}
