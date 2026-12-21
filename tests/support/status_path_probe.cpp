#include "../support/status_path_fixture.hpp"

#include <fstream>
#include <iostream>
#include <string>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  std::ifstream input(argv[1]);
  if (!input) return 2;
  std::string header;
  std::getline(input, header);
  std::string line;
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    std::cout << status_path_test_support::run(
                     status_path_test_support::load_line(line))
              << '\n';
  }
  return 0;
}
