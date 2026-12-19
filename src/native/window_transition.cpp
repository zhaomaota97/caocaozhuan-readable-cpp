#include <caocao/native/window_transition.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::size_t kWindowHandleOffset = 8U;
constexpr std::size_t kFirstStringObjectOffset = 0x18U;
constexpr std::size_t kSecondStringObjectOffset = 0x4cU;
constexpr std::size_t kThirdStringObjectOffset = 0x80U;
constexpr std::size_t kFirstSecondaryObjectOffset = 0xb4U;
constexpr std::size_t kSecondSecondaryObjectOffset = 0xe0U;

std::int32_t __stdcall default_is_window(void* window) noexcept {
  return ::IsWindow(static_cast<HWND>(window));
}

std::int32_t __stdcall default_lock_window_update(void* window) noexcept {
  return ::LockWindowUpdate(static_cast<HWND>(window));
}

void __cdecl default_release_string_object_462d7c(void*) noexcept {
}

void __cdecl default_deactivate_string_object_462dc9(void*) noexcept {
}

void __cdecl default_release_secondary_object_46308d(void*) noexcept {
}

void __cdecl default_deactivate_secondary_object_463111(void*) noexcept {
}

WindowTransitionDependencies dependencies{
    &default_is_window,
    &default_lock_window_update,
    &default_release_string_object_462d7c,
    &default_deactivate_string_object_462dc9,
    &default_release_secondary_object_46308d,
    &default_deactivate_secondary_object_463111,
};

alignas(8) std::uint8_t transition_window_storage_4b6a98[0x10c]{};

void* subobject(void* object, std::size_t offset) noexcept {
  return static_cast<std::uint8_t*>(object) + offset;
}

void* object_window(void* object) noexcept {
  void* window = nullptr;
  std::memcpy(&window, subobject(object, kWindowHandleOffset),
              sizeof(window));
  return window;
}

}  // namespace

WindowTransitionDependencies& window_transition_dependencies() noexcept {
  return dependencies;
}

void* transition_window_object_4b6a98() noexcept {
  return transition_window_storage_4b6a98;
}

void reset_window_transition_dependencies() noexcept {
  dependencies = {
      &default_is_window,
      &default_lock_window_update,
      &default_release_string_object_462d7c,
      &default_deactivate_string_object_462dc9,
      &default_release_secondary_object_46308d,
      &default_deactivate_secondary_object_463111,
  };
}

void release_transition_object_475efa(void* object) noexcept {
  dependencies.release_string_object_462d7c(
      subobject(object, kFirstStringObjectOffset));
  dependencies.release_string_object_462d7c(
      subobject(object, kSecondStringObjectOffset));
  dependencies.release_string_object_462d7c(
      subobject(object, kThirdStringObjectOffset));
  dependencies.release_secondary_object_46308d(
      subobject(object, kFirstSecondaryObjectOffset));
  dependencies.release_secondary_object_46308d(
      subobject(object, kSecondSecondaryObjectOffset));
}

void flush_transition_object_475f45(void* object) noexcept {
  if (dependencies.is_window(object_window(object)) != 0) {
    (void)dependencies.lock_window_update(object_window(object));
  }
  dependencies.deactivate_string_object_462dc9(
      subobject(object, kFirstStringObjectOffset));
  dependencies.deactivate_string_object_462dc9(
      subobject(object, kSecondStringObjectOffset));
  dependencies.deactivate_string_object_462dc9(
      subobject(object, kThirdStringObjectOffset));
  if (dependencies.is_window(object_window(object)) != 0) {
    (void)dependencies.lock_window_update(nullptr);
  }
  dependencies.deactivate_secondary_object_463111(
      subobject(object, kFirstSecondaryObjectOffset));
  dependencies.deactivate_secondary_object_463111(
      subobject(object, kSecondSecondaryObjectOffset));
}

}  // namespace caocao::native
