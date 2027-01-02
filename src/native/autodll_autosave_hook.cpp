#include <caocao/native/autodll_autosave_hook.hpp>

#include <caocao/native/autodll_autosave_configuration.hpp>
#include <caocao/native/native_module_addresses.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <cstddef>
#include <cstdio>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

namespace caocao::native {
namespace {

AutoDllAutoSaveHookState default_state{};
AutoDllAutoSaveGameMemory default_memory{};

constexpr std::uintptr_t kNativeStatePreferredAddress = 0x10009038U;
constexpr std::uintptr_t kNativeFirstEntry = 0x0041B1F4U;
constexpr std::uintptr_t kNativeSecondEntry = 0x0041B4E7U;

static_assert(offsetof(AutoDllAutoSaveHookState, enabled) == 0x00U);
static_assert(offsetof(AutoDllAutoSaveHookState, slot) == 0x04U);
static_assert(offsetof(AutoDllAutoSaveHookState, callback) == 0x08U);
static_assert(offsetof(AutoDllAutoSaveHookState, original_first_value) ==
              0x0CU);
static_assert(offsetof(AutoDllAutoSaveHookState, original_first_byte) ==
              0x10U);
static_assert(offsetof(AutoDllAutoSaveHookState, temporary_first_value) ==
              0x14U);
static_assert(offsetof(AutoDllAutoSaveHookState, temporary_first_byte) ==
              0x18U);
static_assert(offsetof(AutoDllAutoSaveHookState, original_auxiliary_byte) ==
              0x19U);
static_assert(offsetof(AutoDllAutoSaveHookState, temporary_auxiliary_byte) ==
              0x1AU);
static_assert(offsetof(AutoDllAutoSaveHookState, original_second_value) ==
              0x1CU);
static_assert(offsetof(AutoDllAutoSaveHookState, original_second_byte) ==
              0x20U);
static_assert(offsetof(AutoDllAutoSaveHookState, temporary_second_value) ==
              0x24U);
static_assert(offsetof(AutoDllAutoSaveHookState, temporary_second_byte) ==
              0x28U);

AutoDllAutoSaveHookDependencies dependencies{&default_state, default_memory};

bool uses_native_state(const AutoDllAutoSaveHookState* state) noexcept {
  return state == &default_state && native_image_is_mapped();
}

AutoDllAutoSaveHookState& state_value(
    AutoDllAutoSaveHookState* state) noexcept {
  return uses_native_state(state)
             ? *reinterpret_cast<AutoDllAutoSaveHookState*>(
                   autodll_native_address(kNativeStatePreferredAddress))
             : *state;
}

void store_word(std::uint8_t* destination, std::uint32_t value) noexcept {
  std::memcpy(destination, &value, sizeof(value));
}

bool bytes_are_writable(const std::uint8_t* address,
                        std::size_t size) noexcept {
  MEMORY_BASIC_INFORMATION information{};
  if (address == nullptr || size == 0U ||
      ::VirtualQuery(address, &information, sizeof(information)) == 0 ||
      information.State != MEM_COMMIT ||
      (information.Protect & (PAGE_NOACCESS | PAGE_GUARD)) != 0) {
    return false;
  }
  const auto start = reinterpret_cast<std::uintptr_t>(address);
  const auto end = start + size;
  const auto region_end =
      reinterpret_cast<std::uintptr_t>(information.BaseAddress) +
      information.RegionSize;
  return end >= start && end <= region_end &&
         (information.Protect & (PAGE_READWRITE | PAGE_EXECUTE_READWRITE |
                                 PAGE_WRITECOPY | PAGE_EXECUTE_WRITECOPY)) != 0;
}

bool callback_is_executable(const void* callback) noexcept {
  if (callback == nullptr) return false;
  MEMORY_BASIC_INFORMATION information{};
  if (::VirtualQuery(callback, &information, sizeof(information)) == 0) {
    return false;
  }
  if (information.State != MEM_COMMIT ||
      (information.Protect & (PAGE_NOACCESS | PAGE_GUARD)) != 0) {
    return false;
  }
  switch (information.Protect & 0xffU) {
    case PAGE_EXECUTE:
    case PAGE_EXECUTE_READ:
    case PAGE_EXECUTE_READWRITE:
    case PAGE_EXECUTE_WRITECOPY:
      return true;
    default:
      return false;
  }
}

}  // namespace

AutoDllAutoSaveHookDependencies& autodll_autosave_hook_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_autosave_hook_dependencies() noexcept {
  if (!native_image_is_mapped()) default_state = AutoDllAutoSaveHookState{};
  default_memory = AutoDllAutoSaveGameMemory{};
  dependencies = {&default_state, default_memory};
}

AutoDllAutoSaveContinuation __cdecl run_autodll_autosave_hook(
    bool zero_flag) noexcept {
  if (zero_flag) return AutoDllAutoSaveContinuation::kZeroFlagTarget;

  auto& hooks = dependencies;
  auto& state = state_value(hooks.state);
  const bool native_state = uses_native_state(hooks.state);
  const bool enabled = native_state
                           ? state.enabled != 0U
                           : hooks.state == &default_state
                                 ? autodll_autosave_enable_auto_save_fallback()
                                 : state.enabled != 0U;
  const auto slot = native_state
                        ? state.slot
                        : hooks.state == &default_state
                              ? autodll_autosave_slot_fallback()
                              : state.slot;
  const bool has_injected_memory =
      hooks.memory.first_entry != nullptr || hooks.memory.second_entry != nullptr;
  auto* const first = has_injected_memory
                          ? hooks.memory.first_entry
                          : reinterpret_cast<std::uint8_t*>(
                                kNativeFirstEntry);
  auto* const second = has_injected_memory
                           ? hooks.memory.second_entry
                           : reinterpret_cast<std::uint8_t*>(
                                 kNativeSecondEntry);
  if (enabled) {
    // The two records are executable game-code fixups in the original DLL.
    // The code-only host keeps every native executable section read-only, so
    // its translated equivalent invokes the configured save callback without
    // attempting an impossible self-modification. Injected test records remain
    // writable and still exercise the complete patch/restore contract.
    const bool can_patch = bytes_are_writable(first, 0x0BU) &&
                           bytes_are_writable(second, 5U);
    if (can_patch) {
      store_word(first, state.temporary_first_value);
      first[4] = state.temporary_first_byte;
      first[0x0A] = state.temporary_auxiliary_byte;
      store_word(second, state.temporary_second_value);
      second[4] = state.temporary_second_byte;
    }

    if (callback_is_executable(
            reinterpret_cast<const void*>(state.callback))) {
      state.callback(static_cast<std::uint32_t>(slot));
    } else {
      // The code-only host maps the original executable with its code
      // sections protected read-only, so the real AutoDLLCore callback
      // (the game's save-progress routine at 0x0041B16A) cannot run.
      // Skip the native callback instead of faulting on the protected page.
      std::fprintf(stderr,
                   "autodll autosave: skipped non-executable native "
                   "callback=%p slot=%d\n",
                   reinterpret_cast<const void*>(state.callback),
                   static_cast<int>(slot));
      std::fflush(stderr);
    }

    if (can_patch) {
      store_word(first, state.original_first_value);
      first[4] = state.original_first_byte;
      first[0x0A] = state.original_auxiliary_byte;
      store_word(second, state.original_second_value);
      second[4] = state.original_second_byte;
    }
  }
  return AutoDllAutoSaveContinuation::kPatchedPathTarget;
}

}  // namespace caocao::native
