#include "support/sequence_status_handler_fixture.hpp"

#include <caocao/native/action_command_handlers.hpp>
#include <caocao/native/action_status_selection.hpp>
#include <caocao/native/sequence_candidate_tables.hpp>
#include <caocao/native/sequence_command_dispatch.hpp>

#include <string>

int main() {
  using namespace sequence_status_handler_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/sequence_status_handler.tsv");
  if (vectors.size() != 10U) return 10;
  for (const auto& vector : vectors) {
    const auto low_word = vector.selector_result & 0xFFFFU;
    std::string expected = "name=" + vector.name + " result=";
    expected += low_word == 0x8000U ? "00000005" : "00000001";
    expected += " events=select:object=" + hex32(vector.receiver) +
        ":selector=00000009:result=" +
        hex32(vector.selector_result) + ";";
    if (low_word == 0xFFU) {
      expected += "status:object=004b0770:value=000000ff;"
                  "destroy:object=004b69b8;";
    } else if (low_word != 0x8000U) {
      expected += "track:object=004b69b8:track=" +
          hex32(low_word + 2U) + ";";
    }
    if (run(vector) != expected) return 11;
  }
  caocao::native::reset_sequence_command_dispatch_dependencies();
  if (caocao::native::sequence_command_dispatch_dependencies()
          .handlers[0x24U - 2U] !=
      &caocao::native::select_sequence_status) {
    return 12;
  }
  const auto& handlers =
      caocao::native::sequence_command_dispatch_dependencies().handlers;
  const auto unimplemented_handler = handlers[0x64U - 2U];
  if (handlers[0x02U - 2U] !=
          &caocao::native::validate_sequence_text_operand ||
      handlers[0x04U - 2U] !=
          &caocao::native::compare_sequence_runtime_word ||
      handlers[0x05U - 2U] !=
          &caocao::native::sequence_command_index_predicate_pairs ||
      handlers[0x06U - 2U] !=
          &caocao::native::load_sequence_candidate_preferences ||
      handlers[0x08U - 2U] !=
          &caocao::native::apply_sequence_dialog_word ||
      handlers[0x09U - 2U] !=
          &caocao::native::apply_sequence_delay ||
      handlers[0x0aU - 2U] !=
          &caocao::native::clear_sequence_indexed_values) {
    return 15;
  }
  std::size_t installed_handler_count = 0;
  for (const auto handler : handlers) {
    installed_handler_count += handler != unimplemented_handler ? 1U : 0U;
  }
  if (installed_handler_count != 104U) return 13;
  if (handlers[0x27U - 2U] !=
      &caocao::native::update_action_status_selection) {
    return 14;
  }
  return 0;
}
