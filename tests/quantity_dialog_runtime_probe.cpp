#include <quantity_dialog_runtime_fixture.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace quantity_dialog_runtime_test_support;
  for (const auto& vector : load_vectors(argv[1])) {
    const auto output = run(vector);
    std::cout << output.events << "result="
              << format_fixed(static_cast<std::uint32_t>(output.result))
              << " buffer=";
    for (const auto byte : output.buffer) {
      std::cout << std::hex << std::nouppercase << std::setfill('0')
                << std::setw(2) << static_cast<std::uint32_t>(byte);
    }
    std::cout << std::dec << std::endl;
  }
  return 0;
}
