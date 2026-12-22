#include <caocao/native/sequence_candidate_tables.hpp>

#include <caocao/native/sequence_candidate_selection.hpp>
#include <caocao/native/trivial_calls.hpp>

namespace caocao::native {
namespace {

std::uint32_t __fastcall default_read_command_word(
    const void* command_stream, void* unused_edx,
    std::uint32_t selector) noexcept {
  return select_packed_value_4183f7(
      const_cast<void*>(command_stream), unused_edx, selector);
}

bool __fastcall default_collect_candidates(void*, void*) noexcept {
  return collect_sequence_candidates_41856a(nullptr, nullptr);
}

SequenceCandidateTableDependencies dependencies = {
    &default_read_command_word,
    &default_collect_candidates,
};

}  // namespace

SequenceCandidateTableDependencies&
sequence_candidate_table_dependencies() noexcept {
  return dependencies;
}

void reset_sequence_candidate_table_dependencies() noexcept {
  dependencies = {&default_read_command_word, &default_collect_candidates};
}

std::uint32_t __cdecl load_sequence_candidate_tables(
    void* command_stream) noexcept {
  auto& hooks = sequence_candidate_table_dependencies();
  if (hooks.read_command_word(command_stream, nullptr, 0x04U) ==
      0x80000000U) {
    return 5U;
  }

  auto& preferred = sequence_preferred_candidates_4b09f0();
  for (auto& value : preferred) {
    value = hooks.read_command_word(command_stream, nullptr, 0x38U);
  }
  auto& excluded = sequence_excluded_candidates_4b0a04();
  for (auto& value : excluded) {
    value = hooks.read_command_word(command_stream, nullptr, 0x39U);
  }
  (void)hooks.collect_candidates(nullptr, nullptr);
  return 1U;
}

}  // namespace caocao::native
