#include <caocao/native/packed_transition_event.hpp>

#include <caocao/native/campaign_transition_event.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kTransitionEventReceiver = 0x004B5DF0U;

std::uint32_t __fastcall default_select_value(
    void* command, void* unused_edx, std::uint32_t selector) noexcept {
  return select_packed_value(command, unused_edx, selector);
}

void default_play_event(
    void*, std::uint32_t action, std::uint32_t event_code,
    std::uint32_t start_delay, std::uint32_t finish_delay) noexcept {
  play_campaign_transition_action_event(
      action, event_code, start_delay, finish_delay);
}

constexpr PackedTransitionEventDependencies kDefaultDependencies = {
    &default_select_value,
    &default_play_event,
};

PackedTransitionEventDependencies dependencies = kDefaultDependencies;

}  // namespace

PackedTransitionEventDependencies&
packed_transition_event_dependencies() noexcept {
  return dependencies;
}

void reset_packed_transition_event_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl dispatch_packed_transition_event(
    void* command) noexcept {
  return dispatch_packed_transition_event_with_hooks(command, dependencies);
}

std::uint32_t __cdecl dispatch_packed_transition_event_with_hooks(
    void* command,
    const PackedTransitionEventDependencies& hooks) noexcept {
  const auto action = static_cast<std::uint16_t>(
      hooks.select_value(command, nullptr, 2U));
  if (action == 0x8000U) return 5U;

  auto event_code = static_cast<std::uint16_t>(
      hooks.select_value(command, nullptr, 0x46U));
  if (event_code == 0x8000U) return 5U;

  auto start = static_cast<std::uint16_t>(
      hooks.select_value(command, nullptr, 0x26U));
  if (start == 0x8000U) return 5U;

  const auto finish_value = static_cast<std::uint16_t>(
      hooks.select_value(command, nullptr, 0x26U));
  if (finish_value == 0x8000U) return 5U;

  if (event_code == 0xFFFFU) return 1U;
  if (start == 0xFFFFU) start = 1U;
  auto finish = finish_value;
  if (finish == 0xFFFFU) finish = 1U;

  hooks.play_event(
      reinterpret_cast<void*>(kTransitionEventReceiver),
      action,
      (static_cast<std::uint32_t>(finish_value) & 0xFF00U) |
          static_cast<std::uint8_t>(event_code),
      start == 1U ? 1U : 0U, finish == 1U ? 1U : 0U);
  return 1U;
}

}  // namespace caocao::native
