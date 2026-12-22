#include <action_dialog_width_query_fixture.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       action_dialog_width_query_test_support::load_vectors(argv[1])) {
    const auto output = action_dialog_width_query_test_support::run(vector);
    std::cout << output.events << "result="
              << action_dialog_width_query_test_support::hex32(
                     static_cast<std::uint32_t>(output.result)) << '\n';
  }
  return 0;
}
