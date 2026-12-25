#include <caocao/native/action_dialog_class_list.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/bitmap_surface.hpp>
#include <caocao/native/file_open.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/native_message_dialog.hpp>
#include <caocao/native/trivial_calls.hpp>
#include <caocao/native/window_control_helpers.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <commctrl.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kColumnCount = 14U;
constexpr std::uint32_t kImageCount = 28U;
constexpr std::uint32_t kFirstImageResource = 100U;
constexpr std::uint32_t kInsertColumnMessage = 0x101BU;
constexpr std::uint32_t kSetImageListMessage = 0x1003U;
constexpr std::uint32_t kImageListFlags = 0xFEU;
constexpr std::int32_t kImageWidth = 0x30;
constexpr std::int32_t kImageHeight = 0x30;
constexpr std::uint32_t kColumnMask = 0x0FU;
constexpr std::int32_t kLeadingColumnStyle = 0;
constexpr std::int32_t kTrailingColumnStyle = 2;
constexpr std::uintptr_t kNativeImageList = 0x004B68D0U;
constexpr std::uintptr_t kNativeImageListUsers = 0x004B68D4U;

// The original table stores fourteen fixed-width, NUL-terminated GBK labels.
constexpr std::array<std::array<char, 5>, kColumnCount> kClassLabels{{
    {{'\xB5', '\xD8', '\xD0', '\xCE', '\0'}},  // terrain
    {{'\xBE', '\xFD', '\xD6', '\xF7', '\0'}},  // defense
    {{'\xB2', '\xBD', '\xB1', '\xF8', '\0'}},  // infantry
    {{'\xB9', '\xAD', '\xB1', '\xF8', '\0'}},  // archer
    {{'\xC6', '\xEF', '\xB1', '\xF8', '\0'}},  // cavalry
    {{'\xB9', '\xAD', '\xC6', '\xEF', '\0'}},  // mounted archer
    {{'\xC5', '\xDA', '\xB3', '\xB5', '\0'}},  // ballista
    {{'\xCE', '\xE4', '\xCA', '\xF5', '\0'}},  // martial artist
    {{'\xD4', '\xF4', '\xB1', '\xF8', '\0'}},  // bandit
    {{'\xB2', '\xDF', '\xCA', '\xBF', '\0'}},  // strategist
    {{'\xB7', '\xE7', '\xCB', '\xAE', '\0'}},  // geomancer
    {{'\xB5', '\xC0', '\xCA', '\xBF', '\0'}},  // Taoist
    {{'\xC6', '\xEF', '\xB2', '\xDF', '\0'}},  // mounted strategist
    {{'\xCE', '\xE8', '\xC4', '\xEF', '\0'}},  // dancer
}};

constexpr char kTextFormat[] = "%s";
constexpr char kModuleName[] = "MapAtr.dll";
constexpr char kOutOfMemory[] = "\xC4\xDA\xB4\xE6\xB2\xBB\xD7\xE3\xA1\xA3";

struct ActionDialogColumnRecord {
  std::uint32_t mask;
  std::int32_t style;
  std::int32_t width;
  std::uintptr_t text;
};

template <typename T>
T load_value(const void* object, std::size_t offset) noexcept {
  T value{};
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

template <typename T>
void store_value(void* object, std::size_t offset, T value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

std::int32_t __fastcall default_query_width(
    void* object, void*, std::uint32_t index) noexcept {
  const auto vtable = load_value<std::uintptr_t>(object, 0U);
  using Entry = std::int32_t(__fastcall*)(void*, void*, std::uint32_t);
  const auto entry = *reinterpret_cast<const Entry*>(vtable + 0x14U);
  return entry(object, nullptr, index);
}

int __cdecl default_format_text(
    char* output, const char* format, const char* text) noexcept {
  return std::snprintf(output, 8U, format, text);
}

std::intptr_t __stdcall default_send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return ::SendMessageA(static_cast<HWND>(window), message,
                        static_cast<WPARAM>(wparam),
                        static_cast<LPARAM>(lparam));
}

void* __stdcall default_create_image_list(
    std::int32_t width, std::int32_t height, std::uint32_t flags,
    std::int32_t initial, std::int32_t grow) noexcept {
  return ::ImageList_Create(width, height, flags, initial, grow);
}

const char* __cdecl default_build_module_path(const char* file_name) noexcept {
  return build_current_directory_path(file_name);
}

void* __stdcall default_load_library(const char* file_name) noexcept {
  return ::LoadLibraryA(file_name);
}

void* __fastcall default_initialize_surface(void* surface, void*) noexcept {
  for (std::uint32_t index = 0; index < 7U; ++index) {
    store_value<std::uint32_t>(surface, index * 4U, 0U);
  }
  return surface;
}

bool __cdecl default_load_bitmap(
    void* surface, void* module, std::uint32_t resource_id) noexcept {
  return load_bitmap_resource(surface, module, resource_id);
}

void* __cdecl default_refresh_bitmap(void* surface) noexcept {
  return refresh_surface_bitmap(surface);
}

std::int32_t __stdcall default_add_image(
    void* image_list, void* color, void* mask) noexcept {
  return ::ImageList_Add(static_cast<HIMAGELIST>(image_list),
                         static_cast<HBITMAP>(color),
                         static_cast<HBITMAP>(mask));
}

void __fastcall default_destroy_surface(void* surface, void*) noexcept {
  destroy_surface_default_destroy_surface_slot_1(surface);
}

std::int32_t __stdcall default_free_library(void* module) noexcept {
  return ::FreeLibrary(static_cast<HMODULE>(module));
}

void __fastcall default_destroy_surface_holder(void* surface, void*) noexcept {
  destroy_surface_default_destroy_surface_slot_2(surface, nullptr);
}

void __cdecl default_show_error(const char* text) noexcept {
  show_native_error_message(text);
}

std::intptr_t __fastcall default_notify_item(void* object, void*) noexcept {
  return notify_window_control_1004(object);
}

bool __fastcall default_insert_item(
    void* object, void*, std::uint32_t action,
    std::uintptr_t value) noexcept {
  return insert_action_request(
      object, nullptr, action,
      reinterpret_cast<const void*>(value));
}

void __fastcall default_relayout(void* object, void*) noexcept {
  relayout_action_panel(object, nullptr);
}

constexpr ActionDialogClassListDependencies kDefaultDependencies = {
    &assign_action_layout_array,
    &default_query_width,
    &default_format_text,
    &default_send_message,
    &default_create_image_list,
    &default_build_module_path,
    &default_load_library,
    &default_initialize_surface,
    &default_load_bitmap,
    &default_refresh_bitmap,
    &default_add_image,
    &default_destroy_surface,
    &default_free_library,
    &default_destroy_surface_holder,
    &default_show_error,
    &default_notify_item,
    &default_insert_item,
    &default_relayout,
};

ActionDialogClassListDependencies dependencies = kDefaultDependencies;
std::uint32_t class_image_list = 0;
std::uint32_t class_image_list_users = 0;

std::uint32_t& class_image_list_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(kNativeImageList);
  }
  return class_image_list;
}

