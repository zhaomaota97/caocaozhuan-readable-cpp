#include <caocao/native/action_dialog_mouse.hpp>

#include <caocao/native/dialog_owner_chain.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::size_t kViewHolderOffset = 0x04U;
constexpr std::size_t kOwnerGateOffset = 0x2cU;

void* load_pointer(const void* object, std::size_t offset) noexcept {
  std::uintptr_t value = 0;
  std::memcpy(&value,
              static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return reinterpret_cast<void*>(value);
}

std::uint32_t load_word(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value,
              static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::int32_t __stdcall system_get_window_long(
    void* window, std::int32_t index) noexcept {
  return ::GetWindowLongA(static_cast<HWND>(window), index);
}

void* __stdcall system_get_parent(void* window) noexcept {
  return static_cast<void*>(::GetParent(static_cast<HWND>(window)));
}

void* __cdecl system_find_dialog_owner(std::int32_t window) noexcept {
  return find_dialog_owner_46e7e6(window);
}

void __fastcall system_invoke_selection(
    void* receiver, void*, std::uint8_t selection) noexcept {
  auto** vtable = static_cast<void**>(load_pointer(receiver, 0));
  using Entry = void(__thiscall*)(void*, std::uint8_t);
  const auto entry = reinterpret_cast<Entry>(vtable[1]);
  entry(receiver, selection);
}

void* __stdcall system_get_capture() noexcept {
  return static_cast<void*>(::GetCapture());
}

void* __stdcall system_set_capture(void* window) noexcept {
  return static_cast<void*>(::SetCapture(static_cast<HWND>(window)));
}

std::int32_t __stdcall system_release_capture() noexcept {
  return ::ReleaseCapture();
}

constexpr ActionDialogMouseDependencies kDefaultDependencies = {
    &system_get_window_long,
    &system_get_parent,
    &system_find_dialog_owner,
    &hit_test_action_dialog_controls_469b7e,
    &system_invoke_selection,
    &system_get_capture,
    &system_set_capture,
    &system_release_capture,
};

ActionDialogMouseDependencies dependencies = kDefaultDependencies;

void* top_level_window(void* window) noexcept {
  auto& hooks = dependencies;
  while ((static_cast<std::uint32_t>(hooks.get_window_long(window, -16)) &
          0x40000000U) == 0x40000000U) {
    window = hooks.get_parent(window);
  }
  return window;
}

void invoke_selection(void* receiver, std::uint8_t selection) noexcept {
  dependencies.invoke_selection(receiver, nullptr, selection);
}

}  // namespace

ActionDialogMouseDependencies& action_dialog_mouse_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_mouse_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall can_begin_action_dialog_mouse_46a77f(
    void* receiver, void*) noexcept {
  void* const top = top_level_window(load_pointer(receiver, kViewHolderOffset));
  if (load_word(receiver, kOwnerGateOffset) == 0U &&
      dependencies.find_dialog_owner(
          static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(top))) ==
          nullptr) {
    return 1U;
  }
  return 0U;
}

std::uint32_t __fastcall begin_action_dialog_mouse_46a7e8(
    void* receiver, void*, std::uint32_t, std::uint32_t parameter) noexcept {
  // The native AND limits the value to 16 bits but the following comparison is
  // against the full 32-bit -1 value. Preserve this always-taken machine path.
  if ((parameter & 0xffffU) == 0xffffffffU) return 0U;
  if (can_begin_action_dialog_mouse_46a77f(receiver, nullptr) == 0U) return 0U;

  const auto selection = dependencies.hit_test_controls(receiver, nullptr);
  invoke_selection(receiver, selection);
  if (selection < 3U) {
    dependencies.set_capture(load_pointer(receiver, kViewHolderOffset));
    return 1U;
  }
  return 0U;
}

std::uint32_t __fastcall update_action_dialog_mouse_46a852(
    void* receiver, void*, std::uint32_t, std::uint32_t) noexcept {
  if (dependencies.get_capture() !=
      load_pointer(receiver, kViewHolderOffset)) {
    return 0U;
  }

  const auto selection = dependencies.hit_test_controls(receiver, nullptr);
  invoke_selection(receiver, selection);
  if (selection >= 3U) dependencies.release_capture();
  return 0U;
}

}  // namespace caocao::native
