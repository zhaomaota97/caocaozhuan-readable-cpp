#include "support/autodll_autosave_hook_fixture.hpp"

#include <iostream>
#include <string>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace autodll_autosave_hook_test_support;
  const auto vectors = load_vectors(argv[1]);
  if (vectors.size() != 4U) return 3;
  if (run(vectors[0]).find("continuation=0 trace= first=eeee") == std::string::npos) return 4;
  if (run(vectors[1]).find("continuation=1 trace= first=eeee") == std::string::npos) return 5;
  if (run(vectors[2]).find("continuation=1 trace=callback:8:556677880beeeeeeeeee0deeeeeeeeee:566677880f; first=112233440aeeeeeeeeee0ceeeeeeeeee second=122233440e") == std::string::npos) return 6;
  std::cout << "AutoDLL autosave hook tests passed\n";
  return 0;
}
