#include <support/dialog_flow_harness.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       caocao::test_support::load_flow_vectors(argv[1])) {
    caocao::test_support::FlowHarness harness(vector);
    std::cout << caocao::test_support::format_flow_result(
                     vector.name, harness.run())
              << '\n';
  }
  return 0;
}
