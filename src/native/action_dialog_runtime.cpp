#include <caocao/native/action_dialog_runtime.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/window_state.hpp>

#include <windows.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

void* __stdcall default_get_item(void* dialog, int item_id) noexcept {
  return ::GetDlgItem(static_cast<HWND>(dialog), item_id);
}

std::int32_t __stdcall default_get_client_rect(
    void* window, void* rectangle) noexcept {
  return ::GetClientRect(static_cast<HWND>(window),
                         static_cast<RECT*>(rectangle));
}

void __fastcall default_paint_panel(
    void*, void*, void*, const void*, const char*, std::uint32_t) noexcept {}

std::uint32_t __fastcall default_action_reach(
    void*, void*, std::int32_t) noexcept {
  return 0U;
}

std::uint32_t __fastcall default_read_limit_field(void* object, void*) noexcept {
  return field_u32_472840(object);
}

void __fastcall default_process_draw_item(void*, void*, void*) noexcept {}

std::uint32_t __fastcall default_availability(
    void*, void*, std::int32_t) noexcept {
  return 0U;
}

std::uint32_t __fastcall default_lookup_identity(
    void* object, void*, std::int32_t action_index) noexcept {
  return query_action_identity_463f9c(object, nullptr, action_index);
}

std::uint32_t __stdcall default_set_text_color(
    void* device_context, std::uint32_t color) noexcept {
  return ::SetTextColor(static_cast<HDC>(device_context), color);
}

void* __fastcall default_get_image_list(void* holder, void*) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      field_u32_45f670(holder)));
}

void __fastcall default_refresh_columns(void*, void*) noexcept {}

constexpr ActionDialogRuntimeDependencies kDefaultDependencies = {
    &default_get_item,
    &default_get_client_rect,
    &default_paint_panel,
    &default_action_reach,
    &default_read_limit_field,
    &default_process_draw_item,
    &default_availability,
    &default_lookup_identity,
    &default_set_text_color,
    &default_get_image_list,
    &default_refresh_columns,
};

ActionDialogRuntimeDependencies dependencies = kDefaultDependencies;
std::array<std::uint8_t, 4> image_list_holder_492e18{};

void* load_pointer(const void* object, std::size_t offset) noexcept {
  void* value = nullptr;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

}  // namespace

ActionDialogRuntimeDependencies&
action_dialog_runtime_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_runtime_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void* action_dialog_runtime_image_list_holder_492e18() noexcept {
  return image_list_holder_492e18.data();
}

std::uint32_t __fastcall paint_action_dialog_item_4663f9(
    void* object, void*, void* device_context, void* window) noexcept {
  auto& hooks = dependencies;
  void* const item = hooks.get_item(load_pointer(object, 0x0cU), 0x564);
  if (window != item) return 0U;

  std::array<std::int32_t, 4> rectangle{};
  (void)hooks.get_client_rect(window, rectangle.data());
  hooks.paint_panel(static_cast<std::uint8_t*>(object) + 0x54U, nullptr,
                    device_context, rectangle.data(), nullptr, 9U);
  return 0U;
}

std::uint32_t __fastcall can_use_action_4659f9(
    void* object, void*, std::int32_t action_index) noexcept {
  if (action_index < 0) return 0U;
  auto& hooks = dependencies;
  const auto reach = hooks.action_reach(object, nullptr, action_index);
  const auto limit = hooks.read_limit_field(load_pointer(object, 0x50U),
                                            nullptr);
  return reach <= limit ? 1U : 0U;
}

void __fastcall color_action_draw_item_4670b5(
    void* object, void*, void* draw_item) noexcept {
  auto& hooks = dependencies;
  hooks.process_draw_item(object, nullptr, draw_item);

  const auto action_index = static_cast<std::int32_t>(load_u32(draw_item, 0x08U));
  const auto selected = get_send_message_entry()(
      load_pointer(object, 0x10U), 0x102cU,
      static_cast<std::uintptr_t>(static_cast<std::uint32_t>(action_index)),
      2) == 2;
  const auto identity = hooks.lookup_identity(object, nullptr, action_index);
  if (!selected) {
    const auto* const record = reinterpret_cast<const std::uint8_t*>(
        static_cast<std::uintptr_t>(identity));
    if (hooks.availability(object, nullptr, action_index) != 0U &&
        record[1] == 0xc8U) {
      (void)hooks.set_text_color(load_pointer(draw_item, 0x18U), 0x00ff0000U);
    }
  }
}

void __fastcall refresh_action_dialog_image_list_4676ef(
    void* object, void*) noexcept {
  auto& hooks = dependencies;
  void* const image_list = hooks.get_image_list(
      action_dialog_runtime_image_list_holder_492e18(), nullptr);
  (void)get_send_message_entry()(
      load_pointer(object, 0x10U), 0x1003U, 1U,
      static_cast<std::intptr_t>(reinterpret_cast<std::uintptr_t>(image_list)));
  hooks.refresh_columns(object, nullptr);
}

}  // namespace caocao::native
