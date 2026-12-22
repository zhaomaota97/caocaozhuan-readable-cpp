#include <action_unit_facing_update_fixture.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  int failures = 0;
  for (const auto& vector :
       action_unit_facing_update_test_support::load_vectors(argv[1])) {
    const auto actual = action_unit_facing_update_test_support::run(vector);
    if (actual == vector.expected) continue;
    std::cerr << vector.name << '\n' << actual << '\n'
              << vector.expected << '\n';
    ++failures;
  }
  return failures == 0 ? 0 : 1;
}
