#include "support/dialog_session_command_state_fixture.hpp"

#include <iostream>
#include <string>

int main() {
  const auto vectors =
      dialog_session_command_state_test_support::load_vectors(
          std::string(CAOCAO_SOURCE_DIR) + "/tests/vectors/dialog_session_command_state.tsv");
  if (vectors.size() != 4U) return 1;
  for (const auto& vector : vectors) {
    const auto before = dialog_session_command_state_test_support::run(vector);
    for (std::size_t index = 0; index < before.buffer.size(); ++index) {
      const bool command_field = index >= 0x8cU && index < 0x104U;
      const bool command_available = index >= 0x28U && index < 0x37U;
      const bool command_count = index >= 0x108U && index < 0x10cU;
      if (command_field || command_count) {
        if (before.buffer[index] != 0U) return 2;
      } else if (command_available) {
        if (before.buffer[index] != 0xffU) return 3;
      } else {
        const auto expected = static_cast<std::uint8_t>(
            vector.seed + index * 73U + (index >> 3));
        if (before.buffer[index] != expected) return 4;
      }
    }
    std::cout << dialog_session_command_state_test_support::format(before) << '\n';
  }
  return 0;
}