std::uint32_t& class_image_list_users_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(kNativeImageListUsers);
  }
  return class_image_list_users;
}

}  // namespace

ActionDialogClassListDependencies&
action_dialog_class_list_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_class_list_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t action_dialog_class_image_list() noexcept {
  return class_image_list_storage();
}

std::uint32_t action_dialog_class_image_list_users() noexcept {
  return class_image_list_users_storage();
}

void set_action_dialog_class_image_list(
    std::uint32_t image_list, std::uint32_t users) noexcept {
  class_image_list_storage() = image_list;
  class_image_list_users_storage() = users;
}

void __fastcall initialize_action_dialog_class_list(void* object, void*) noexcept {
  auto& hooks = dependencies;
  std::array<std::uint32_t, kColumnCount> layout{};
  for (std::uint32_t index = 0; index < kColumnCount; ++index) {
    layout[index] = index - 1U;
  }
  hooks.assign_layout(
      object, nullptr, static_cast<std::uint8_t>(kColumnCount), layout.data());

  const auto column_count =
      static_cast<std::uint32_t>(load_value<std::uint8_t>(object, 0x14U));
  const auto window = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(load_value<std::uint32_t>(object, 0x10U)));
  ActionDialogColumnRecord column{kColumnMask, 0, 0, 0};
  char text[8]{};
  for (std::uint32_t index = 0; index < column_count; ++index) {
    const auto* const label = kClassLabels[index].data();
    (void)hooks.format_text(text, kTextFormat, label);
    column.style = index == 0U ? kLeadingColumnStyle : kTrailingColumnStyle;
    column.width = hooks.query_width(object, nullptr, index);
    column.text = reinterpret_cast<std::uintptr_t>(text);
    (void)hooks.send_message(
        window, kInsertColumnMessage, index,
        static_cast<std::intptr_t>(reinterpret_cast<std::uintptr_t>(&column)));
  }

  store_value<std::uint32_t>(object, 0x1CU, 0U);
  auto& image_list = class_image_list_storage();
  auto& image_list_users = class_image_list_users_storage();
  if (image_list == 0U) {
    auto* const created = hooks.create_image_list(
        kImageWidth, kImageHeight, kImageListFlags,
        static_cast<std::int32_t>(kImageCount), 0);
    image_list = static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(created));
    if (created == nullptr) {
      hooks.show_error(kOutOfMemory);
    } else {
      const char* const path = hooks.build_module_path(kModuleName);
      void* const module = hooks.load_library(path);
      std::array<std::uint32_t, 7> surface{};
      (void)hooks.initialize_surface(surface.data(), nullptr);
      for (std::uint32_t index = 0; index < kImageCount; ++index) {
        (void)hooks.load_bitmap(
            surface.data(), module, kFirstImageResource + index);
        void* const bitmap = hooks.refresh_bitmap(surface.data());
        (void)hooks.add_image(
            reinterpret_cast<void*>(
                static_cast<std::uintptr_t>(image_list)),
            bitmap, nullptr);
        hooks.destroy_surface(surface.data(), nullptr);
      }
      (void)hooks.free_library(module);
      hooks.destroy_surface_holder(surface.data(), nullptr);
    }
  }

  if (image_list != 0U) {
    ++image_list_users;
    (void)hooks.send_message(
        window, kSetImageListMessage, 1U,
        static_cast<std::intptr_t>(
            static_cast<std::uintptr_t>(image_list)));
  }

  for (std::uint32_t index = 0; index < kImageCount; ++index) {
    const auto action = static_cast<std::uint32_t>(
        hooks.notify_item(object, nullptr));
    (void)hooks.insert_item(object, nullptr, action, index);
  }
  hooks.relayout(object, nullptr);
}

}  // namespace caocao::native
