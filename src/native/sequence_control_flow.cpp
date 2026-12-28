#include <caocao/native/sequence_control_flow.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/micro_wrappers.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/sequence_runtime.hpp>
#include <caocao/native/sequence_transition.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kTransitionStatusRecord = 0x004B0770U;

std::uint32_t __cdecl default_refresh_transition() noexcept {
  return refresh_sequence_record();
}

constexpr SequenceControlFlowDependencies kDefaultDependencies = {
    &reload_sequence_entries,
    &read_sequence_state,
    &field_u32_reload_sequence_entries_slot_1,
    &field_u16_select_status_objects,
    &field_u16_maintain_status_records,
    &default_refresh_transition,
    &increment_byte,
    [](void* object) noexcept {
      dispatch_vtable_noargs_at(object, 0U);
    },
    &forward_run_slot_1,
    &forward_run_slot_2,
};

SequenceControlFlowDependencies dependencies = kDefaultDependencies;

void run_transition_side_effects(void* object) noexcept {
  auto& access = sequence_control_flow_dependencies();
  access.increment_sequence_control_flow_dependencies(
      reinterpret_cast<void*>(kTransitionStatusRecord));
  (void)access.refresh_transition_sequence_control_flow_dependencies();
  access.virtual_reset_0(object);
  (void)access.begin_frame(object, nullptr);
  (void)access.commit_frame(object, nullptr);
}

std::uint32_t process_sequence_state(void* object) noexcept {
  std::uint32_t state = 0;
  auto& access = sequence_control_flow_dependencies();
  if (access.reload(object, nullptr) != 0U) {
    state = access.read_process_sequence_state(object, nullptr, 1U, 0);
    if (state == 4U) run_transition_side_effects(object);
  }

  if (access.state_sequence_control_flow_dependencies(object) == 0U) {
    state = access.read_process_sequence_state(object, nullptr, 1U, 0);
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

std::uint32_t __fastcall process_sequence_control(
    void* object, void*) noexcept {
  const auto result = process_sequence_state(object);
  if (readable_runtime_trace_enabled()) {
    static std::uint32_t previous_result = 0xffffffffU;
    static bool initialized = false;
    static unsigned long progress_count = 0UL;
    if (!initialized || result != previous_result) {
      std::fprintf(stderr, "sequence-control-result result=%lu\n",
                   static_cast<unsigned long>(result));
      std::fflush(stderr);
      previous_result = result;
      initialized = true;
    }
    if (++progress_count % 256UL == 0UL) {
      const auto* const bytes = static_cast<const std::uint8_t*>(object);
      std::fprintf(stderr,
                   "sequence-control-progress calls=%lu source=%08lx "
                   "frame=%08lx pending=%08lx entry=%08lx flags=%08lx\n",
                   progress_count,
                   static_cast<unsigned long>(
                       *reinterpret_cast<const std::uintptr_t*>(bytes + 0x0cU)),
                   static_cast<unsigned long>(
                       *reinterpret_cast<const std::uint32_t*>(bytes + 0x04U)),
                   static_cast<unsigned long>(
                       *reinterpret_cast<const std::uint32_t*>(bytes + 0x08U)),
                   static_cast<unsigned long>(
                       *reinterpret_cast<const std::uint32_t*>(bytes + 0x24U)),
                   static_cast<unsigned long>(
                       *reinterpret_cast<const std::uint32_t*>(bytes + 0x28U)));
      std::fflush(stderr);
    }
  }
  return result;
}

std::uint32_t __fastcall process_sequence_status(
    void* object, void*) noexcept {
  auto& access = sequence_control_flow_dependencies();
  bool found = false;
  for (std::uint16_t index = 0; index < 0x80U; ++index) {
    const auto* const record = status_record_object(index);
    const auto marker = access.marker_sequence_control_flow_dependencies(record);
    if ((marker & 0x8000U) == 0U) continue;
    if (access.record_state_process_sequence_status(record) == 2U ||
        access.record_state_process_sequence_status(record) == 1U ||
        access.record_state_process_sequence_status(record) == 0U) {
      found = true;
    }
  }
  return found ? 6U : process_sequence_state(object);
}

}  // namespace caocao::native
