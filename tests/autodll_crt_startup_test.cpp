#include "support/autodll_crt_startup_fixture.hpp"

#include <iostream>
#include <string>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace autodll_crt_startup_test_support;
  const auto vectors = load_vectors(argv[1]);
  if (vectors.size() != 16U) return 3;
  if (run(vectors[0]).find("result=0 trace=ver:0;") == std::string::npos) return 4;
  if (run(vectors[3]).find("trace=ver:1;heap:257;thread:1;checks;command;environment;io:4294967295;terminate-thread;destroy-heap;") == std::string::npos) return 5;
  if (run(vectors[7]).find("platform=2 major=5 minor=1 build=2600 composed=1281 ref=1") == std::string::npos) return 6;
  if (run(vectors[8]).find("trace=notify-empty;destroy-io;terminate-thread;destroy-heap;") == std::string::npos) return 7;
  if (run(vectors[13]).find("record=78563412ffffffff") == std::string::npos) return 8;
  std::cout << "AutoDLL CRT startup tests passed\n";
  return 0;
}
