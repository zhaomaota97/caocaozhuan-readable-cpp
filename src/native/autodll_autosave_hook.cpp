#include <caocao/native/autodll_autosave_hook.hpp>

#include <cstring>

namespace caocao::native {
namespace {

AutoDllAutoSaveHookState default_state{};
AutoDllAutoSaveGameMemory default_memory{};

AutoDllAutoSaveHookDependencies dependencies{&default_state, default_memory};

void store_word(std::uint8_t* destination, std::uint32_t value) noexcept {
  std::memcpy(destination, &value, sizeof(value));
}

}  // namespace

AutoDllAutoSaveHookDependencies& autodll_autosave_hook_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_autosave_hook_dependencies() noexcept {
  default_state = AutoDllAutoSaveHookState{};
  default_memory = AutoDllAutoSaveGameMemory{};
  dependencies = {&default_state, default_memory};
}

AutoDllAutoSaveContinuation __cdecl run_autodll_autosave_hook(
    bool zero_flag) noexcept {
  if (zero_flag) return AutoDllAutoSaveContinuation::kZeroFlagTarget;

  auto& hooks = dependencies;
  auto& state = *hooks.state;
  auto* const first = hooks.memory.first_entry;
  auto* const second = hooks.memory.second_entry;
  if (state.enabled != 0U) {
    store_word(first, state.temporary_first_value);
    first[4] = state.temporary_first_byte;
    first[0x0A] = state.temporary_auxiliary_byte;
    store_word(second, state.temporary_second_value);
    second[4] = state.temporary_second_byte;

    state.callback(static_cast<std::uint32_t>(state.slot));

    store_word(first, state.original_first_value);
    first[4] = state.original_first_byte;
    first[0x0A] = state.original_auxiliary_byte;
    store_word(second, state.original_second_value);
    second[4] = state.original_second_byte;
  }
  return AutoDllAutoSaveContinuation::kPatchedPathTarget;
}

}  // namespace caocao::native
