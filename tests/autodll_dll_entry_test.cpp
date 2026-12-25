#include "support/autodll_dll_entry_fixture.hpp"

#include <iostream>
#include <string>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace autodll_dll_entry_test_support;
  const auto vectors = load_vectors(argv[1]);
  if (vectors.size() != 14U) return 3;
  if (run(vectors[0]).find("result=0 ref=0 trace=") == std::string::npos) return 4;
  if (run(vectors[1]).find("trace=process:0;init:0;callback:0;") == std::string::npos) return 5;
  if (run(vectors[7]).find("trace=callback:1;init:1;process:1;init:0;") == std::string::npos) return 6;
  if (run(vectors[11]).find("trace=process:3;init:3;") == std::string::npos) return 7;
  if (run(vectors[12]).find("trace=process:4;") == std::string::npos) return 8;
  std::cout << "AutoDLL DLL entry tests passed\n";
  return 0;
}
