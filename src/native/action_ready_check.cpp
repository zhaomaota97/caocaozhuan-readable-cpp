#include <caocao/native/action_ready_check.hpp>

#include <caocao/native/action_condition_ratios.hpp>
#include <caocao/native/game_globals.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kReadyGlobal = 0x00492E04U;

std::uint32_t __cdecl default_global_gate() noexcept {
  std::uint32_t value = 0U;
  std::memcpy(&value, reinterpret_cast<const void*>(kReadyGlobal),
              sizeof(value));
  return value;
}

std::uint32_t __fastcall default_ratio(
    void* receiver, void* unused_edx) noexcept {
  (void)unused_edx;
  return action_condition_ratio_405ce6(receiver, nullptr);
}

std::uint8_t __cdecl default_random(std::uint32_t threshold) noexcept {
  return random_less_than_47fb32(threshold);
}

const ActionReadyCheckDependencies kDefaultDependencies = {
    &default_global_gate,
    &default_ratio,
    &default_random,
};

ActionReadyCheckDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionReadyCheckDependencies& action_ready_check_dependencies() noexcept {
  return dependencies;
}

void reset_action_ready_check_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall check_action_ready_406181(
    void* receiver, void* unused_edx) noexcept {
  (void)unused_edx;
  auto& hooks = action_ready_check_dependencies();
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  std::uint32_t result = 1U;
  bytes[1] = bytes[0x10];

  if (hooks.global_gate_492e04() != 0U) {
    result = 0U;
  } else if (bytes[0x608U] != 0U) {
    result = 0U;
  } else {
    const auto threshold = static_cast<std::uint32_t>(
        hooks.condition_ratio_405ce6(receiver, nullptr) & 0xFFU);
    if (hooks.random_less_than_47fb32(threshold) == 0U) {
      result = 0U;
    }
  }

  const std::uint32_t zero = 0U;
  std::memcpy(bytes + 0x604U, &zero, sizeof(zero));
  return result;
}

}  // namespace caocao::native
