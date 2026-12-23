#include <dialog_action_query_fixture.hpp>

#include <iostream>
#include <string>

int main(int argc, char** argv) {
  if (argc != 2 && argc != 3) return 2;
  const std::string filter = argc == 3 ? argv[2] : std::string();
  for (const auto& vector : dialog_action_query_test_support::load_vectors(
           argv[1])) {
    if (!filter.empty() && vector.name != filter) continue;
    std::cerr << "start " << vector.name << '\n';
    std::cout << dialog_action_query_test_support::run(vector) << '\n';
  }
  return 0;
}
