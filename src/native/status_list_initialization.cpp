#include <caocao/native/status_list_initialization.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/file_open.hpp>
#include <caocao/native/resource_record_loaders.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/small_forwarder_variants.hpp>
#include <caocao/native/stage_resource_name.hpp>
#include <caocao/native/window_control_helpers.hpp>

#include <array>
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uint32_t kMeasureMessage = 0x1011U;
constexpr std::uint32_t kInsertColumnMessage = 0x101BU;
constexpr std::uint32_t kColumnMask = 0x0FU;
constexpr std::int32_t kColumnPadding = 12;
constexpr std::uint32_t kKnownRecordLimit = 0x3AU;
constexpr std::uint32_t kFlagByteCount = 0x31U;
constexpr std::uint32_t kTextByteCount = 0x32U;
constexpr std::uint32_t kRowCount = 10U;

constexpr char kColumnText[] = "";
constexpr char kMeasureNumber[] = "No.99";
constexpr char kMeasureLevel[] = "Lv.99";
constexpr char kUnusedSaveText[] =
    "\xce\xb4\xca\xb9\xd3\xc3\xb1\xa3\xb4\xe6\xbd\xf8\xb6\xc8";
constexpr char kRoundFormat[] =
    "%s - %s - (\xb5\xda%2d\xbb\xd8\xba\xcf)";
constexpr char kBattleFormat[] =
    "%s - %s - \xd5\xbd\xb6\xb7\xbd\xe1\xca\xf8";
constexpr char kGenericFormat[] = "%s  %s";

struct NativeListViewColumn {
  std::uint32_t mask;
  std::int32_t format;
  std::int32_t width;
  const char* text;
  std::int32_t text_capacity;
  std::int32_t subitem;
  std::int32_t image;
  std::int32_t order;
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

std::int32_t __stdcall default_get_client_rect(
    void* window, StatusListRectangle* rectangle) noexcept {
  return ::GetClientRect(
      static_cast<HWND>(window), reinterpret_cast<RECT*>(rectangle));
}

std::intptr_t __stdcall default_send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return ::SendMessageA(
      static_cast<HWND>(window), message, static_cast<WPARAM>(wparam),
      static_cast<LPARAM>(lparam));
}

std::uint32_t __fastcall default_open_file(
    void* file, void*, const char* path, std::uint16_t mode) noexcept {
  return reinterpret_cast<NativeFileHandle*>(file)
      ->open_file_with_retry_418f5c(path, mode);
}

std::uint32_t __fastcall default_read_file(
    void* file, void*, void* output, std::uint32_t byte_count) noexcept {
  return forward_419167(
      file, nullptr, static_cast<std::uint32_t>(
                         reinterpret_cast<std::uintptr_t>(output)),
      byte_count);
}

std::uint32_t __fastcall default_close_file(void* file, void*) noexcept {
  return close_owned_handle_4192c5(static_cast<std::uint32_t*>(file));
}

int __cdecl default_format(
    char* output, const char* format, ...) noexcept {
  va_list arguments;
  va_start(arguments, format);
  const auto result = ::wvsprintfA(output, format, arguments);
  va_end(arguments);
  return result;
}

void __fastcall default_initialize_image_list(void* object, void*) noexcept {
  initialize_action_image_list_46436d(object, nullptr);
}

std::intptr_t __fastcall default_notify_list_updated(
    void* object, void*) noexcept {
  return notify_window_control_1004_41c3c0(object);
}

bool __fastcall default_insert_item(
    void* object, void*, std::uint32_t item,
    std::uintptr_t value) noexcept {
  return insert_action_request_463d83(
      object, nullptr, item,
      reinterpret_cast<const void*>(value));
}

std::uint32_t __fastcall default_close_scratch_file(
    void* object, void*) noexcept {
  return release_owned_handle_418f49(static_cast<std::uint32_t*>(object));
}

constexpr StatusListInitializationDependencies kDefaultDependencies = {
    &assign_action_layout_array_463cfb,
    &default_get_client_rect,
    &default_send_message,
    &format_stage_resource_name_41a995,
    &default_open_file,
    &default_read_file,
    &default_close_file,
    &load_resource_records_fa_40bfa4,
    &default_format,
    &default_initialize_image_list,
    &default_notify_list_updated,
    &default_insert_item,
    &default_close_scratch_file,
};

StatusListInitializationDependencies dependencies = kDefaultDependencies;

}  // namespace

StatusListInitializationDependencies&
status_list_initialization_dependencies() noexcept {
  return dependencies;
}

