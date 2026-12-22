#include <text_dialog_dispatch_fixture.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace text_dialog_dispatch_test_support;
  for (const auto& vector : load_vectors(argv[1])) {
    const auto output = run(vector);
    std::cout << output.events << "result=" << fixed(output.result) << '\n';
  }
  return 0;
}
