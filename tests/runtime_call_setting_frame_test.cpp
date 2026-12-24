#include "runtime_call_setting_frame_fixture.hpp"

#include <exception>
#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    const auto vectors =
        runtime_call_setting_frame_test_support::load_vectors(argv[1]);
    if (vectors.empty()) return 3;
    for (const auto& vector : vectors) {
      const auto result = runtime_call_setting_frame_test_support::run(vector);
      if (!result.frame_matches ||
          result.callback_result != vector.callback_value ||
          result.capture.accumulator != result.callback_result ||
          result.capture.selected_value !=
              runtime_call_setting_frame_test_support::expected_selected(
                  vector.call_type)) {
        std::cerr << "CallSettingFrame mismatch for " << vector.name << '\n';
        return 4;
      }
    }
    std::cout << "PASS: " << vectors.size()
              << " call-setting-frame vectors execute\n";
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
