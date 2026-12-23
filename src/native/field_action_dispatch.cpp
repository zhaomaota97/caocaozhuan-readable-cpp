#include <caocao/native/field_action_dispatch.hpp>

#include <cstdint>

namespace caocao::native {

namespace {

std::uint32_t __fastcall default_query_mask(
    void* state, void*, std::uint8_t mask) noexcept {
  const auto byte = static_cast<std::uint8_t*>(state)[0x1E];
  return static_cast<std::uint32_t>(byte & mask);
}

std::uint32_t __fastcall default_query_completion(
    void* state, void*, std::uint8_t mask) noexcept {
  const auto byte = static_cast<std::uint8_t*>(state)[0x0D];
  return static_cast<std::uint32_t>((byte & mask) == mask);
}

std::uint8_t __cdecl default_read_action(void*) noexcept {
  return 0xFFU;
}

void __fastcall default_start_action(
    void*, void*, std::uint8_t) noexcept {}

void __fastcall default_stop_sound(
    void*, void*, std::uint32_t, std::uint32_t) noexcept {}

std::uint32_t __cdecl default_set_title_mode(std::uint32_t) noexcept {
  return 1U;
}

constexpr FieldActionDispatchDependencies kDefaultDependencies = {
    &default_query_mask,
    &default_query_completion,
    &default_read_action,
    &default_start_action,
    &default_stop_sound,
    &default_set_title_mode,
};

FieldActionDispatchDependencies dependencies = kDefaultDependencies;

}  // namespace

FieldActionDispatchDependencies&
field_action_dispatch_dependencies() noexcept {
  return dependencies;
}

void reset_field_action_dispatch_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall dispatch_field_actions(
    FieldActionDispatchState* state) noexcept {
  auto& hooks = field_action_dispatch_dependencies();
  if (hooks.query_mask(state, nullptr, 4U) != 0U) {
    hooks.stop_sound(reinterpret_cast<void*>(0x004B69B0U), nullptr, 2U, 1U);
    (void)hooks.set_title_mode(2U);
    return;
  }

  while (hooks.query_completion(state, nullptr, 2U) == 0U) {
    const auto action = hooks.read_action(state);
    if (action == 0xFFU) return;
    hooks.start_action(state, nullptr, action);
  }
}

}  // namespace caocao::native

