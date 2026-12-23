#include <caocao/native/action_unit_commit_command.hpp>

#include <caocao/native/action_unit_region_commit.hpp>
#include <caocao/native/action_unit_selection_commit.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kFixedActionReceiver = 0x004b5df0U;
constexpr std::uint32_t kWordSentinel = 0x8000U;
constexpr std::uint32_t kDwordSentinel = 0x80000000U;
constexpr std::uint32_t kUnresolvedWord = 0xffffU;

std::uint32_t __fastcall default_read_selector(
    void* command, void* unused_edx, std::uint32_t selector) noexcept {
  return select_packed_value(command, unused_edx, selector);
}

std::uint32_t __cdecl default_mode_is_three() noexcept {
  return configuration_byte_is_three() ? 1U : 0U;
}

std::uint32_t __fastcall default_commit_single(
    void* receiver, void* unused_edx, std::uint32_t identity,
    std::uint32_t selector, std::uint32_t configuration_identity,
    std::uint32_t x, std::uint32_t y) noexcept {
  return commit_action_unit_selection(
      receiver, unused_edx, identity, selector,
      configuration_identity, x, y);
}

void __fastcall default_commit_region(
    void* receiver, void* unused_edx, std::uint32_t x_start,
    std::uint32_t y_start, std::uint32_t x_end,
    std::uint32_t y_end, std::uint32_t state_selector,
    std::uint32_t commit_selector,
    std::uint32_t configuration_identity, std::uint32_t x,
    std::uint32_t y) noexcept {
  commit_action_units_in_region(
      receiver, unused_edx, x_start, y_start, x_end, y_end,
      state_selector, commit_selector, configuration_identity, x, y);
}

constexpr ActionUnitCommitCommandDependencies kDefaultDependencies = {
    &default_read_selector,
    &default_mode_is_three,
    &default_commit_single,
    &default_commit_region,
};

ActionUnitCommitCommandDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionUnitCommitCommandDependencies&
action_unit_commit_command_dependencies() noexcept {
  return dependencies;
}

void reset_action_unit_commit_command_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl dispatch_action_unit_commit_command(
    void* command) noexcept {
  auto& hooks = dependencies;
  auto selector = hooks.read_selector(command, nullptr, 0x2cU) & 0xffffU;
  if (selector == kWordSentinel) return 5U;

  const auto identity = hooks.read_selector(command, nullptr, 2U) & 0xffffU;
  if (identity == kWordSentinel) return 5U;

  const auto dword_one = hooks.read_selector(command, nullptr, 4U);
  if (dword_one == kDwordSentinel) return 5U;

  const auto dword_two = hooks.read_selector(command, nullptr, 4U);
  if (dword_two == kDwordSentinel) return 5U;

  const auto dword_three = hooks.read_selector(command, nullptr, 4U);
  if (dword_three == kDwordSentinel) return 5U;

  const auto dword_four = hooks.read_selector(command, nullptr, 4U);
  if (dword_four == kDwordSentinel) return 5U;

  const auto state_selector =
      hooks.read_selector(command, nullptr, 3U) & 0xffffU;
  if (state_selector == kWordSentinel) return 5U;

  const auto commit_selector =
      hooks.read_selector(command, nullptr, 7U) & 0xffffU;
  if (commit_selector == kWordSentinel) return 5U;

  const auto configuration_identity =
      hooks.read_selector(command, nullptr, 2U) & 0xffffU;
  if (configuration_identity == kWordSentinel) return 5U;

  const auto dword_five = hooks.read_selector(command, nullptr, 4U);
  if (dword_five == kDwordSentinel) return 5U;

  const auto dword_six = hooks.read_selector(command, nullptr, 4U);
  if (dword_six == kDwordSentinel) return 5U;

  if (selector == kUnresolvedWord) selector = 0U;
  if (hooks.mode_is_three() == 0U) return 1U;

  if (selector == 0U) {
    (void)hooks.commit_single(
        reinterpret_cast<void*>(kFixedActionReceiver), nullptr,
        identity, commit_selector, configuration_identity,
        dword_five & 0xffU, dword_six & 0xffU);
  } else {
    hooks.commit_region(
        reinterpret_cast<void*>(kFixedActionReceiver), nullptr,
        dword_one & 0xffU, dword_two & 0xffU,
        dword_three & 0xffU, dword_four & 0xffU,
        state_selector, commit_selector, configuration_identity,
        dword_five & 0xffU, dword_six & 0xffU);
  }
  return 1U;
}

}  // namespace caocao::native
