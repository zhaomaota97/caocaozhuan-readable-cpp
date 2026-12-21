#include <caocao/native/rich_edit_modal_layout.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <utility>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::size_t kWindowOffset = 0x04U;
constexpr std::size_t kBodyStyleOffset = 0x0cU;
constexpr std::size_t kBodyTextOffset = 0x10U;
constexpr std::size_t kCaptionOffset = 0x14U;
constexpr std::int32_t kBodyControl = 0x534;
constexpr std::array<unsigned char, 5> kFontFaceName{
    0xcb, 0xce, 0xcc, 0xe5, 0x00};
constexpr std::array<char, 7> kButtonClassName{
    0x42, 0x55, 0x54, 0x54, 0x4f, 0x4e, 0x00};

template <typename T>
T load_value(const void* object, std::size_t offset) noexcept {
  T value{};
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::int32_t add_i32(std::int32_t left, std::int32_t right) noexcept {
  return std::bit_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) + static_cast<std::uint32_t>(right));
}

std::int32_t subtract_i32(std::int32_t left, std::int32_t right) noexcept {
  return std::bit_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) - static_cast<std::uint32_t>(right));
}

std::int32_t width(const RichEditModalRectangle& rectangle) noexcept {
  return subtract_i32(rectangle.right, rectangle.left);
}

std::int32_t height(const RichEditModalRectangle& rectangle) noexcept {
  return subtract_i32(rectangle.bottom, rectangle.top);
}

void* __stdcall system_get_dc(void* window) noexcept {
  return ::GetDC(static_cast<HWND>(window));
}

std::int32_t __stdcall system_get_device_caps(
    void* device_context, std::int32_t index) noexcept {
  return ::GetDeviceCaps(static_cast<HDC>(device_context), index);
}

std::int32_t __stdcall system_mul_div(
    std::int32_t number, std::int32_t numerator,
    std::int32_t denominator) noexcept {
  return ::MulDiv(number, numerator, denominator);
}

void* __stdcall system_create_font(
    std::int32_t height, std::int32_t width, std::int32_t escapement,
    std::int32_t orientation, std::int32_t weight, std::uint32_t italic,
    std::uint32_t underline, std::uint32_t strike_out,
    std::uint32_t character_set, std::uint32_t output_precision,
    std::uint32_t clip_precision, std::uint32_t quality,
    std::uint32_t pitch_and_family, const char* face_name) noexcept {
  return ::CreateFontA(height, width, escapement, orientation, weight, italic,
                       underline, strike_out, character_set,
                       output_precision, clip_precision, quality,
                       pitch_and_family, face_name);
}

void* __stdcall system_select_object(
    void* device_context, void* object) noexcept {
  return ::SelectObject(static_cast<HDC>(device_context),
                        static_cast<HGDIOBJ>(object));
}

std::int32_t __stdcall system_get_text_extent(
    void* device_context, const char* text, std::int32_t count,
    RichEditModalSize* size) noexcept {
  return ::GetTextExtentPoint32A(static_cast<HDC>(device_context), text, count,
                                 reinterpret_cast<SIZE*>(size));
}

std::int32_t __stdcall system_delete_object(void* object) noexcept {
  return ::DeleteObject(static_cast<HGDIOBJ>(object));
}

std::int32_t __stdcall system_release_dc(
    void* window, void* device_context) noexcept {
  return ::ReleaseDC(static_cast<HWND>(window),
                     static_cast<HDC>(device_context));
}

void* __stdcall system_get_dlg_item(
    void* window, std::int32_t identifier) noexcept {
  return ::GetDlgItem(static_cast<HWND>(window), identifier);
}

std::int32_t __stdcall system_get_window_rectangle(
    void* window, RichEditModalRectangle* rectangle) noexcept {
  return ::GetWindowRect(static_cast<HWND>(window),
                         reinterpret_cast<RECT*>(rectangle));
}

std::int32_t __stdcall system_screen_to_client(
    void* window, RichEditModalPoint* point) noexcept {
  return ::ScreenToClient(static_cast<HWND>(window),
                          reinterpret_cast<POINT*>(point));
}

