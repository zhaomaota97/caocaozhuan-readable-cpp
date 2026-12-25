#include <caocao/native/sequence_candidate_selection.hpp>

#include <caocao/native/dialog_session.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/sequence_participant_stat.hpp>

#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kExcludedCandidates = 0x004b0a04U;
constexpr std::uintptr_t kPreferredCandidates = 0x004b09f0U;
constexpr std::uintptr_t kCandidateRecords = 0x004b5ee0U;
constexpr std::uintptr_t kCandidateLimit = 0x004b09ecU;

std::array<std::uint32_t, 5> excluded_candidates_fallback{};
std::array<std::uint32_t, 5> preferred_candidates_fallback{};
std::array<std::uint8_t*, kSequenceCandidateListCapacity>
    candidate_records_fallback{};
std::uint8_t candidate_limit_fallback = 0;

std::array<std::uint32_t, 5>& excluded_candidates_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::array<std::uint32_t, 5>*>(
        kExcludedCandidates);
  }
  return excluded_candidates_fallback;
}

std::array<std::uint32_t, 5>& preferred_candidates_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::array<std::uint32_t, 5>*>(
        kPreferredCandidates);
  }
  return preferred_candidates_fallback;
}

std::array<std::uint8_t*, kSequenceCandidateListCapacity>&
candidate_records_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<
        std::array<std::uint8_t*, kSequenceCandidateListCapacity>*>(
        kCandidateRecords);
  }
  return candidate_records_fallback;
}

std::uint8_t& candidate_limit_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint8_t*>(kCandidateLimit);
  }
  return candidate_limit_fallback;
}

std::uint32_t __cdecl default_record_is_clear(
    std::uint32_t index) noexcept {
  return action_record_configuration_is_clear(index) ? 1U : 0U;
}

std::uint16_t default_record_id(const std::uint8_t* record) noexcept {
  return record_word_mask_0fff(record);
}

void* __cdecl default_choose_order(
    void* records, std::uint32_t active_count,
    std::int32_t previous_limit) noexcept {
  return run_game_session_dialog(
      records, active_count, previous_limit);
}

constexpr SequenceCandidateSelectionDependencies kDefaultDependencies = {
    &default_record_is_clear,
    &default_record_id,
    &default_choose_order,
};

SequenceCandidateSelectionDependencies dependencies = kDefaultDependencies;

std::uint8_t* record_for_index(std::uint32_t index) noexcept {
  return differential_action_record(index);
}

std::uint32_t selected_record_id(
    const SequenceCandidateSelectionDependencies& hooks,
    const std::uint8_t* record) noexcept {
  return static_cast<std::uint32_t>(hooks.record_id(record));
}

}  // namespace

SequenceCandidateSelectionDependencies&
sequence_candidate_selection_dependencies() noexcept {
  return dependencies;
}

void reset_sequence_candidate_selection_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::array<std::uint32_t, 5>&
sequence_excluded_candidates() noexcept {
  return excluded_candidates_storage();
}

std::array<std::uint32_t, 5>&
sequence_preferred_candidates() noexcept {
  return preferred_candidates_storage();
}

std::array<std::uint8_t*, kSequenceCandidateListCapacity>&
sequence_candidate_records() noexcept {
  return candidate_records_storage();
}

std::uint8_t& sequence_candidate_limit() noexcept {
  return candidate_limit_storage();
}

bool __fastcall collect_sequence_candidates(
    void* unused_receiver, void* unused_edx) noexcept {
  (void)unused_receiver;
  (void)unused_edx;

  auto& hooks = sequence_candidate_selection_dependencies();
  auto& excluded = sequence_excluded_candidates();
  auto& preferred = sequence_preferred_candidates();
  auto& selected = sequence_candidate_records();
  auto& candidates = sequence_candidate_indices();

  std::uint8_t index = 0;
  while (index < 5U && excluded[index] != 0U) ++index;

  std::uint8_t count = 0;
  if (index == 5U) {
    selected[count] = record_for_index(0U);
    count = static_cast<std::uint8_t>(count + 1U);
  }

  for (std::uint8_t preferred_index = 0; preferred_index < 5U;
       ++preferred_index) {
    const auto record_index = preferred[preferred_index];
    if (record_index == 0U || record_index == 0xFFFFU ||
        hooks.record_is_clear(record_index) == 0U) {
      continue;
    }
    selected[count] = record_for_index(record_index);
    count = static_cast<std::uint8_t>(count + 1U);
  }
  selected[count] = nullptr;

  auto& limit = sequence_candidate_limit();
  if (limit < count) limit = count;

  const void* ordered = selected.data();
  if (limit != count) {
    const auto active_count = static_cast<std::uint32_t>(count);
    for (std::uint32_t record_index = 0; record_index < 0x200U;
         ++record_index) {
      if (hooks.record_is_clear(record_index) == 0U) continue;

      std::uint8_t existing = 0;
      while (selected[existing] != nullptr &&
             selected_record_id(hooks, selected[existing]) != record_index) {
        existing = static_cast<std::uint8_t>(existing + 1U);
      }
      if (existing != count) continue;

      std::uint8_t excluded_index = 0;
      while (excluded_index < 5U &&
             excluded[excluded_index] != record_index) {
        ++excluded_index;
      }
      if (excluded_index != 5U) continue;

      selected[count] = record_for_index(record_index);
      count = static_cast<std::uint8_t>(count + 1U);
      selected[count] = nullptr;
    }

    ordered = hooks.choose_order(
        selected.data(), active_count, static_cast<std::int32_t>(limit));
  }

  const auto* const* const ordered_records =
      reinterpret_cast<std::uint8_t* const*>(ordered);
  index = 0;
  while (ordered_records[index] != nullptr) {
    const auto* const record = ordered_records[index];
    candidates[index] = selected_record_id(hooks, record);
    index = static_cast<std::uint8_t>(index + 1U);
  }
  candidates[index] = 0xFFFFU;
  return index != 0U;
}

}  // namespace caocao::native
