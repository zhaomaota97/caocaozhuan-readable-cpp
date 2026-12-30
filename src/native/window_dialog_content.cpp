#include <caocao/native/window_dialog_content.hpp>
#include <caocao/native/character_glyph.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/window_client_rectangle.hpp>
#include <caocao/native/window_paint_runtime.hpp>
#include <caocao/native/window_transition.hpp>

#include <array>
#include <bit>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kNativeDialogContentGlobal = 0x00492E1CU;

std::uint32_t& dialog_content_global_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(kNativeDialogContentGlobal);
  }
  static std::uint32_t fallback = 0U;
  return fallback;
}

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void store_u32(void* object, std::size_t offset,
               std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

std::int32_t wrapping_add(std::int32_t left,
                          std::int32_t right) noexcept {
  return std::bit_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) +
      static_cast<std::uint32_t>(right));
}

std::int32_t wrapping_subtract(std::int32_t left,
                               std::int32_t right) noexcept {
  return std::bit_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) -
      static_cast<std::uint32_t>(right));
}

void* __cdecl system_fill_memory(
    void* destination, std::int32_t value, std::uintptr_t byte_count) noexcept {
  return std::memset(destination, value, byte_count);
}

std::uint32_t __stdcall system_get_system_color(
    std::int32_t index) noexcept {
  return ::GetSysColor(index);
}

void* __stdcall system_create_solid_brush(std::uint32_t color) noexcept {
  return ::CreateSolidBrush(color);
}

std::int32_t __stdcall system_fill_rectangle(
    void* device_context, const void* rectangle, void* brush) noexcept {
  return ::FillRect(static_cast<HDC>(device_context),
                    static_cast<const RECT*>(rectangle),
                    static_cast<HBRUSH>(brush));
}

std::int32_t __stdcall system_delete_object(void* object) noexcept {
  return ::DeleteObject(static_cast<HGDIOBJ>(object));
}

void __cdecl default_draw_image(
    void* device_context, void* holder, const std::int32_t* rectangle,
    std::int32_t enabled, std::uint32_t flags) noexcept {
  draw_window_image(
      device_context, holder, rectangle, enabled, flags);
}

std::uint32_t __cdecl default_draw_background(
    void* device_context, void* window, std::uint32_t color,
    const std::int32_t* rectangle, std::int32_t mode,
    std::int32_t* point) noexcept {
  return draw_window_background(device_context, window, color, rectangle, mode,
                                point);
}

std::intptr_t __stdcall system_send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return static_cast<std::intptr_t>(::SendMessageA(
      static_cast<HWND>(window), message, wparam, lparam));
}

std::int32_t __cdecl system_string_length(const char* text) noexcept {
  return text == nullptr
             ? 0
             : static_cast<std::int32_t>(string_length(text));
}

std::int32_t __stdcall system_get_text_extent(
    void* device_context, const char* text, std::int32_t length,
    std::int32_t* size) noexcept {
  SIZE extent{};
  const auto result = ::GetTextExtentPoint32A(
      static_cast<HDC>(device_context), text, length, &extent);
  if (size != nullptr) {
    size[0] = extent.cx;
    size[1] = extent.cy;
  }
  return result;
}

void* __fastcall default_initialize_image_holder(
    void* holder, void*, std::uint32_t image_list,
    std::uint32_t image_index) noexcept {
  return initialize_u32_pair_initialize_window_image_object(holder, image_list, image_index);
}

bool __fastcall default_global_predicate(const void* state) noexcept {
  if (state == nullptr) {
    const auto snapshot = global_state_snapshot();
    state = &snapshot.value_system_global_predicate;
  }
  return first_u32_equals_one(state) != 0U;
}

std::int32_t __cdecl default_draw_text(
    void* device_context, const char* text, std::int32_t length,
    std::uint32_t format, std::uint32_t color,
    const std::int32_t* rectangle, void* draw_text_parameters,
    std::int32_t highlight) noexcept {
  draw_native_text(
      device_context, text, length,
      reinterpret_cast<NativeTextRectangle*>(
          const_cast<std::int32_t*>(rectangle)),
      format, color, highlight, draw_text_parameters);
  return 0;
}

std::uint32_t __fastcall default_read_global(const void* state) noexcept {
  return state == nullptr
             ? dialog_content_global_storage()
             : field_u32_add_available_actions(state);
}

void* __cdecl system_copy_string(
    char* destination, const char* source) noexcept {
  return copy_c_string(
      reinterpret_cast<std::uint8_t*>(destination),
      reinterpret_cast<const std::uint8_t*>(source));
}

