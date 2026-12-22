#include <action_status_text_display_fixture.hpp>

#include <cstdio>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  const auto vectors =
      action_status_text_display_test_support::load_vectors(argv[1]);
  for (const auto vector : vectors) {
    const auto actual = action_status_text_display_test_support::run(vector);
    if (actual == vector.expected) continue;
    return 1;
  }
  std::puts("PASS action status text display vectors");
  return 0;
}
