#include "support/action_dialog_commands_fixture.hpp"

#include <caocao/native/action_availability.hpp>
#include <caocao/native/action_list.hpp>
#include <caocao/native/dialog_stack.hpp>
#include <caocao/native/rich_edit_message_helpers.hpp>

#include <string>

int main() {
  caocao::native::reset_action_dialog_command_dependencies();
  const auto& defaults = caocao::native::action_dialog_command_dependencies();
  if (defaults.lookup_identity != &caocao::native::lookup_action_record ||
      defaults.draw_action_image != &caocao::native::open_row_dialog ||
      defaults.play_click_sound != &caocao::native::play_fixed_click_sound ||
      defaults.availability != &caocao::native::action_availability_value) {
    return 9;
  }

  const auto vectors = action_dialog_commands_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_dialog_commands.tsv");
  if (vectors.size() != 7U) return 10;
  for (const auto& vector : vectors) {
    const auto output = action_dialog_commands_test_support::run(vector);
    if (output.find("name=" + vector.name) == std::string::npos ||
        output.find(" trace=") == std::string::npos ||
        output.find(" object=") == std::string::npos) {
      return 11;
    }
  }
  return 0;
}