void reset_status_list_initialization_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall initialize_status_list(void* object, void*) noexcept {
  auto& hooks = dependencies;
  constexpr std::array<std::uint32_t, 3> layout = {0U, 1U, 2U};
  hooks.assign_layout(object, nullptr, 3U, layout.data());

  NativeListViewColumn column{};
  column.mask = kColumnMask;
  column.text = kColumnText;

  StatusListRectangle client_rectangle{};
  (void)hooks.get_client_rect(load_value<void*>(object, 0x10U),
                              &client_rectangle);
  std::int32_t remaining_width =
      client_rectangle.right - client_rectangle.left;

  const auto column_count =
      static_cast<std::uint32_t>(load_value<std::uint8_t>(object, 0x14U));
  const auto* const kinds =
      load_value<const std::uint32_t*>(object, 0x18U);
  for (std::uint32_t index = 0; index < column_count; ++index) {
    const auto kind = kinds[index];
    if (kind == 0U) {
      column.format = 0;
      column.width = static_cast<std::int32_t>(hooks.send_message(
          load_value<void*>(object, 0x10U), kMeasureMessage, 0U,
          reinterpret_cast<std::intptr_t>(kMeasureNumber))) + kColumnPadding;
      remaining_width -= column.width;
    } else if (kind == 1U) {
      column.format = 2;
      column.width = static_cast<std::int32_t>(hooks.send_message(
          load_value<void*>(object, 0x10U), kMeasureMessage, 0U,
          reinterpret_cast<std::intptr_t>(kMeasureLevel))) + kColumnPadding;
      remaining_width -= column.width;
    } else if (kind == 2U) {
      column.format = 0;
      column.width = remaining_width;
    }

    (void)hooks.send_message(
        load_value<void*>(object, 0x10U), kInsertColumnMessage, index,
        reinterpret_cast<std::intptr_t>(&column));
  }

  std::array<std::uint32_t, 4> scratch_file{};
  std::array<char, 10> stage_name{};
  std::array<std::uint8_t, kFlagByteCount> flag{};
  std::array<std::uint8_t, kTextByteCount> text{};
  std::array<std::uint8_t, 201> record{};

  for (std::uint32_t row = 0; row < kRowCount; ++row) {
    flag.fill(0);
    text.fill(0);

    hooks.format_resource_name(stage_name.data(), row, 0);
    (void)hooks.open_file(
        scratch_file.data(), nullptr, stage_name.data(), 0U);
    (void)hooks.read_file(
        scratch_file.data(), nullptr, flag.data(), kFlagByteCount);
    (void)hooks.close_file(scratch_file.data(), nullptr);

    hooks.format_resource_name(stage_name.data(), row, 2);
    (void)hooks.open_file(
        scratch_file.data(), nullptr, stage_name.data(), 0U);
    (void)hooks.read_file(
        scratch_file.data(), nullptr, text.data(), kTextByteCount);
    (void)hooks.close_file(scratch_file.data(), nullptr);

    auto* const row_text = static_cast<char*>(object) +
        static_cast<std::ptrdiff_t>(row) * kTextByteCount + 0x78U;
    if (flag[0] == 0U) {
      store_value<std::uint32_t>(object, 0x50U + row * 4U, 0U);
      (void)hooks.format(row_text, kUnusedSaveText);
      continue;
    }

    store_value<std::uint32_t>(
        object, 0x50U + row * 4U, static_cast<std::uint32_t>(flag[1]));

    const auto* const first_text =
        reinterpret_cast<const char*>(flag.data() + 5U);
    const auto* const second_text =
        reinterpret_cast<const char*>(flag.data() + 0x1BU);
    if (flag[2] == 3U) {
      const auto record_index = static_cast<std::uint32_t>(flag[4]);
      if (record_index < kKnownRecordLimit) {
        hooks.load_record(record.data(), record_index);
      }
      (void)hooks.format(
          row_text, kRoundFormat, first_text, second_text,
          static_cast<std::uint32_t>(text[2]));
    } else if (flag[2] == 4U) {
      const auto record_index = static_cast<std::uint32_t>(flag[4]);
      if (record_index < kKnownRecordLimit) {
        hooks.load_record(record.data(), record_index);
      }
      (void)hooks.format(
          row_text, kBattleFormat, first_text, second_text);
    } else {
      (void)hooks.format(
          row_text, kGenericFormat, first_text, second_text);
    }
  }

  hooks.initialize_image_list(object, nullptr);
  for (std::uint32_t row = 0; row < kRowCount; ++row) {
    const auto item = hooks.notify_list_updated(object, nullptr);
    (void)hooks.insert_item(
        object, nullptr, static_cast<std::uint32_t>(item), row);
  }
  (void)hooks.close_scratch_file(scratch_file.data(), nullptr);
}

}  // namespace caocao::native
