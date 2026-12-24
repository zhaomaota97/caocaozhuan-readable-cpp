#include "support/koeicda_thread_record_fixture.hpp"

#include <iostream>
#include <string>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace koeicda_thread_record_test_support;
  const auto vectors = load_vectors(argv[1]);
  if (vectors.size() != 8U) {
    std::cerr << "unexpected vector count: " << vectors.size() << '\n';
    return 8;
  }
  if (run(vectors[0]).find('|') == std::string::npos) return 9;
  if (run(vectors[1]).find(
          "free=owned-0;free=owned-1;free=owned-2;free=owned-3;"
          "free=owned-4;free=owned-5;free=initializer;lock=13;unlock=13;"
          "lock=12;unlock=12;free=record;") == std::string::npos) {
    return 10;
  }
  if (run(vectors[3]).find(
          "free=null;lock=13;unlock=13;") == std::string::npos) {
    return 11;
  }
  if (run(vectors[4]).find(
          "free=record;temporary=ffffffff;locale=00000000:00000000:"
          "00000000:00000000:00000000:00000000;") ==
      std::string::npos) return 12;
  if (run(vectors[5]).find(
          "lock=12;release-locale=locale;unlock=12;free=record;"
          "temporary=00000000;locale=00000000:00000000:00000000:"
          "00000000:00000000:00000006;") == std::string::npos) return 13;
  if (run(vectors[6]).find(
          "release-locale=") != std::string::npos) return 14;
  for (const auto& vector : vectors) {
    if (run(vector).empty()) return 15;
  }
  return 0;
}
