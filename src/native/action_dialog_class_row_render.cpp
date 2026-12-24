#include <caocao/native/action_dialog_class_row_render.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/action_text_render.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/win32_image_wrappers.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr char kStringFormat[] = {'%', 's', '\0'};
constexpr char kFontFace[] = {'\xCB', '\xCE', '\xCC', '\xE5', '\0'};
constexpr std::uint32_t kNameTable = 0x0048BDB0U;
constexpr std::uint32_t kMarkerImageListHolder = 0x00492E0CU;
constexpr std::uint32_t kFirstMarkerRecord = 0x004AF4C0U;
constexpr std::uint32_t kEditableMarkerRecord = 0x004AF61EU;
constexpr std::uint32_t kSelectionMarkerRecord = 0x004AF8DAU;
constexpr std::uint32_t kSecondMarkerRecord = 0x004AF77CU;
constexpr std::uint32_t kHorizontalDeviceCaps = 0x5AU;
constexpr std::int32_t kReferenceDpi = 0x3CU;
constexpr std::int32_t kPointSize = 9;
constexpr std::int32_t kFontWeight = 700;
constexpr std::uint32_t kNativeCharacterSet = 0x86U;
constexpr std::uint32_t kOutDefaultPrecision = 4U;

template <typename T>
T read_field(const void* object, std::size_t offset) noexcept {
  T value{};
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::int32_t wrapping_add(std::int32_t left, std::int32_t right) noexcept {
  return std::bit_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) +
      static_cast<std::uint32_t>(right));
}

std::uint32_t __fastcall default_resolve_identity(
    void* object, void*, std::int32_t action_index) noexcept {
  return lookup_action_record(object, nullptr, action_index);
}

void __fastcall default_prepare_row(
    void* object, void*, void* row) noexcept {
  dispatch_vtable_18_pointer(object, row);
}

int __cdecl default_format_name(
    char* output, const char* format, const char* name) noexcept {
  (void)format;
  return ::wsprintfA(output, kStringFormat, name);
}

const char* __cdecl default_name_from_identity(
    std::uint32_t identity) noexcept {
  std::uint32_t text_address = 0;
  std::memcpy(&text_address,
              reinterpret_cast<const void*>(
                  static_cast<std::uintptr_t>(kNameTable) +
                  (identity & 0xFFU) * sizeof(text_address)),
              sizeof(text_address));
  return reinterpret_cast<const char*>(
      static_cast<std::uintptr_t>(text_address));
}

std::uint8_t __fastcall default_marker_image_index(
    const void* object, void*) noexcept {
  return field_u8_default_action_mode(object);
}

std::uint32_t __cdecl default_first_marker(
    std::uint32_t identity) noexcept {
  return first_range_is_enabled(identity);
}

std::uint32_t __cdecl default_second_marker(
    std::uint32_t identity) noexcept {
  return second_range_is_enabled(identity);
}

std::uint32_t __fastcall default_marker_image_list(
    const void* object, void*) noexcept {
  return field_u32_invoke_slot_3(object);
}

std::int32_t __stdcall default_image_list_draw(
    void* image_list, std::int32_t index, void* device_context,
    std::int32_t x, std::int32_t y, std::uint32_t flags) noexcept {
  return get_image_list_draw_entry()(
      image_list, index, device_context, x, y, flags);
}

std::uint32_t __fastcall default_column_text(
    void* object, void*, char* output, std::uint8_t table_value,
    std::uint8_t identity) noexcept {
  const auto vtable = read_field<std::uint32_t>(object, 0U);
  const auto function = read_field<std::uint32_t>(
      reinterpret_cast<const void*>(
          static_cast<std::uintptr_t>(vtable)), 0x58U);
  using Entry = std::uint32_t(__fastcall*)(
      void*, void*, char*, std::uint8_t, std::uint8_t) noexcept;
  return reinterpret_cast<Entry>(
      static_cast<std::uintptr_t>(function))(
          object, nullptr, output, table_value, identity);
}

std::uint32_t __stdcall default_set_text_color(
    void* device_context, std::uint32_t color) noexcept {
  return ::SetTextColor(static_cast<HDC>(device_context), color);
}

