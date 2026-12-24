#include "support/autodll_realloc_fixture.hpp"

#include <iostream>
#include <string>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  const auto vectors = autodll_realloc_test_support::load_vectors(argv[1]);
  if (vectors.size() != 16U) {
    std::cerr << "unexpected vector count: " << vectors.size() << '\n';
    return 16;
  }

  if (autodll_realloc_test_support::run(vectors[0]).find(
          "malloc=00000040;result=malloc;") == std::string::npos) return 17;
  if (autodll_realloc_test_support::run(vectors[1]).find(
          "free=input;result=null;") == std::string::npos) return 18;
  if (autodll_realloc_test_support::run(vectors[2]).find(
          "heap-realloc=00a00000:00000000:input:00000045:yes;"
          "result=realloc;") == std::string::npos) return 19;
  if (autodll_realloc_test_support::run(vectors[5]).find(
          "new-handler=00000045:00000001;heap-realloc="
          "00a00000:00000000:input:00000045:yes;") == std::string::npos) {
    return 20;
  }
  if (autodll_realloc_test_support::run(vectors[7]).find(
          "lock=00000004;find=input:00000000;unlock=00000004;"
          "heap-realloc=00a00000:00000000:input:00000050:yes;") ==
      std::string::npos) return 21;
  if (autodll_realloc_test_support::run(vectors[8]).find(
          "resize=region-1:input:00000080:yes;unlock=00000004;"
          "result=input;") == std::string::npos) return 22;
  if (autodll_realloc_test_support::run(vectors[9]).find(
          "small-alloc=00000070:yes;copy=small-alloc<-input:00000070;"
          "find=input:00800000;free-small=region-2:input;") ==
      std::string::npos) return 23;
  if (autodll_realloc_test_support::run(vectors[11]).find(
          "small-alloc=00000070:no;heap-alloc=00a00000:00000000:00000070:yes;"
          "copy=heap-alloc<-input:00000070;") == std::string::npos) return 24;
  if (autodll_realloc_test_support::run(vectors[12]).find(
          "free-small=null:input;unlock=00000004;"
          "heap-realloc=00a00000:00000000:input:00000070:no;result=null;") ==
      std::string::npos) return 25;
  if (autodll_realloc_test_support::run(vectors[13]).find(
          "unlock=00000004;heap-realloc=00a00000:00000000:input:00000050:no;"
          "new-handler=00000050:00000001;lock=00000004;") ==
      std::string::npos) return 26;
  return 0;
}