std::int32_t __stdcall system_set_window_position(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept {
  return ::SetWindowPos(static_cast<HWND>(window),
                        static_cast<HWND>(insert_after), x, y, width, height,
                        flags);
}

std::int32_t __stdcall system_get_window_long(
    void* window, std::int32_t index) noexcept {
  return ::GetWindowLongA(static_cast<HWND>(window), index);
}

std::int32_t __stdcall system_set_window_long(
    void* window, std::int32_t index, std::int32_t value) noexcept {
  return ::SetWindowLongA(static_cast<HWND>(window), index, value);
}

std::int32_t __stdcall system_set_window_text(
    void* window, const char* text) noexcept {
  return ::SetWindowTextA(static_cast<HWND>(window), text);
}

std::int32_t __stdcall system_get_client_rectangle(
    void* window, RichEditModalRectangle* rectangle) noexcept {
  return ::GetClientRect(static_cast<HWND>(window),
                         reinterpret_cast<RECT*>(rectangle));
}

void* __stdcall system_get_window(
    void* window, std::uint32_t command) noexcept {
  return ::GetWindow(static_cast<HWND>(window), command);
}

std::int32_t __stdcall system_get_class_name(
    void* window, char* class_name, std::int32_t capacity) noexcept {
  return ::GetClassNameA(static_cast<HWND>(window), class_name, capacity);
}

std::int32_t __cdecl system_compare_class_name(
    const char* left, const char* right) noexcept {
  return compare_case_insensitive_481750(
      reinterpret_cast<const std::uint8_t*>(left),
      reinterpret_cast<const std::uint8_t*>(right), nullptr);
}

void* __stdcall system_set_focus(void* window) noexcept {
  return ::SetFocus(static_cast<HWND>(window));
}

void* __stdcall system_get_parent(void* window) noexcept {
  return ::GetParent(static_cast<HWND>(window));
}

void __cdecl system_center_window(void* window, void* anchor) noexcept {
  center_action_window_4623a6(window, anchor);
}

constexpr RichEditModalLayoutDependencies kDefaultDependencies = {
    &system_get_dc,
    &system_get_device_caps,
    &system_mul_div,
    &system_create_font,
    &system_select_object,
    &system_get_text_extent,
    &system_delete_object,
    &system_release_dc,
    &system_get_dlg_item,
    &system_get_window_rectangle,
    &system_screen_to_client,
    &system_set_window_position,
    &system_get_window_long,
    &system_set_window_long,
    &system_set_window_text,
    &system_get_client_rectangle,
    &system_get_window,
    &system_get_class_name,
    &system_compare_class_name,
    &system_set_focus,
    &system_get_parent,
    &system_center_window,
};

RichEditModalLayoutDependencies dependencies = kDefaultDependencies;

}  // namespace

RichEditModalLayoutDependencies&
rich_edit_modal_layout_dependencies() noexcept {
  return dependencies;
}

