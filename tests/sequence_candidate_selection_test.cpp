#include "support/small_forwarder_variants_fixture.hpp"

#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/sequence_candidate_selection.hpp>
#include <caocao/native/sequence_participant_stat.hpp>

#include <algorithm>
#include <array>
#include <cstdint>
#include <string>

namespace {

using small_forwarder_variants_test_support::hex32;
using small_forwarder_variants_test_support::Vector;

std::uint32_t __cdecl record_is_clear(std::uint32_t index) noexcept {
  const auto* const record =
      caocao::native::differential_action_record_4a1b68(index);
  return record != nullptr && record[0x2A] == 0U ? 1U : 0U;
}

std::uint16_t record_id(const std::uint8_t* record) noexcept {
  return caocao::native::record_word_mask_0fff(record);
}

void* __cdecl pass_through_order(
    void* records, std::uint32_t, std::int32_t) noexcept {
  return records;
}

std::string join_values(const std::uint32_t* values,
                        std::size_t count) {
  std::string result;
  for (std::size_t index = 0; index < count; ++index) {
    if (index != 0U) result += "/";
    result += hex32(values[index]);
  }
  return result;
}

bool prepare(const Vector& vector) {
  using namespace caocao::native;

  auto* const records = sequence_action_records_4a1b68();
  std::fill_n(records, 0x200U * 0x48U, 0U);

  const std::array<std::uint32_t, 5> excluded = {
      vector.receiver & 0xFFU,
      (vector.receiver >> 8U) & 0xFFU,
      (vector.receiver >> 16U) & 0xFFU,
      (vector.receiver >> 24U) & 0xFFU,
      vector.argument1 & 0xFFU,
  };
  const std::array<std::uint32_t, 5> preferred = {
      vector.argument2 & 0xFFU,
      (vector.argument2 >> 8U) & 0xFFU,
      (vector.argument2 >> 16U) & 0xFFU,
      (vector.argument2 >> 24U) & 0xFFU,
      vector.callee_result & 0xFFU,
  };
  sequence_excluded_candidates_4b0a04() = excluded;
  sequence_preferred_candidates_4b09f0() = preferred;
  sequence_candidate_records_4b5ee0().fill(nullptr);
  sequence_candidate_limit_4b09ec() =
      static_cast<std::uint8_t>(vector.argument0);

  const auto period = static_cast<std::uint8_t>(vector.argument0 >> 8U);
  const auto span = static_cast<std::uint8_t>(vector.argument0 >> 16U);
  const auto modifier = static_cast<std::uint8_t>(vector.argument0 >> 24U);
  const auto multiplier = static_cast<std::uint16_t>(vector.memory_value);
  const auto bias = static_cast<std::uint16_t>(vector.memory_value >> 16U);
  for (std::uint32_t index = 0; index < 0x200U; ++index) {
    auto* const record = records + index * 0x48U;
    const bool eligible = period != 0U && index < period &&
        ((index + modifier) & 0xFFU) % period < span;
    record[0x2A] = eligible ? 0U : 1U;
    const auto id = static_cast<std::uint16_t>(index * multiplier + bias);
    record[0] = static_cast<std::uint8_t>(id);
    record[1] = static_cast<std::uint8_t>(id >> 8U);
  }

  sequence_candidate_indices_48b350().fill(0xFFFFU);
  sequence_candidate_selection_dependencies() = {
      &record_is_clear,
      &record_id,
      &pass_through_order,
  };
  return true;
}

std::string expected_output(const Vector& vector) {
  using namespace caocao::native;
  if (!prepare(vector)) return {};
  const bool result = collect_sequence_candidates_41856a(nullptr, nullptr);

  std::array<std::uint32_t, 16> candidates{};
  std::size_t candidate_count = 0;
  const auto& published = sequence_candidate_indices_48b350();
  while (candidate_count < candidates.size() &&
         published[candidate_count] != 0xFFFFU) {
    candidates[candidate_count] = published[candidate_count];
    ++candidate_count;
  }

  std::array<std::uint32_t, 16> selected{};
  std::size_t selected_count = 0;
  const auto& records = sequence_candidate_records_4b5ee0();
  while (selected_count < selected.size() &&
         records[selected_count] != nullptr) {
    selected[selected_count] = record_id(records[selected_count]);
    ++selected_count;
  }

  const auto result_value = static_cast<std::uint32_t>(result);
  return "name=" + vector.name + " result=" + hex32(result_value) +
      " capacity=" + hex32(sequence_candidate_limit_4b09ec()) +
      " candidates=" + join_values(candidates.data(), candidate_count) +
      " records=" + join_values(selected.data(), selected_count) +
      " events=";
}

}  // namespace

int main() {
  using namespace small_forwarder_variants_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/sequence_candidate_selection.tsv");
  if (vectors.size() != 7U) return 10;
  for (const auto& vector : vectors) {
    const auto expected = expected_output(vector);
    if (expected.empty()) return 11;
    const auto actual = run(vector);
    if (actual != expected) return 12;
  }
  caocao::native::reset_sequence_candidate_selection_dependencies();
  return 0;
}
