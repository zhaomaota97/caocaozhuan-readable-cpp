#include "support/autodll_process_notification_fixture.hpp"

#include <array>
#include <iostream>
#include <string>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace autodll_process_notification_test_support;
  const auto vectors = load_vectors(argv[1]);
  if (vectors.size() != 5U) return 3;
  const std::array<std::string, 5> expected = {
      "name=attach result=1 trace=initialize;install; module=305419896 shutdown=0",
      "name=detach-disabled result=1 trace= module=0 shutdown=0",
      "name=detach-enabled-no-hook result=1 trace= module=0 shutdown=1",
      "name=detach-enabled-hook result=1 trace=unhook:17476; module=0 shutdown=1",
      "name=other-reason result=1 trace= module=0 shutdown=0",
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
