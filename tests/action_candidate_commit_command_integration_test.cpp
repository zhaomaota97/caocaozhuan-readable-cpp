#include <action_candidate_choice_command_fixture.hpp>
#include <action_candidate_commit_fixture.hpp>

#include <array>
#include <cstdint>
#include <cstring>

namespace {

std::uintptr_t receiver_value = 0U;
std::int32_t bridge_result = -1;

std::int32_t __fastcall commit_bridge(
    void* receiver, void*, std::uint32_t candidate,
    std::uint8_t second, std::uint8_t third,
    std::uint8_t payload) noexcept {
  receiver_value = reinterpret_cast<std::uintptr_t>(receiver);
  bridge_result = caocao::native::commit_action_candidate(
      candidate, second, third, payload);
  return bridge_result;
}

std::uint32_t load_flags(const std::array<std::uint8_t, 0x10>& nested) {
  std::uint32_t value = 0U;
  std::memcpy(&value, nested.data() + 8U, sizeof(value));
  return value;
}

}  // namespace

int main() {
  using action_candidate_commit_test_support::Vector;

  Vector commit_vector;
  commit_vector.identity = 1U;
  commit_vector.x = 4U;
  commit_vector.y = 5U;
  commit_vector.kind = 0U;
  commit_vector.resolved = 1U;
  commit_vector.configuration_type = 3U;
  commit_vector.match_index = 0U;
  commit_vector.nested_flags = 0xFFFFFFFFU;
  commit_vector.extended = 0U;
  commit_vector.unit_class = 0x31U;
  commit_vector.action_value = 0x22223333U;

  auto choice_vector =
      action_candidate_choice_command_test_support::Vector{};
  choice_vector.identity_result = 1U;
  choice_vector.second_result = 4U;
  choice_vector.third_result = 5U;
  choice_vector.payload_result = 0U;
  choice_vector.config_result = 1U;

  using namespace action_candidate_commit_test_support;
  using namespace action_candidate_choice_command_test_support;
  prepare(commit_vector);
  caocao::native::action_candidate_commit_dependencies() =
      action_candidate_commit_test_support::dependencies();

  std::array<std::uint8_t, 0x80> command{};
  auto choice_dependencies =
      action_candidate_choice_command_test_support::dependencies();
  choice_dependencies.commit_candidate = &commit_bridge;
  action_candidate_choice_command_test_support::context().vector =
      &choice_vector;
  action_candidate_choice_command_test_support::context().value_index = 0U;
  action_candidate_choice_command_test_support::context().events.clear();
  caocao::native::action_candidate_choice_command_dependencies() =
      choice_dependencies;

  const auto dispatch_result =
      caocao::native::dispatch_action_candidate_choice_command(command.data());

  caocao::native::reset_action_candidate_choice_command_dependencies();
  caocao::native::reset_action_candidate_commit_dependencies();

  auto& state = action_candidate_commit_test_support::context();
  const bool ok = dispatch_result == 1U &&
      bridge_result == 1 &&
      receiver_value == 0x004b5df0U &&
      state.toggled == 0x22223333U &&
      load_flags(state.nested) == 0xFFFFFFA3U &&
      action_candidate_commit_test_support::fnv1a(
          reinterpret_cast<const std::uint8_t*>(state.events.data()),
          state.events.size()) == 0x2A48833CU;
  return ok ? 0 : 1;
}
