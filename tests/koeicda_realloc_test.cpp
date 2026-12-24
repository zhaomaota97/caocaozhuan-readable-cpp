#include "support/koeicda_realloc_fixture.hpp"

#include <iostream>
#include <string>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace koeicda_realloc_test_support;
  const auto vectors = load_vectors(argv[1]);
  if (vectors.size() != 15U) {
    std::cerr << "unexpected vector count: " << vectors.size() << '\n';
    return 15;
  }

  if (run(vectors[0]).find("malloc=00000040;result=malloc;") ==
      std::string::npos) return 16;
  if (run(vectors[5]).find(
          "new-handler=00000045:00000001;heap-realloc="
          "00a00000:00000000:input:00000045:yes;") == std::string::npos) {
    return 17;
  }
  if (run(vectors[7]).find(
          "lock=00000004;find=input:00000000;unlock=00000004;"
          "heap-realloc=00a00000:00000000:input:00000050:yes;") ==
      std::string::npos) return 18;
  if (run(vectors[8]).find(
          "resize=region-1:input:00000080:yes;unlock=00000004;"
          "result=input;") == std::string::npos) return 19;
  if (run(vectors[10]).find(
          "small-alloc=00000070:yes;copy=small-alloc<-input:00000070;"
          "find=input:00800000;free-small=region-2:input;") ==
      std::string::npos) return 20;
  if (run(vectors[13]).find(
          "new-handler=00000050:00000001;lock=00000004;"
          "find=input:00000000;unlock=00000004;"
          "heap-realloc=00a00000:00000000:input:00000050:yes;") ==
      std::string::npos) return 21;
  return 0;
}
