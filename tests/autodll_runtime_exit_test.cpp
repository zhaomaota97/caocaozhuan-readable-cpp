#include "support/autodll_runtime_exit_fixture.hpp"

#include <array>
#include <iostream>
#include <string>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace autodll_runtime_exit_test_support;
  const auto vectors = load_vectors(argv[1]);
  if (vectors.size() != 4U) return 3;
  const std::array<std::string, 4> expected = {
      "name=no-runtime-module trace=module:mscoree.dll;exit:42;",
      "name=no-cor-exit trace=module:mscoree.dll;"
      "module-value:305419896;procedure:CorExitProcess;exit:4294967295;",
      "name=managed-exit trace=module:mscoree.dll;"
      "module-value:305419896;procedure:CorExitProcess;managed:305419896;"
      "exit:305419896;",
      "name=zero-exit trace=module:mscoree.dll;"
      "module-value:305419896;procedure:CorExitProcess;managed:0;exit:0;",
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
