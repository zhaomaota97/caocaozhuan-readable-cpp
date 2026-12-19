#include <support/dialog_session_harness.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       caocao::test_support::load_dialog_session_vectors(argv[1])) {
    caocao::test_support::DialogSessionHarness harness(vector);
    const auto result = harness.run();
    std::cout << caocao::test_support::format_dialog_session_result(
                     vector.name, result)
              << '\n';
  }
  return 0;
}
