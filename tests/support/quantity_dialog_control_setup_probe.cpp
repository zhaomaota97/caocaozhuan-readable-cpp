#include <quantity_dialog_control_setup_fixture.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace quantity_dialog_control_setup_test_support;
  for (const auto& vector : load_setup_vectors(argv[1])) {
    const auto output = run_setup(vector);
    std::cout << output.events << "result=" << fixed(output.result)
              << " buffer=" << buffer_hex(output.buffer) << '\n';
  }
  return 0;
}
