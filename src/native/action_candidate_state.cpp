#include <caocao/native/action_candidate_state.hpp>

#include <caocao/native/game_record.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/sequence_participant_stat.hpp>
#include <caocao/native/startup_notice_control.hpp>

#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

void __cdecl default_reset_status_objects() noexcept {
  reset_game_status();
}

std::uint8_t* default_resolve_record(
    std::uint8_t* state, std::uint32_t index) noexcept {
  return configuration_nested_record(state, index);
}

constexpr ActionCandidateStateDependencies kDefaultDependencies = {
    &store_indexed_u32_default_store_indexed_dword,
    &default_reset_status_objects,
    &default_resolve_record,
};

ActionCandidateStateDependencies dependencies = kDefaultDependencies;

void store_u32(std::uint8_t* record, std::uint32_t value) noexcept {
  std::memcpy(record, &value, sizeof(value));
}

}  // namespace

ActionCandidateStateDependencies&
action_candidate_state_dependencies() noexcept {
  return dependencies;
}

void reset_action_candidate_state_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl initialize_action_candidate_state(
    void* object) noexcept {
  auto& hooks = action_candidate_state_dependencies();
  for (std::uint32_t index = 0; index < 0x100U; ++index) {
    hooks.store_indexed_dword(object, index, 0U);
  }
  hooks.reset_status_objects();

  auto* const state = fixed_scene_state().data();
  for (std::uint32_t index = 0; index < 0x73U; ++index) {
    auto* const record = hooks.resolve_record(state, index);
    store_u32(record, 0xFFFFU);
    store_u32(record + 8U, 0U);
  }

  const auto& candidates = sequence_candidate_indices();
  for (std::uint32_t index = 0; candidates[index] != 0xFFFFU; ++index) {
    store_u32(hooks.resolve_record(state, index), candidates[index]);
  }
  return 1U;
}

}  // namespace caocao::native
