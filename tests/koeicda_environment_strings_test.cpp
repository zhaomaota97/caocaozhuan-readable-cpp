#include "support/koeicda_environment_strings_fixture.hpp"

#include <iostream>
#include <string>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace koeicda_environment_strings_test_support;
  const auto vectors = load_vectors(argv[1]);
  if (vectors.size() != 11U) {
    std::cerr << "unexpected vector count: " << vectors.size() << '\n';
    return 3;
  }
  if (run(vectors[0]).find("trace=get-wide;wide-size:9;alloc:9;"
                           "wide-convert:9;free-wide;"
                           " result=413d3100423d320000 mode=1") ==
      std::string::npos) {
    return 4;
  }
  if (run(vectors[1]).find("trace=get-wide;last-error:120;get-ansi;"
                           "alloc:9;free-ansi;"
                           " result=413d3100423d320000 mode=2") ==
      std::string::npos) {
    return 5;
  }
  if (run(vectors[2]).find("last-error:5;get-ansi;alloc:9;free-ansi;"
                           " result=413d3100423d320000 mode=0") ==
      std::string::npos) {
    return 6;
  }
  if (run(vectors[6]).find("trace= result=null mode=3") ==
      std::string::npos) {
    return 7;
  }
  if (run(vectors[8]).find("alloc:9;wide-convert:9;release-converted;"
                           "free-wide; result=null mode=1") ==
      std::string::npos) {
    return 8;
  }
  if (run(vectors[10]).find("get-ansi;alloc:9;free-ansi;"
                            " result=null mode=2") == std::string::npos) {
    return 9;
  }
  return 0;
}