std::int32_t __cdecl advanced_client_rectangle(
    void* window, std::int32_t* rectangle) noexcept {
  return get_client_rectangle_in_parent(
      window, reinterpret_cast<NativeClientRectangle*>(rectangle));
}

std::int32_t __stdcall system_is_window(void* window) noexcept {
  return ::IsWindow(static_cast<HWND>(window));
}

std::int32_t __stdcall system_is_window_enabled(void* window) noexcept {
  return ::IsWindowEnabled(static_cast<HWND>(window));
}

std::uint32_t __stdcall system_dialog_base_units() noexcept {
  return static_cast<std::uint32_t>(::GetDialogBaseUnits());
}

std::int32_t __stdcall system_set_window_position(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept {
  return ::SetWindowPos(static_cast<HWND>(window),
                        static_cast<HWND>(insert_after), x, y, width, height,
                        flags);
}

const WindowDialogContentDependencies kDefaultDependencies{
    &system_get_system_color,
    &system_create_solid_brush,
    &system_fill_rectangle,
    &system_delete_object,
    &default_draw_image,
    &system_get_text_extent,
    &default_global_predicate,
    &default_draw_text,
    &system_fill_memory,
    &default_draw_background,
    &system_send_message,
    &system_string_length,
    &default_initialize_image_holder,
    &system_is_window_enabled,
    &default_read_global,
    &system_copy_string,
    &advanced_client_rectangle,
    &system_dialog_base_units,
    &system_is_window,
    &system_set_window_position,
};

WindowDialogContentDependencies dependencies = kDefaultDependencies;

}  // namespace

WindowDialogContentDependencies&
window_dialog_content_dependencies() noexcept {
  return dependencies;
}

void reset_window_dialog_content_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl draw_window_list_item(
    void* item, std::uint32_t color, std::int32_t mode,
    std::int32_t* point) noexcept {
  const auto system_color = dependencies.get_system_color(8);
  if (load_u32(item, 0) != 0x65U) return 0;

  std::array<std::uint8_t, 0x40> item_state{};
  char text[16]{};
  dependencies.fill_memory(text, 0, sizeof(text));
  std::uint32_t format = 0x25U;

  if (dependencies.draw_background(
          reinterpret_cast<void*>(load_u32(item, 0x18U)),
          reinterpret_cast<void*>(load_u32(item, 0x14U)), color,
          reinterpret_cast<const std::int32_t*>(
              static_cast<std::uint8_t*>(item) + 0x1cU),
          mode, point) == 0U) {
    const auto brush = dependencies.create_solid_brush(color);
    (void)dependencies.fill_rectangle(
        reinterpret_cast<void*>(load_u32(item, 0x18U)),
        static_cast<std::uint8_t*>(item) + 0x1cU,
        brush);
    (void)dependencies.delete_object(brush);
  }

  store_u32(item_state.data(), 0, 3U);
  const auto text_address = reinterpret_cast<std::uintptr_t>(text);
  std::memcpy(item_state.data() + 12, &text_address, sizeof(text_address));
  store_u32(item_state.data(), 16, 0x10U);
  const auto text_result = dependencies.send_message(
      reinterpret_cast<void*>(load_u32(item, 0x14U)), 0x1305U,
      load_u32(item, 8), reinterpret_cast<std::intptr_t>(item_state.data()));
  if (text_result != 0) {
    const auto length = dependencies.string_length(text);
    std::array<std::int32_t, 2> extent{};
    (void)dependencies.get_text_extent(
        reinterpret_cast<void*>(load_u32(item, 0x18U)), text, length,
        extent.data());
    const auto text_height = extent[1] > 16 ? extent[1] : 16;
    const auto row_height = wrapping_add(text_height, 2);
    const auto fixed_width = wrapping_add(
        wrapping_add(extent[0], 0x12),
        wrapping_subtract(row_height, extent[1]) / 2);

    std::array<std::int32_t, 4> spacing{};
    (void)dependencies.send_message(
        reinterpret_cast<void*>(load_u32(item, 0x14U)), 0x130aU, 0,
        reinterpret_cast<std::intptr_t>(spacing.data()));
    const auto vertical_spacing = wrapping_subtract(spacing[3], spacing[1]);

    const auto left = wrapping_subtract(
        wrapping_add(load_u32(item, 0x1c), load_u32(item, 0x24)),
        fixed_width) / 2;
    const auto top = wrapping_add(
        load_u32(item, 0x20),
        wrapping_subtract(
            wrapping_add(vertical_spacing, 1), row_height) /
            2);
    const auto right = wrapping_add(
        wrapping_add(
            wrapping_add(load_u32(item, 0x1c), load_u32(item, 0x24)),
            fixed_width),
        1) / 2;
    const auto bottom = wrapping_add(
        load_u32(item, 0x20), row_height +
            (wrapping_subtract(vertical_spacing, row_height) / 2));

    std::array<std::int32_t, 4> rectangle{
        left, top, right, bottom};
    const auto image_index = static_cast<std::int32_t>(
        load_u32(item_state.data(), 20));
    if (image_index >= 0) {
      const auto image_list = static_cast<std::uint32_t>(
          dependencies.send_message(
              reinterpret_cast<void*>(load_u32(item, 0x14U)), 0x1302U,
              0, 0));
      std::array<std::uint32_t, 2> image_holder{};
      dependencies.initialize_image_holder(
          image_holder.data(), nullptr, image_list,
          static_cast<std::uint32_t>(image_index));
      const auto enabled = dependencies.is_window_enabled(
          reinterpret_cast<void*>(load_u32(item, 0x14U)));
      dependencies.draw_image(
          reinterpret_cast<void*>(load_u32(item, 0x18U)),
          image_holder.data(), rectangle.data(), enabled, 1U);
      format = 0x26U;
    }

    std::int32_t highlight = 1;
    const auto predicate = dependencies.global_predicate(nullptr);
    if (!predicate) {
      highlight = dependencies.get_system_color(0x10) == system_color ? 1 : 0;
    }
    (void)dependencies.draw_text(
        reinterpret_cast<void*>(load_u32(item, 0x18U)), text, -1, format,
        system_color, rectangle.data(), nullptr, highlight);
  }
  return 1;
}

