#include <caocao/native/action_candidate_update.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/startup_notice_control.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

std::uint32_t __fastcall default_read_selector(
    void* command_stream, void* unused_edx,
    std::uint32_t selector) noexcept {
  return select_packed_value(
      command_stream, unused_edx, selector);
}

std::uint8_t* default_resolve_record(
    std::uint8_t* state, std::uint32_t index) noexcept {
  return configuration_nested_record(state, index);
}

std::uint32_t __cdecl default_kind_flag(std::uint8_t kind) noexcept {
  return kind_flag(kind);
}

constexpr ActionCandidateUpdateDependencies kDefaultDependencies = {
    &default_read_selector,
    &default_resolve_record,
    &default_kind_flag,
};

ActionCandidateUpdateDependencies dependencies = kDefaultDependencies;

std::uint32_t load_u32(const std::uint8_t* bytes) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, bytes, sizeof(value));
  return value;
}

void store_u32(std::uint8_t* bytes, std::uint32_t value) noexcept {
  std::memcpy(bytes, &value, sizeof(value));
}

}  // namespace

ActionCandidateUpdateDependencies&
action_candidate_update_dependencies() noexcept {
  return dependencies;
}

void reset_action_candidate_update_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl update_action_candidate_record(
    void* command_stream) noexcept {
  auto& hooks = action_candidate_update_dependencies();
  const auto record_index =
      hooks.read_selector(command_stream, nullptr, 0x04U);
  if (record_index == 0x80000000U) return 5U;

  const auto first_byte =
      hooks.read_selector(command_stream, nullptr, 0x04U);
  if (first_byte == 0x80000000U) return 5U;

  const auto second_byte =
      hooks.read_selector(command_stream, nullptr, 0x04U);
  if (second_byte == 0x80000000U) return 5U;

  const auto kind = hooks.read_selector(command_stream, nullptr, 0x2BU);
  if (static_cast<std::uint16_t>(kind) == 0x8000U) return 5U;

  const auto candidate =
      hooks.read_selector(command_stream, nullptr, 0x26U);
  const auto candidate_word = static_cast<std::uint16_t>(candidate);
  if (candidate_word == 0x8000U) return 5U;

  auto* const state = fixed_scene_state().data();
  auto* const record = hooks.resolve_record(state, record_index);
  if (load_u32(record) != 0xFFFFU && (load_u32(record + 8U) & 3U) == 0U) {
    record[4] = static_cast<std::uint8_t>(first_byte);
    record[5] = static_cast<std::uint8_t>(second_byte);
    const auto candidate_value =
        candidate_word == 0xFFFFU ? 0U : candidate_word;
    const auto nonempty = candidate_value != 0U ? 4U : 0U;
    store_u32(record + 8U, nonempty |
        hooks.kind_flag(static_cast<std::uint8_t>(kind)));
  }
  return 1U;
}

}  // namespace caocao::native
