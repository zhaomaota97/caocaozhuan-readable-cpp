#include <caocao/native/sequence_control_flow.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/micro_wrappers.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/sequence_runtime.hpp>
#include <caocao/native/sequence_transition.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

std::uint32_t __cdecl default_refresh_transition_417ed2() noexcept {
  return refresh_sequence_record_417ed2();
}

constexpr SequenceControlFlowDependencies kDefaultDependencies = {
    &reload_sequence_entries_4100a1,
    &read_sequence_state_41084e,
    &field_u32_410950,
    &field_u16_418e50,
    &field_u16_418e70,
    &default_refresh_transition_417ed2,
    &increment_byte_418e30,
    [](void* object) noexcept {
      dispatch_vtable_noargs_at(object, 0U);
    },
    &forward_417966,
    &forward_417980,
};

SequenceControlFlowDependencies dependencies = kDefaultDependencies;

void run_transition_side_effects(void* object) noexcept {
  auto& access = sequence_control_flow_dependencies();
  access.increment_418e30(global_state_4b0770());
  (void)access.refresh_transition_417ed2();
  access.virtual_reset_0(object);
  (void)access.begin_frame_417966(object, nullptr);
  (void)access.commit_frame_417980(object, nullptr);
}

std::uint32_t process_sequence_state(void* object) noexcept {
  std::uint32_t state = 0;
  auto& access = sequence_control_flow_dependencies();
  if (access.reload_4100a1(object, nullptr) != 0U) {
    state = access.read_41084e(object, nullptr, 1U, 0);
    if (state == 4U) run_transition_side_effects(object);
  }

  if (access.state_410950(object) == 0U) {
    state = access.read_41084e(object, nullptr, 1U, 0);
    if (state == 4U) run_transition_side_effects(object);
  }
  return state;
}

}  // namespace

SequenceControlFlowDependencies&
sequence_control_flow_dependencies() noexcept {
  return dependencies;
}

void reset_sequence_control_flow_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall process_sequence_control_4180c1(
    void* object, void*) noexcept {
  return process_sequence_state(object);
}

std::uint32_t __fastcall process_sequence_status_4182a4(
    void* object, void*) noexcept {
  auto& access = sequence_control_flow_dependencies();
  bool found = false;
  for (std::uint16_t index = 0; index < 0x80U; ++index) {
    const auto* const record = status_record_object_426aa8(index);
    const auto marker = access.marker_418e50(record);
    if ((marker & 0x8000U) == 0U) continue;
    if (access.record_state_418e70(record) == 2U ||
        access.record_state_418e70(record) == 1U ||
        access.record_state_418e70(record) == 0U) {
      found = true;
    }
  }
  return found ? 6U : process_sequence_state(object);
}

}  // namespace caocao::native
