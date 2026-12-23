#include "action_dispatch_initialization_fixture.hpp"
#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
namespace {
std::uint8_t hex(const std::string& value) {
  return static_cast<std::uint8_t>(std::stoul(value, nullptr, 16));
}
}  // namespace
int main(int argc, char** argv) {
  if (argc != 2) return 2;
  std::ifstream stream(argv[1]);
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream fields(line);
    std::array<std::string, 8> columns{};
    for (auto& column : columns) std::getline(fields, column, '\t');
    std::cout << action_dispatch_initialization_test_support::snapshot(
        columns[0], hex(columns[1]), hex(columns[2]), hex(columns[3]),
        hex(columns[4]), hex(columns[5]), hex(columns[6]), hex(columns[7]))
              << '\n';
  }
  return 0;
}
