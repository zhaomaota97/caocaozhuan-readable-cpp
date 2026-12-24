#include <caocao/native/autodll_stack_probe.hpp>

#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>

namespace {

std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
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
    const auto size = parse_hex(line.substr(separator + 1));
    if (caocao::native::run_autodll_stack_probe(size) != size) {
      std::cerr << "AutoDLL stack displacement mismatch for "
                << line.substr(separator + 1) << '\n';
      return 6;
    }
  }
  return 0;
}
