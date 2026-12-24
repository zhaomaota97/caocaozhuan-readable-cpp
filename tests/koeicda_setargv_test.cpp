#include "support/koeicda_setargv_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace koeicda_setargv_test_support;
  const auto vectors = load_vectors(argv[1]);
  if (vectors.size() != 9U) {
    std::cerr << "unexpected vector count: " << vectors.size() << '\n';
    return 3;
  }
  const auto supplied = run(vectors[0]);
  if (supplied.find("module:null:260;measure;alloc:24;"
                    "materialize;") == std::string::npos) {
    std::cerr << supplied << '\n';
    return 4;
  }
  if (run(vectors[2]).find("module:null:260;measure;alloc:25;") ==
      std::string::npos) {
    return 5;
  }
  if (run(vectors[4]).find("result=-1 mb=1 app=0") == std::string::npos) {
    return 6;
  }
  return 0;
}
