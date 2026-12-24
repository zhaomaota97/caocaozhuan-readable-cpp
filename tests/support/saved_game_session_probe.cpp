#include "saved_game_session_fixture.hpp"

#include <cstdlib>
#include <exception>
#include <iomanip>
#include <iostream>

int main(int argc, char** argv) {
  if (argc < 2 || argc > 3) {
    std::cerr << "usage: saved_game_session_probe VECTORS [CASE]\n";
    return 2;
  }
  try {
    const auto vectors = saved_game_session_test_support::load_vectors(argv[1]);
    const std::string selected = argc == 3 ? argv[2] : std::string{};
    for (const auto& vector : vectors) {
      if (!selected.empty() && vector.name != selected) continue;
      std::cout << saved_game_session_test_support::run(vector) << '\n';
      if (std::getenv("CAOCAO_TRACE") != nullptr) {
        std::cerr << saved_game_session_test_support::last_events() << '\n';
      }
      if (std::getenv("CAOCAO_STATE") != nullptr) {
        std::cerr << "CAOCAO_STATE=";
        for (const auto byte : saved_game_session_test_support::last_state()) {
          std::cerr << std::hex << std::nouppercase << std::setfill('0')
                    << std::setw(2) << static_cast<unsigned>(byte);
        }
        std::cerr << std::dec << '\n';
      }
    }
    return 0;
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