std::int32_t __stdcall default_get_device_caps(
    void* device_context, std::int32_t index) noexcept {
  return ::GetDeviceCaps(static_cast<HDC>(device_context), index);
}

std::int32_t __stdcall default_mul_div(
    std::int32_t number, std::int32_t numerator,
    std::int32_t denominator) noexcept {
  return ::MulDiv(number, numerator, denominator);
}

void* __stdcall default_create_font(
    std::int32_t height, std::int32_t width, std::int32_t escapement,
    std::int32_t orientation, std::int32_t weight, std::uint32_t italic,
    std::uint32_t underline, std::uint32_t strike_out,
    std::uint32_t character_set, std::uint32_t output_precision,
    std::uint32_t clip_precision, std::uint32_t quality,
    std::uint32_t pitch_and_family, const char* face_name) noexcept {
  return static_cast<void*>(::CreateFontA(
      height, width, escapement, orientation, weight,
      static_cast<DWORD>(italic), static_cast<DWORD>(underline),
      static_cast<DWORD>(strike_out), static_cast<DWORD>(character_set),
      static_cast<DWORD>(output_precision),
      static_cast<DWORD>(clip_precision), static_cast<DWORD>(quality),
      static_cast<DWORD>(pitch_and_family), face_name));
}

void* __stdcall default_select_object(
    void* device_context, void* object) noexcept {
  return static_cast<void*>(::SelectObject(
      static_cast<HDC>(device_context), static_cast<HGDIOBJ>(object)));
}

std::int32_t __stdcall default_delete_object(void* object) noexcept {
  return ::DeleteObject(static_cast<HGDIOBJ>(object));
}

void __fastcall default_draw_text(
    void* object, void*, void* row, char* text,
    NativeTextRectangle* rectangle, std::uint32_t flags) noexcept {
  draw_action_text(object, nullptr, row, text, rectangle, flags);
}

constexpr ActionDialogClassRowRenderDependencies kDefaultDependencies = {
    &default_resolve_identity,
    &default_prepare_row,
    [](void* window, std::uint32_t message, std::uintptr_t wparam,
       std::intptr_t lparam) noexcept -> std::intptr_t {
      return ::SendMessageA(static_cast<HWND>(window), message, wparam,
                            lparam);
    },
    &default_format_name,
    &default_name_from_identity,
    &default_first_marker,
    &editable_key,
    &selection_key,
    &default_second_marker,
    &default_marker_image_index,
    &default_marker_image_list,
    &default_image_list_draw,
    &default_column_text,
    &default_set_text_color,
    &default_get_device_caps,
    &default_mul_div,
    &default_create_font,
    &default_select_object,
    &default_delete_object,
    &default_draw_text,
};

ActionDialogClassRowRenderDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionDialogClassRowRenderDependencies&
action_dialog_class_row_render_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_class_row_render_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall render_action_dialog_class_row(
    void* object, void*, void* row) noexcept {
  auto& hooks = dependencies;
  const auto action_identity = hooks.resolve_identity(
      object, nullptr, read_field<std::int32_t>(row, 0x08U));
  const auto identity_byte = static_cast<std::uint8_t>(action_identity);

  NativeTextRectangle rectangle{
      read_field<std::int32_t>(row, 0x1CU),
      read_field<std::int32_t>(row, 0x20U),
      read_field<std::int32_t>(row, 0x24U),
      read_field<std::int32_t>(row, 0x28U)};
  hooks.prepare_row(object, nullptr, row);

  auto* const window = read_field<void*>(object, 0x10U);
  const auto column_count = read_field<std::uint8_t>(object, 0x14U);
  const auto* const column_table = read_field<const std::uint8_t*>(
      object, 0x18U);
  auto* const device_context = read_field<void*>(row, 0x18U);
  std::array<std::uint32_t, 2> style_state{1U, 0U};
  char text[32]{};
  auto previous_text_color = 0xFFFFFFFFU;
  auto previous_font = static_cast<void*>(nullptr);

  for (std::uint32_t column = 0; column < column_count; ++column) {
    (void)hooks.send_message(
        window, 0x1019U, column,
        static_cast<std::intptr_t>(reinterpret_cast<std::uintptr_t>(
            style_state.data())));
    auto style = 0x8024U;
    switch (style_state[1] & 3U) {
      case 1U:
        style |= 2U;
        break;
      case 2U:
        style |= 1U;
        break;
      default:
        break;
    }

    const auto width = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(hooks.send_message(
            window, 0x101DU, column, 0)));
    rectangle.right = wrapping_add(
        wrapping_add(rectangle.left, width), -5);
    rectangle.left = wrapping_add(rectangle.left, 5);

    if (column == 0U) {
      rectangle.left = wrapping_add(rectangle.left, -5);
      auto marker_x = wrapping_add(rectangle.left, 0x32);
      const auto image_list = reinterpret_cast<void*>(
          static_cast<std::uintptr_t>(hooks.send_message(
              window, 0x1002U, 1U, 0)));
      (void)hooks.image_list_draw(
          image_list, identity_byte, device_context,
          wrapping_add(rectangle.left, 1), rectangle.top, 0U);
      rectangle.left = wrapping_add(rectangle.left, 0x35);

      const auto marker_y = wrapping_add(rectangle.top, 0x20);
      const auto draw_marker = [&](const void* record, bool present) {
        if (!present) return;
        const auto image_index = hooks.marker_image_index(record, nullptr);
        const auto image_list_value = reinterpret_cast<void*>(
            static_cast<std::uintptr_t>(hooks.marker_image_list(
                reinterpret_cast<const void*>(
                    static_cast<std::uintptr_t>(kMarkerImageListHolder)),
                nullptr)));
        (void)hooks.image_list_draw(
            image_list_value, image_index, device_context,
            marker_x, marker_y, 0U);
        marker_x = wrapping_add(marker_x, 0x11);
      };
      draw_marker(
          reinterpret_cast<const void*>(
              static_cast<std::uintptr_t>(kFirstMarkerRecord)),
          hooks.first_marker(identity_byte) != 0U);
      draw_marker(
          reinterpret_cast<const void*>(
              static_cast<std::uintptr_t>(kEditableMarkerRecord)),
          hooks.editable_marker(identity_byte) != 0U);
      draw_marker(
          reinterpret_cast<const void*>(
              static_cast<std::uintptr_t>(kSelectionMarkerRecord)),
          hooks.selection_marker(identity_byte) != 0U);
      draw_marker(
          reinterpret_cast<const void*>(
              static_cast<std::uintptr_t>(kSecondMarkerRecord)),
          hooks.second_marker(identity_byte) != 0U);
      (void)hooks.format_name(
          text, kStringFormat,
          hooks.name_from_identity(action_identity));
    } else {
      const auto table_value = column_table[column * 4U];
      const auto color = hooks.column_text(
          object, nullptr, text, table_value, identity_byte);
      previous_text_color = hooks.set_text_color(device_context, color);

      const auto dpi = hooks.get_device_caps(
          device_context, kHorizontalDeviceCaps);
      const auto scaled = hooks.mul_div(
          kPointSize, dpi, kReferenceDpi);
      auto* const font = hooks.create_font(
          -scaled, 0, 0, 0, kFontWeight, 0U, 0U, 0U,
          kNativeCharacterSet, kOutDefaultPrecision, 0U, 0U, 0U,
          kFontFace);
      previous_font = hooks.select_object(device_context, font);
    }

    hooks.draw_text(
        object, nullptr, row, text, &rectangle, style);
    rectangle.left = wrapping_add(rectangle.right, 5);

    if (previous_text_color != 0xFFFFFFFFU) {
      (void)hooks.set_text_color(device_context, previous_text_color);
      previous_text_color = 0xFFFFFFFFU;
    }
    if (previous_font != nullptr) {
      const auto displaced = hooks.select_object(
          device_context, previous_font);
      (void)hooks.delete_object(displaced);
      previous_font = nullptr;
    }
  }
}

}  // namespace caocao::native
