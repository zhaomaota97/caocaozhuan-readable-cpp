#include "support/autodll_autosave_configuration_fixture.hpp"

#include <iostream>
#include <string>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace autodll_autosave_configuration_test_support;
  const auto vectors = load_vectors(argv[1]);
  if (vectors.size() != 8U) return 3;
  if (run(vectors[0]).find("trace=module:0; path= fast=0 hot=0 delay=0") ==
      std::string::npos) return 4;
  if (run(vectors[1]).find("trace=module:17; path=4175746f444c4c2e646c6c") ==
      std::string::npos) return 5;
  if (run(vectors[2]).find(
          "path=433a5c47616d655c62696e5c4175746f444c4c2e696e69 fast=1 "
          "hot=32 delay=10 autosave=1 slot=8") == std::string::npos) return 6;
  if (run(vectors[4]).find(" fast=1 hot=4660 delay=250 autosave=1 slot=9") ==
      std::string::npos) return 7;
  if (run(vectors[6]).find(" slot=9") == std::string::npos) return 8;
  std::cout << "AutoDLL autosave configuration tests passed\n";
  return 0;
}
