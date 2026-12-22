#include <dialog_pause_reveal_fixture.hpp>

#include <exception>
#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    const auto vectors =
        dialog_pause_reveal_test_support::load_vectors(argv[1]);
    if (vectors.empty()) return 1;
    for (const auto& vector : vectors) {
      const auto snapshot =
          dialog_pause_reveal_test_support::run(vector);
      if (snapshot.empty()) return 1;
    }
    std::cout << "PASS: " << vectors.size()
              << " dialog pause reveal vectors execute\n";
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
