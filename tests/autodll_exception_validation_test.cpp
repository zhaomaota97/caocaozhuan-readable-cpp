#include "support/autodll_exception_validation_fixture.hpp"

#include <iostream>
#include <string>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace autodll_exception_validation_test_support;
  const auto vectors = load_vectors(argv[1]);
  if (vectors.size() != 15U) return 3;
  if (run(vectors[0]).find("trace= result=0") == std::string::npos) return 4;
  if (run(vectors[2]).find("trace=ctx; result=1") == std::string::npos) return 5;
  if (run(vectors[6]).find("trace=ctx; result=1 cache=0 count=1") ==
      std::string::npos) return 6;
  if (run(vectors[7]).find("trace=ctx;exchange;exchange; result=1 "
                           "cache=0,1000 count=2") == std::string::npos) return 7;
  if (run(vectors[11]).find("result=0 cache= count=0") == std::string::npos) {
    return 8;
  }
  if (run(vectors[13]).find("result=1 cache=0 count=1") ==
      std::string::npos) return 9;
  std::cout << "AutoDLL exception validation tests passed\n";
  return 0;
}