void reset_rich_edit_modal_layout_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall layout_rich_edit_modal_46f335(
    void* receiver, void* unused_edx) noexcept {
  (void)unused_edx;
  auto& hooks = dependencies;
  std::int32_t measured_width = 0;
  std::int32_t measured_height = 0;

  const auto window_value = load_value<std::uint32_t>(receiver, kWindowOffset);
  void* const window = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(window_value));
  const auto body_text_value =
      load_value<std::uint32_t>(receiver, kBodyTextOffset);
  const char* body_text = reinterpret_cast<const char*>(
      static_cast<std::uintptr_t>(body_text_value));
  const auto caption_value =
      load_value<std::uint32_t>(receiver, kCaptionOffset);
  const char* caption = reinterpret_cast<const char*>(
      static_cast<std::uintptr_t>(caption_value));

  void* const device_context = hooks.get_dc(window);
  const auto scaled_height = hooks.mul_div(
      9, hooks.get_device_caps(device_context, 0x5a), 0x48);
  const auto font_height = std::bit_cast<std::int32_t>(
      std::uint32_t{0U} - static_cast<std::uint32_t>(scaled_height));
  void* const font = hooks.create_font(
      font_height, 0, 0, 0, 400, 0, 0, 0, 0x86, 4, 0, 0, 0,
      reinterpret_cast<const char*>(kFontFaceName.data()));
  void* const previous_font = hooks.select_object(device_context, font);

  const char* source = body_text;
  std::array<char, 64> line{};
  std::size_t line_length = 0;
  for (;;) {
    const auto value = static_cast<std::int8_t>(*source);
    if (value == 0 || value == '\n') {
      line[line_length] = '\0';
      auto length = static_cast<std::uint32_t>(line_length);
      if (length == 0U) {
        line[0] = 0x49;
        line[1] = 0x00;
        length = 1U;
      }

      RichEditModalSize extent{};
      (void)hooks.get_text_extent(device_context, line.data(),
                                  static_cast<std::int32_t>(length), &extent);
      measured_height = add_i32(measured_height, extent.cy);
      if (measured_width < extent.cx) measured_width = extent.cx;

      if (*source == '\0') break;
      line_length = 0;
      ++source;
    } else {
      line[line_length++] = *source++;
    }
  }

  (void)hooks.select_object(device_context, previous_font);
  (void)hooks.delete_object(font);
  (void)hooks.release_dc(window, device_context);

  void* const body_control = hooks.get_dlg_item(window, kBodyControl);
  RichEditModalRectangle rectangle{};
  (void)hooks.get_window_rectangle(body_control, &rectangle);
  if (measured_width < width(rectangle)) measured_width = width(rectangle);

  std::int32_t vertical_offset = 0;
  if (measured_height < height(rectangle)) {
    vertical_offset = (height(rectangle) - measured_height) / 2;
  }
  RichEditModalPoint origin{rectangle.left, rectangle.top};
  (void)hooks.screen_to_client(window, &origin);
  (void)hooks.set_window_position(
      body_control, nullptr, origin.x, add_i32(origin.y, vertical_offset),
      measured_width, measured_height, 0x0cU);

  measured_width = subtract_i32(measured_width, width(rectangle));
  measured_height = subtract_i32(measured_height, height(rectangle));
  if (measured_height < 0) measured_height = 0;

  auto style = hooks.get_window_long(body_control, -0x10);
  style = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(style) & static_cast<std::uint32_t>(~1));
  style = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(style) |
      load_value<std::uint32_t>(receiver, kBodyStyleOffset));
  (void)hooks.set_window_long(body_control, -0x10, style);
  (void)hooks.set_window_text(body_control, body_text);
  if (caption != nullptr) (void)hooks.set_window_text(window, caption);

  (void)hooks.get_window_rectangle(window, &rectangle);
  (void)hooks.set_window_position(
      window, nullptr, 0, 0, add_i32(width(rectangle), measured_width),
      add_i32(height(rectangle), measured_height), 0x0eU);

  std::int32_t button_count = 0;
  (void)hooks.get_client_rectangle(window, &rectangle);
  std::int32_t remaining_width = width(rectangle);
  void* child = body_control;
  while (hooks.get_window(child, 2U) != nullptr) {
    child = hooks.get_window(child, 2U);
  }

  std::array<void*, 3> buttons{};
  std::array<std::int32_t, 3> button_lefts{};
  for (; child != nullptr; child = hooks.get_window(child, 3U)) {
    char class_name[8]{};
    (void)hooks.get_class_name(child, class_name, 8);
    if (hooks.compare_class_name(class_name, kButtonClassName.data()) != 0) {
      continue;
    }

    if (button_count < 3) {
      (void)hooks.get_window_rectangle(child, &rectangle);
      remaining_width = subtract_i32(remaining_width, width(rectangle));
      buttons[button_count] = child;
      button_lefts[button_count] = rectangle.left;
      for (auto index = button_count; index > 0; --index) {
        if (button_lefts[index] < button_lefts[index - 1]) {
          std::swap(button_lefts[index], button_lefts[index - 1]);
          std::swap(buttons[index], buttons[index - 1]);
        }
      }
      ++button_count;
    }
    if (button_count > 2) break;
  }

  std::int32_t consumed_width = 0;
  for (std::int32_t index = 0; index < button_count; ++index) {
    (void)hooks.get_window_rectangle(buttons[index], &rectangle);
    origin = {rectangle.left, rectangle.top};
    (void)hooks.screen_to_client(window, &origin);
    const auto distributed = static_cast<std::int32_t>(
        (remaining_width * (index + 1)) / (button_count + 1));
    (void)hooks.set_window_position(
        buttons[index], nullptr, add_i32(consumed_width, distributed),
        add_i32(origin.y, measured_height), 0, 0, 0x0dU);
    consumed_width = add_i32(consumed_width, width(rectangle));
    if ((static_cast<std::uint32_t>(
             hooks.get_window_long(buttons[index], -0x10)) &
         1U) == 1U) {
      (void)hooks.set_focus(buttons[index]);
    }
  }

  void* const parent = hooks.get_parent(window);
  hooks.center_window(window, parent);
}

}  // namespace caocao::native
