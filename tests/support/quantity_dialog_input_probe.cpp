#include <quantity_dialog_input_fixture.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 3) return 2;
  using namespace quantity_dialog_input_test_support;
  for (const auto& vector : load_update_vectors(argv[1])) {
    const auto output = run_update(vector);
    std::cout << output.events << " buffer=" << buffer_hex(output.buffer)
              << '\n';
  }
  for (const auto& vector : load_route_vectors(argv[2])) {
    const auto output = run_route(vector);
    std::cout << output.events << "result=" << fixed(output.result) << '\n';
  }
  return 0;
}
