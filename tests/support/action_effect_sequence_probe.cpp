#include "action_effect_sequence_fixture.hpp"
#include <cstdint>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
namespace {
std::vector<std::uint8_t> bytes(const std::string& text) {
  std::vector<std::uint8_t> result;
  std::istringstream stream(text);
  std::string item;
  while (std::getline(stream, item, ',')) {
    if (!item.empty()) result.push_back(
        static_cast<std::uint8_t>(std::stoul(item, nullptr, 16)));
  }
  return result;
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
    std::string name, ids, effects, fail;
    std::getline(fields, name, '\t');
    std::getline(fields, ids, '\t');
    std::getline(fields, effects, '\t');
    std::getline(fields, fail, '\t');
    std::cout << action_effect_sequence_test_support::snapshot(
        name, bytes(ids), bytes(effects),
        static_cast<std::uint8_t>(std::stoul(fail, nullptr, 16))) << '\n';
  }
  return 0;
}
