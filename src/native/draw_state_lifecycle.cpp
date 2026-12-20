#include <caocao/native/draw_state_lifecycle.hpp>

#include <caocao/native/composite_constructors.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

std::uint32_t __stdcall system_enable_window(
    std::uint32_t window, std::uint32_t enable) noexcept {
  return static_cast<std::uint32_t>(::EnableWindow(
      reinterpret_cast<HWND>(static_cast<std::uintptr_t>(window)),
      static_cast<BOOL>(enable)));
}

std::uint32_t __fastcall destroy_child_adapter(
    void* object, void*, std::uint32_t flags) noexcept {
  (void)destroy_draw_state_473110(object, nullptr, flags);
  return 0U;
}

std::uint32_t __fastcall unregister_base_adapter(
    void* object, void*) noexcept {
  destroy_base_object_helper_4628be(object);
  return 0U;
}

std::uint32_t __fastcall destroy_base_adapter(
    void* object, void*) noexcept {
  destroy_base_object_46279f(object);
  return 0U;
}

constexpr DrawStateLifecycleDependencies kDefaultDependencies = {
    &system_enable_window,
    &destroy_child_adapter,
    &unregister_base_adapter,
    &destroy_base_adapter,
};

DrawStateLifecycleDependencies dependencies = kDefaultDependencies;

std::uint32_t load_u32(const void* address) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, address, sizeof(value));
  return value;
}

void store_u32(void* address, std::uint32_t value) noexcept {
  std::memcpy(address, &value, sizeof(value));
}

void* field_address(void* object, std::uintptr_t offset) noexcept {
  return reinterpret_cast<void*>(
      reinterpret_cast<std::uintptr_t>(object) + offset);
}

void* integer_pointer(std::uint32_t value) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}

}  // namespace

DrawStateLifecycleDependencies&
draw_state_lifecycle_dependencies() noexcept {
  return dependencies;
}

void reset_draw_state_lifecycle_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall cleanup_draw_state_46e377(
    void* object, void*) noexcept {
  store_u32(object, 0x004865E0U);
  (void)destroy_child_draw_state_46e77e(object, nullptr);
  return draw_state_lifecycle_dependencies().destroy_base_46279f(
      object, nullptr);
}

std::uint32_t __fastcall destroy_child_draw_state_46e77e(
    void* object, void*) noexcept {
  const auto child_value = load_u32(field_address(object, 0x0CU));
  if (child_value != 0U) {
    auto* child = integer_pointer(child_value);
    (void)destroy_child_draw_state_46e77e(child, nullptr);
    if (load_u32(field_address(object, 0x0CU)) != 0U) {
      (void)draw_state_lifecycle_dependencies().destroy_child_473110(
          child, nullptr, 1U);
    }
    store_u32(field_address(object, 0x0CU), 0U);
  }

  const auto result = disable_and_unregister_46e749(object, nullptr);
  store_u32(field_address(object, 0x10U), 0U);
  return result;
}

std::uint32_t __fastcall disable_and_unregister_46e749(
    void* object, void*) noexcept {
  auto& access = draw_state_lifecycle_dependencies();
  if (load_u32(field_address(object, 0x14U)) != 0U) {
    (void)access.enable_window(
        load_u32(field_address(object, 0x08U)), 0U);
    store_u32(field_address(object, 0x14U), 0U);
  }
  return access.unregister_base_4628be(object, nullptr);
}

}  // namespace caocao::native
