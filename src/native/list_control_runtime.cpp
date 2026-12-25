#include <caocao/native/list_control_runtime.hpp>

#include <caocao/native/action_dialog_runtime.hpp>
#include <caocao/native/action_panel_runtime.hpp>
#include <caocao/native/draw_state_wrappers.hpp>
#include <caocao/native/native_object.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/window_teardown_chain.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <commctrl.h>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kActionTableBase = 0x004AE4E0U;
constexpr std::uint32_t kActionTableStride = 0x3CU;
constexpr std::uintptr_t kNativeListWindow = 0x004B601CU;
constexpr std::uintptr_t kNativeMainWindow = 0x004B6A68U;
constexpr std::uintptr_t kNativeTracker = 0x004B68E8U;
constexpr std::uintptr_t kNativeImageList = 0x004B68D0U;
constexpr std::uintptr_t kNativeImageListCount = 0x004B68D4U;

void* list_window = nullptr;
void* main_window_settings_dialog_state = nullptr;
void* tracker = nullptr;
void* image_list = nullptr;
std::int32_t image_list_count = 0;

void*& list_window_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<void**>(kNativeListWindow);
  }
  return list_window;
}

void*& main_window_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<void**>(kNativeMainWindow);
  }
  return main_window_settings_dialog_state;
}

void*& tracker_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<void**>(kNativeTracker);
  }
  return tracker;
}

void*& image_list_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<void**>(kNativeImageList);
  }
  return image_list;
}

std::int32_t& image_list_count_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::int32_t*>(kNativeImageListCount);
  }
  return image_list_count;
}

std::uint32_t __fastcall default_draw_state(
    void* receiver, void* unused_edx, std::uint32_t device_context,
    std::uint32_t window) noexcept {
  return draw_state_default_draw_state(
      receiver, unused_edx, device_context, window);
}

std::uint32_t __fastcall default_paint_item(
    void* object, void* unused_edx, void* device_context,
    void* window) noexcept {
  return paint_action_dialog_item_default_paint_item(
      object, unused_edx, device_context, window);
}

std::uint32_t default_lookup(
    const void* head, std::uint32_t key, std::uint32_t* output) noexcept {
  return lookup_linked_list_value(head, key, output);
}

int __stdcall system_show_window(void* window, int command) noexcept {
  return ::ShowWindow(static_cast<HWND>(window), command);
}

void* __stdcall system_set_parent(void* window, void* parent) noexcept {
  return static_cast<void*>(::SetParent(
      static_cast<HWND>(window), static_cast<HWND>(parent)));
}

void __fastcall default_destroy_window_chain(void* receiver) noexcept {
  destroy_window_chain(receiver);
}

void* __stdcall system_get_parent(void* window) noexcept {
  return static_cast<void*>(::GetParent(static_cast<HWND>(window)));
}

void* __stdcall system_set_active_window(void* window) noexcept {
  return static_cast<void*>(::SetActiveWindow(static_cast<HWND>(window)));
}

int __stdcall system_destroy_window(void* window) noexcept {
  return ::DestroyWindow(static_cast<HWND>(window));
}

int __stdcall system_destroy_image_list(void* value) noexcept {
  return ::ImageList_Destroy(static_cast<HIMAGELIST>(value));
}

void __fastcall default_reset_action_panel(void* object) noexcept {
  reset_action_panel_state(object, nullptr);
}

constexpr ListControlRuntimeDependencies kDefaultDependencies = {
    &default_draw_state,
    &default_paint_item,
    &indexed_byte_default_indexed_class_byte,
    &default_lookup,
    &system_show_window,
    &system_set_parent,
    &default_destroy_window_chain,
    &system_get_parent,
    &system_set_active_window,
    &system_destroy_window,
    &system_destroy_image_list,
    &default_reset_action_panel,
};

ListControlRuntimeDependencies dependencies = kDefaultDependencies;

std::uint32_t load_u32(const void* base, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value,
              static_cast<const std::uint8_t*>(base) + offset,
              sizeof(value));
  return value;
}

void store_u32(void* base, std::size_t offset, std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(base) + offset,
              &value, sizeof(value));
}

void* pointer(std::uint32_t value) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}

std::uint32_t value(const void* pointer_value) noexcept {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer_value));
}

}  // namespace

ListControlRuntimeDependencies& list_control_runtime_dependencies() noexcept {
  return dependencies;
}

void reset_list_control_runtime_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void set_list_control_window(void* window) noexcept {
  list_window_storage() = window;
}

void* list_control_window_default_list_window() noexcept {
  return list_window_storage();
}

void set_list_control_main_window(void* window) noexcept {
  main_window_storage() = window;
}

void* list_control_main_window() noexcept {
  return main_window_storage();
}

void* list_control_tracker() noexcept {
  return tracker_storage();
}

void set_list_control_tracker(void* value) noexcept {
  tracker_storage() = value;
}

void set_list_control_image_list(void* value) noexcept {
  image_list_storage() = value;
}

std::int32_t& list_control_image_list_count() noexcept {
  return image_list_count_storage();
}

std::uint32_t __fastcall paint_list_control(
    void* receiver, void*, void* device_context, void* window) noexcept {
  auto& hooks = list_control_runtime_dependencies();
  (void)hooks.draw_state(
      receiver, nullptr, value(device_context), value(window));
  return hooks.paint_item(
      static_cast<std::uint8_t*>(receiver) + 0x24U,
      nullptr, device_context, window);
}

std::uint32_t __fastcall list_control_table_byte(
    void*, void*, std::uint32_t row, std::uint32_t column) noexcept {
  const auto object = pointer(
      kActionTableBase + (row & 0xFFU) * kActionTableStride);
  return list_control_runtime_dependencies().indexed_byte(
      object, column & 0xFFU);
}

std::uint32_t list_control_lookup(std::uint32_t key) noexcept {
  std::uint32_t output = 0;
  if (tracker_storage() == nullptr ||
      list_control_runtime_dependencies().lookup_value(
          tracker_storage(), key, &output) == 0U) {
    output = 0;
  }
  return output;
}

void __fastcall hide_reparent_list_control(void* receiver) noexcept {
  auto& hooks = list_control_runtime_dependencies();
  (void)hooks.show_window(list_window_storage(), 0);
  (void)hooks.set_parent(
      list_window_storage(), main_window_storage());
  hooks.destroy_window_chain(receiver);
}

void __fastcall destroy_list_control_window(void* receiver) noexcept {
  auto& hooks = list_control_runtime_dependencies();
  store_u32(receiver, 0x28U, 0U);
  void* const window = pointer(load_u32(receiver, 4U));
  (void)hooks.set_active_window(hooks.get_parent(window));
  (void)hooks.destroy_window(window);
}

void __fastcall release_list_control_image_list(void* receiver) noexcept {
  auto& hooks = list_control_runtime_dependencies();
  auto& count = image_list_count_storage();
  auto& images = image_list_storage();
  if (count > 0) {
    --count;
    if (count == 0) {
      (void)hooks.destroy_image_list(images);
      images = nullptr;
    }
  }
  hooks.reset_action_panel(receiver);
}

}  // namespace caocao::native
