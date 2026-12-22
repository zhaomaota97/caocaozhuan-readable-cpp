#include <caocao/native/action_status_selection.hpp>

#include <caocao/native/startup_attract_loop.hpp>
#include <caocao/native/startup_transition.hpp>
#include <caocao/native/trivial_calls.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

std::uint32_t __fastcall default_read_selector(
    void* command_stream, void* unused_edx,
    std::uint32_t selector) noexcept {
  return select_packed_value_4183f7(
      command_stream, unused_edx, selector);
}

void __cdecl default_set_startup_mode(
    std::uint32_t first, std::uint32_t second) noexcept {
  set_startup_mode_40bbd0(first, second);
}

constexpr ActionStatusSelectionDependencies kDefaultDependencies = {
    &default_read_selector,
    &default_set_startup_mode,
};

ActionStatusSelectionDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionStatusSelectionDependencies&
action_status_selection_dependencies() noexcept {
  return dependencies;
}

void reset_action_status_selection_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl update_action_status_selection(
    void* command_stream) noexcept {
  auto& hooks = action_status_selection_dependencies();
  const auto kind = hooks.read_selector(command_stream, nullptr, 0x2DU);
  if (static_cast<std::uint16_t>(kind) == 0x8000U) return 5U;

  const auto first = hooks.read_selector(command_stream, nullptr, 0x0CU);
  if (static_cast<std::uint16_t>(first) == 0x8000U) return 5U;

  const auto second = hooks.read_selector(command_stream, nullptr, 0x1AU);
  if (static_cast<std::uint16_t>(second) == 0x8000U) return 5U;

  const auto third = hooks.read_selector(command_stream, nullptr, 0x1CU);
  if (static_cast<std::uint16_t>(third) == 0x8000U) return 5U;

  const auto fourth = hooks.read_selector(command_stream, nullptr, 0x15U);
  if (static_cast<std::uint16_t>(fourth) == 0x8000U) return 5U;

  const auto kind_byte = static_cast<std::uint8_t>(kind);
  switch (static_cast<std::uint16_t>(kind)) {
    case 0U:
      hooks.set_startup_mode(
          kind_byte,
          static_cast<std::uint16_t>(first) == 0xFFFFU
              ? 0U : static_cast<std::uint8_t>(first));
      break;
    case 1U:
      hooks.set_startup_mode(
          kind_byte,
          static_cast<std::uint16_t>(second) == 0xFFFFU
              ? 0U : static_cast<std::uint8_t>(second));
      break;
    case 2U:
      hooks.set_startup_mode(
          kind_byte,
          static_cast<std::uint16_t>(third) == 0xFFFFU
              ? 0U : static_cast<std::uint8_t>(third));
      break;
    case 3U: {
      const auto value = static_cast<std::uint8_t>(fourth);
      hooks.set_startup_mode(kind_byte, value);
      fixed_condition_state_4b3d08()[0U] = value;
      break;
    }
    default:
      break;
  }

  attract_transition_state_4abf9c() |= 2U;
  return 2U;
}

}  // namespace caocao::native
