#include <caocao/native/window_transition.hpp>

#include <caocao/native/bitmap_surface.hpp>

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

std::int32_t __stdcall default_is_window_visible(void* window) noexcept {
  return ::IsWindowVisible(static_cast<HWND>(window));
}

void* __stdcall default_get_device_context(void* window) noexcept {
  return ::GetDC(static_cast<HWND>(window));
}

std::int32_t __stdcall default_release_device_context(
    void* window, void* device_context) noexcept {
  return ::ReleaseDC(static_cast<HWND>(window),
                     static_cast<HDC>(device_context));
}

std::int32_t __stdcall default_invalidate_rect(
    void* window, const void* rectangle, std::int32_t erase) noexcept {
  return ::InvalidateRect(static_cast<HWND>(window),
                          static_cast<const RECT*>(rectangle), erase);
}

std::int32_t __stdcall default_update_window(void* window) noexcept {
  return ::UpdateWindow(static_cast<HWND>(window));
}

void __cdecl default_release_string_object_462d7c(void*) noexcept {
}

void __cdecl default_deactivate_string_object_462dc9(void*) noexcept {
}

void __cdecl default_release_secondary_object_46308d(void*) noexcept {
}

void __cdecl default_deactivate_secondary_object_463111(void*) noexcept {
}

void __cdecl default_begin_visible_462bde(void*) noexcept {
}

void __cdecl default_end_visible_462cf4(void*) noexcept {
}

void* __cdecl default_initialize_surface_409b08(
    void* object, void* device_context) noexcept {
  return initialize_surface_bitmap_409b08(object, device_context);
}

void* __cdecl default_refresh_surface_40a51c(void* object) noexcept {
  return refresh_surface_bitmap_40a51c(object);
}

WindowTransitionDependencies dependencies{
    &default_is_window,
    &default_lock_window_update,
    &retain_window_activation_462d7c,
    &release_window_activation_462dc9,
    &retain_window_surface_46308d,
    &release_window_surface_463111,
    &default_is_window_visible,
    &default_get_device_context,
    &default_release_device_context,
    &default_invalidate_rect,
    &default_update_window,
    &default_begin_visible_462bde,
    &default_end_visible_462cf4,
    &default_initialize_surface_409b08,
    &default_refresh_surface_40a51c,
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

std::uint32_t load_u32(const void* address) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, address, sizeof(value));
  return value;
}

void store_u32(void* address, std::uint32_t value) noexcept {
  std::memcpy(address, &value, sizeof(value));
}

void* load_pointer(const void* address) noexcept {
  void* value = nullptr;
  std::memcpy(&value, address, sizeof(value));
  return value;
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
      &retain_window_activation_462d7c,
      &release_window_activation_462dc9,
      &retain_window_surface_46308d,
      &release_window_surface_463111,
      &default_is_window_visible,
      &default_get_device_context,
      &default_release_device_context,
      &default_invalidate_rect,
      &default_update_window,
      &default_begin_visible_462bde,
      &default_end_visible_462cf4,
      &default_initialize_surface_409b08,
      &default_refresh_surface_40a51c,
  };
}

void retain_window_activation_462d7c(void* object) noexcept {
  void* const window = object_window(object);
  if (dependencies.is_window(window) != 0 &&
      dependencies.is_window_visible(
          load_pointer(subobject(object, 0x0cU))) != 0 &&
      load_u32(subobject(object, 0x14U)) == 0U) {
    dependencies.begin_visible_462bde(object);
  }
  store_u32(subobject(object, 0x14U),
            load_u32(subobject(object, 0x14U)) + 1U);
}

void release_window_activation_462dc9(void* object) noexcept {
  const auto remaining = load_u32(subobject(object, 0x14U)) - 1U;
  store_u32(subobject(object, 0x14U), remaining);
  if (remaining == 0U && dependencies.is_window(object_window(object)) != 0) {
    dependencies.end_visible_462cf4(object);
    return;
  }
  if (static_cast<std::int32_t>(remaining) < 0) {
    store_u32(subobject(object, 0x14U), 0U);
  }
}

void retain_window_surface_46308d(void* object) noexcept {
  void* const window = object_window(object);
  if (dependencies.is_window(window) != 0 &&
      load_u32(subobject(object, 0x0cU)) == 0U) {
    void* const device_context = dependencies.get_device_context(window);
    (void)dependencies.initialize_surface_409b08(
        subobject(object, 0x10U), device_context);
    (void)dependencies.release_device_context(window, device_context);
    (void)dependencies.invalidate_rect(window, nullptr, 0);
    (void)dependencies.update_window(window);
  }
  store_u32(subobject(object, 0x0cU),
            load_u32(subobject(object, 0x0cU)) + 1U);
}

void release_window_surface_463111(void* object) noexcept {
  const auto remaining = load_u32(subobject(object, 0x0cU)) - 1U;
  store_u32(subobject(object, 0x0cU), remaining);
  void* const window = object_window(object);
  if (remaining == 0U && dependencies.is_window(window) != 0) {
    (void)dependencies.refresh_surface_40a51c(subobject(object, 0x10U));
    (void)dependencies.invalidate_rect(window, nullptr, 0);
    (void)dependencies.update_window(window);
    return;
  }
  if (static_cast<std::int32_t>(remaining) < 0) {
    store_u32(subobject(object, 0x0cU), 0U);
  }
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
