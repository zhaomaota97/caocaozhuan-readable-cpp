#include <caocao/native/action_unit_facing_update.hpp>
#include <caocao/native/packed_effect_event.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <cstddef>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kFacingReceiver = 0x004B5DF0U;

std::uint32_t __fastcall default_select_value(
    void* command, void* unused_edx, std::uint32_t selector) noexcept {
  return select_packed_value(command, unused_edx, selector);
}

void __fastcall default_update_facing(
    void*, void*, std::uint32_t action, std::uint32_t target,
    std::uint32_t direction, std::uint32_t rotate_relative,
    std::uint32_t center_map, std::uint32_t wait_after) noexcept {
  update_action_unit_facing(
      reinterpret_cast<void*>(kFacingReceiver), nullptr, action,
      static_cast<std::int32_t>(target), direction,
      static_cast<std::int32_t>(rotate_relative),
      static_cast<std::int32_t>(center_map),
      static_cast<std::int32_t>(wait_after));
}

constexpr PackedEffectEventDependencies kDefaultDependencies = {
    &default_select_value,
    &default_update_facing,
};

PackedEffectEventDependencies dependencies = kDefaultDependencies;

}  // namespace

PackedEffectEventDependencies& packed_effect_event_dependencies() noexcept {
  return dependencies;
}

void reset_packed_effect_event_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl dispatch_packed_effect_event(void* command) noexcept {
  return dispatch_packed_effect_event_with_hooks(command, dependencies);
}

std::uint32_t __cdecl dispatch_packed_effect_event_with_hooks(
    void* command, const PackedEffectEventDependencies& hooks) noexcept {
  constexpr std::uint32_t kSelectors[6] = {2U, 2U, 0x2BU, 0x26U, 0x26U,
                                           0x26U};
  std::uint16_t values[6]{};
  for (std::size_t index = 0; index < 6U; ++index) {
    values[index] = static_cast<std::uint16_t>(
        hooks.select_value(command, nullptr, kSelectors[index]));
    if (values[index] == 0x8000U) return 5U;
  }

  // The shipped instruction at 0x0041605D is an immediate-address test,
  // which is unconditionally nonzero. It is not a configuration predicate.
  if (values[3] == 0xFFFFU) values[3] = 0U;
  if (values[4] == 0xFFFFU) values[4] = 1U;
  if (values[5] == 0xFFFFU) values[5] = 1U;

  hooks.update_facing(
      reinterpret_cast<void*>(kFacingReceiver), nullptr, values[0], values[1],
      static_cast<std::uint32_t>(values[2]) & 0xFFU,
      values[3] == 1U ? 1U : 0U, values[4] == 1U ? 1U : 0U,
      values[5] == 1U ? 1U : 0U);
  return 1U;
}

}  // namespace caocao::native
