#include "startup_credits_splash_fixture.hpp"

#include <exception>
#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    const auto name =
        startup_credits_splash_test_support::load_case_name(argv[1]);
    std::cout << startup_credits_splash_test_support::run_title(name) << '\n';
    std::cout << startup_credits_splash_test_support::run_credits(name) << '\n';
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
