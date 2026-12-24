#include "support/koeicda_exit_fixture.hpp"

#include <array>
#include <iostream>
#include <string>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace koeicda_exit_test_support;
  const auto vectors = load_vectors(argv[1]);
  if (vectors.size() != 7U) return 3;
  const std::array<std::string, 7> expected = {
      "name=normal-exit trace=lock:8;handler3;handler2;handler1;handler0;"
      "early;late;exit:42; mode=1 started=1 retained=0 cursor=-1",
      "name=no-handlers trace=lock:8;early;late;exit:0; mode=1 started=1 "
      "retained=0 cursor=-1",
      "name=skip-handlers trace=lock:8;late;exit:127; mode=1 started=1 "
      "retained=0 cursor=4",
      "name=retain-lock trace=lock:8;handler2;handler0;early;late;"
      "unlock:8; mode=0 started=1 retained=1 cursor=-1",
      "name=already-terminating trace=lock:8;get-process;terminate:current:"
      "305419896;handler3;handler0;early;late;exit:305419896; mode=1 "
      "started=1 retained=0 cursor=-1",
      "name=nonzero-mode trace=lock:8;late;unlock:8; mode=2 started=1 "
      "retained=1 cursor=4",
      "name=sparse-handlers trace=lock:8;handler2;handler0;early;late;"
      "exit:1; mode=1 started=1 retained=0 cursor=-1",
  };
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto actual = run(vectors[index]);
    if (actual != expected[index]) {
      std::cerr << "vector " << vectors[index].name << "\nexpected: "
                << expected[index] << "\nactual:   " << actual << '\n';
      return 4;
    }
  }
  return 0;
}
