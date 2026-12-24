#include "support/autodll_onexit_fixture.hpp"

#include <iostream>
#include <string>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  const auto vectors = autodll_onexit_test_support::load_vectors(argv[1]);
  if (vectors.size() != 12U) {
    std::cerr << "unexpected vector count: " << vectors.size() << '\n';
    return 12;
  }

  if (autodll_onexit_test_support::run(vectors[0]).find(
          "memory-size=allocation:00000008;write=allocation:deadbeef;"
          "state=allocation:00000004;result=deadbeef;") == std::string::npos) {
    return 13;
  }
  if (autodll_onexit_test_support::run(vectors[3]).find(
          "realloc=allocation:00000008:replacement-1;"
          "write=replacement-1+00000004:12345678;"
          "state=replacement-1:00000008;") ==
      std::string::npos) return 14;
  if (autodll_onexit_test_support::run(vectors[4]).find(
          "realloc=allocation:00000080:null;"
          "realloc=allocation:00000050:replacement-2;"
          "write=replacement-2+00000040:23456789;"
          "state=replacement-2:00000044;") ==
      std::string::npos) return 15;
  if (autodll_onexit_test_support::run(vectors[5]).find(
          "realloc=allocation:00000000:null;"
          "realloc=allocation:00000010:replacement-2;") == std::string::npos) {
    return 16;
  }
  if (autodll_onexit_test_support::run(vectors[7]).find(
          "realloc=allocation:00000080:null;"
          "realloc=allocation:00000050:null;write=none;"
          "state=allocation:00000040;result=00000000;") == std::string::npos) {
    return 17;
  }
  if (autodll_onexit_test_support::run(vectors[8]).find(
          "write=replacement-1+00000008:6789abcd;"
          "state=replacement-1:0000000c;") ==
      std::string::npos) return 18;
  return 0;
}
