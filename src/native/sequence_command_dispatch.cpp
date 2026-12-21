#include <caocao/native/sequence_command_dispatch.hpp>

#include <caocao/native/sequence_status_handler.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <algorithm>

namespace caocao::native {
namespace {

std::uint32_t __cdecl unimplemented_sequence_command(void*) noexcept {
  return 5U;
}

SequenceCommandDispatchDependencies dependencies = [] {
  SequenceCommandDispatchDependencies result;
  result.handlers.fill(&unimplemented_sequence_command);
  result.handlers[0x24U - 2U] = &select_sequence_status_41581c;
  return result;
}();

}  // namespace

SequenceCommandDispatchDependencies&
sequence_command_dispatch_dependencies() noexcept {
  return dependencies;
}

void reset_sequence_command_dispatch_dependencies() noexcept {
  dependencies.handlers.fill(&unimplemented_sequence_command);
  dependencies.handlers[0x24U - 2U] = &select_sequence_status_41581c;
}

std::uint32_t __cdecl dispatch_sequence_command_4109ef(
    void* const packed_command) noexcept {
  const auto command = static_cast<std::uint32_t>(
      consume_packed_word_40fce2(packed_command, nullptr));
  if (command == 0U) return 3U;
  if (command == 1U) return 4U;
  if (command > 0x6bU) return 5U;
  return sequence_command_dispatch_dependencies()
      .handlers[command - 2U](packed_command);
}

}  // namespace caocao::native