void __cdecl draw_window_list_item_default(
    void* item, std::int32_t mode, std::int32_t* point) noexcept {
  const auto color = dependencies.get_system_color(0xf);
  (void)draw_window_list_item(item, color, mode, point);
}

void __cdecl layout_window_columns(
    void* window, const char* const* texts,
    const void* const* child_windows) noexcept {
  (void)dependencies.send_message(window, 0x132bU, 0, 0x40006);
  const auto global_text = dependencies.read_global(nullptr);
  (void)dependencies.send_message(
      window, 0x1303U, 0, static_cast<std::intptr_t>(global_text));

  std::array<std::uint32_t, 7> column{};
  column[0] = 3U;
  std::array<char, 0x40> text_buffer{};
  for (std::uint32_t index = 0; index < 2; ++index) {
    dependencies.copy_string(text_buffer.data(), texts[index]);
    const auto text_address = reinterpret_cast<std::uintptr_t>(
        text_buffer.data());
    std::memcpy(column.data() + 3, &text_address, sizeof(text_address));
    store_u32(column.data(), 20, index == 0 ? 0U : 2U);
    (void)dependencies.send_message(
        window, 0x1307U, index,
        reinterpret_cast<std::intptr_t>(column.data()));
  }

  std::array<std::int32_t, 4> rectangle{};
  (void)dependencies.get_client_rectangle(window, rectangle.data());
  (void)dependencies.send_message(
      window, 0x1328U, 0,
      reinterpret_cast<std::intptr_t>(rectangle.data()));

  const auto base_units = dependencies.get_dialog_base_units();
  const auto horizontal = ((static_cast<std::uint16_t>(base_units)) / 4) - 2;
  const auto vertical = ((base_units >> 16U) / 8) - 1;
  for (std::uint32_t index = 0; index < 2; ++index) {
    if (dependencies.is_window(
            const_cast<void*>(child_windows[index])) == 0) {
      continue;
    }
    const auto x = wrapping_add(
        wrapping_subtract(rectangle[0], 1), horizontal);
    const auto y = wrapping_add(rectangle[1], vertical);
    const auto width = wrapping_subtract(
        wrapping_add(wrapping_subtract(rectangle[2], rectangle[0]), 1),
        horizontal * 2);
    const auto height = wrapping_subtract(
        wrapping_add(wrapping_subtract(rectangle[3], rectangle[1]), 1),
        vertical * 2);
    (void)dependencies.set_window_position(
        const_cast<void*>(child_windows[index]), nullptr, x, y, width, height,
        0x0cU);
  }
}

}  // namespace caocao::native
