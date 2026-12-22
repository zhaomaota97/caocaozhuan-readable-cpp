#include <caocao/native/sequence_candidate_tables.hpp>

#include <caocao/native/sequence_candidate_selection.hpp>
#include <caocao/native/status_window_setup.hpp>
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

void __fastcall default_close_sequence_status_windows(
    void* windows, void* unused_edx) noexcept {
  close_status_dialogs(windows, unused_edx);
}

void __fastcall default_initialize_sequence_status_windows(
    void* windows, void* unused_edx,
    std::int32_t wait_after_each) noexcept {
  initialize_status_windows(windows, unused_edx, wait_after_each);
}

SequenceCandidatePreferenceDependencies preference_dependencies = {
    &default_read_command_word,
    &default_close_sequence_status_windows,
    &default_initialize_sequence_status_windows,
};

}  // namespace

SequenceCandidateTableDependencies&
sequence_candidate_table_dependencies() noexcept {
  return dependencies;
}

void reset_sequence_candidate_table_dependencies() noexcept {
  dependencies = {&default_read_command_word, &default_collect_candidates};
}

SequenceCandidatePreferenceDependencies&
sequence_candidate_preference_dependencies() noexcept {
  return preference_dependencies;
}

void reset_sequence_candidate_preference_dependencies() noexcept {
  preference_dependencies = {
      &default_read_command_word,
      &default_close_sequence_status_windows,
      &default_initialize_sequence_status_windows,
  };
}

std::uint32_t __cdecl load_sequence_candidate_preferences(
    void* command_stream) noexcept {
  auto& hooks = sequence_candidate_preference_dependencies();
  const auto gate = hooks.read_command_word(command_stream, nullptr, 0x2EU);
  if (static_cast<std::uint16_t>(gate) == 0x8000U) return 5U;

  auto limit = hooks.read_command_word(command_stream, nullptr, 0x04U);
  if (limit == 0x80000000U) return 5U;

  auto& preferred = sequence_preferred_candidates_4b09f0();
  for (auto& value : preferred) {
    value = hooks.read_command_word(command_stream, nullptr, 0x38U);
  }
  auto& excluded = sequence_excluded_candidates_4b0a04();
  for (auto& value : excluded) {
    value = hooks.read_command_word(command_stream, nullptr, 0x39U);
  }

  if (limit == 0U) limit = 1U;
  sequence_candidate_limit_4b09ec() = static_cast<std::uint8_t>(limit);
  auto* const windows = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(0x00496F38U));
  if (static_cast<std::uint16_t>(gate) == 0U) {
    hooks.close_status_windows(windows, nullptr);
  } else {
    hooks.initialize_status_windows(windows, nullptr, 0);
  }
  return 1U;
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
