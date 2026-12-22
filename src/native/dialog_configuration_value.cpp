#include <caocao/native/dialog_configuration_value.hpp>

#include <caocao/native/game_globals.hpp>
#include <caocao/native/small_forwarder_variants.hpp>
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

bool __cdecl default_mode_is_three() noexcept {
  return global_byte_4ac63c_equals_3_40b922();
}

void __fastcall default_dispatch_configuration(
    void* state, void* unused_edx) noexcept {
  (void)forward_receiver_pair_449eca(state, unused_edx);
}

constexpr DialogConfigurationValueDependencies kDefaultDependencies = {
    &default_read_selector,
    &default_mode_is_three,
    &default_dispatch_configuration,
};

DialogConfigurationValueDependencies dependencies = kDefaultDependencies;

}  // namespace

DialogConfigurationValueDependencies&
dialog_configuration_value_dependencies() noexcept {
  return dependencies;
}

void reset_dialog_configuration_value_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl update_dialog_configuration_value(
    void* command_stream) noexcept {
  auto& hooks = dialog_configuration_value_dependencies();
  const auto selector =
      hooks.read_selector(command_stream, nullptr, 0x34U);
  if (static_cast<std::uint16_t>(selector) == 0x8000U) return 5U;

  const auto value = hooks.read_selector(command_stream, nullptr, 4U);
  if (value == 0x80000000U) return 5U;

  const auto selector_word = static_cast<std::uint16_t>(selector);
  if (!hooks.mode_is_three() ||
      selector_word == 0xFFFFU || selector_word == 2U) {
    return 0U;
  }

  auto* const state = fixed_condition_state_4b3d08();
  const auto byte_value = static_cast<std::uint8_t>(value);
  if (selector_word == 0U) {
    if (static_cast<std::uint8_t>(state[2] + 1U) >= byte_value) return 0U;
    state[3] = byte_value;
  } else if (selector_word == 1U) {
    state[3] = static_cast<std::uint8_t>(state[3] + byte_value);
  }

  hooks.dispatch_configuration(state, nullptr);
  return 1U;
}

}  // namespace caocao::native
