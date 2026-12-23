#include <session_unit_detail_refresh_fixture.hpp>

#include <exception>
#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    for (const auto& vector :
         session_unit_detail_refresh_test_support::load_vectors(argv[1])) {
      std::cout << session_unit_detail_refresh_test_support::run(vector)
                << '\n';
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
