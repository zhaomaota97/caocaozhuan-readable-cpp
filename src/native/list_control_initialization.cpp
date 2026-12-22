#include <caocao/native/list_control_initialization.hpp>

#include <caocao/native/dialog_support.hpp>
#include <caocao/native/dialog_window.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/list_control_runtime.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/text_formatting.hpp>
#include <caocao/native/text_layout_cursor.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kDialogObject = 0x004B6930U;
constexpr std::uint32_t kImageResource = 0x004A1110U;
constexpr std::uint32_t kRecordTable = 0x004A1B68U;
constexpr std::uint32_t kRecordStride = 0x48U;
constexpr std::uint32_t kBitmapContainer = 0x004AEB50U;
constexpr std::int32_t kDefaultListWidth = 436;
constexpr std::int32_t kDefaultListHeight = 100;

void* pointer(std::uint32_t value) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void __fastcall default_store(void* object, void*, std::uint32_t value) noexcept {
  store_u32_4730f0(object, value);
}

void __fastcall default_draw_dialog(
    void* object, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height, std::uint32_t style,
    std::uint32_t mode) noexcept {
  draw_dialog_window_background_473202(
      object, nullptr, x, y, width, height, style, mode);
}

std::uint32_t __fastcall default_container(
    void* object, void*, std::uint32_t offset, std::uint32_t first,
    std::uint32_t count) noexcept {
  return container_extent_pointer_47fa40(object, offset, first, count);
}

std::int32_t __fastcall default_record_width(const void* record, void*) noexcept {
  return dialog_record_width_4075a7(record, nullptr);
}

std::uint32_t __fastcall default_decode(
    void* resource, std::int32_t index, std::uint8_t* output) noexcept {
  return decompress_lzss_resource_41fc89(resource, index, output);
}

std::uint32_t __fastcall default_probe(void* object) noexcept {
  return container_initial_probe_40e090(object);
}

void __fastcall default_text_color(
    void* unused, void*, std::uint32_t color) noexcept {
  (void)unused;
  set_text_surface_color_40ec84(fixed_text_layout_cursor_492f38().surface,
                                static_cast<std::uint8_t>(color));
}

void __fastcall default_text_tail_color(
    void* unused, void*, std::uint32_t color) noexcept {
  (void)unused;
  set_text_surface_tail_color_40ecbc(
      fixed_text_layout_cursor_492f38().surface,
      static_cast<std::uint8_t>(color));
}

void __fastcall default_move_text(
    void* unused, void*, std::uint32_t x, std::uint32_t y) noexcept {
  (void)unused;
  move_text_to(fixed_text_layout_cursor_492f38(), x, y);
}

std::uint8_t* __fastcall default_nondigits(void* record, void*) noexcept {
  return copy_nondigits_407757(record);
}

void default_format(const void* ignored, const std::uint8_t* format,
                    std::uint32_t value) noexcept {
  draw_formatted_text_40faa0(
      ignored, format,
      reinterpret_cast<const void*>(static_cast<std::uintptr_t>(value)));
}

void* default_list_window() noexcept {
  return list_control_window_4b601c();
}

void* default_main_window() noexcept {
  return list_control_main_window_4b6a68();
}

void* __stdcall system_set_parent(void* window, void* parent) noexcept {
  return ::SetParent(static_cast<HWND>(window), static_cast<HWND>(parent));
}

std::int32_t __stdcall system_move_window(
    void* window, std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t repaint) noexcept {
  return ::MoveWindow(static_cast<HWND>(window), x, y, width, height, repaint);
}

std::int32_t __stdcall system_show_window(
    void* window, std::int32_t command) noexcept {
  return ::ShowWindow(static_cast<HWND>(window), command);
}

std::int32_t __stdcall system_client_to_screen(
    void* window, ListControlInitializePoint* point) noexcept {
  return ::ClientToScreen(static_cast<HWND>(window),
                          reinterpret_cast<POINT*>(point));
}

std::int32_t __stdcall system_set_window_pos(
    void* window, void* after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height, std::uint32_t flags) noexcept {
  return ::SetWindowPos(static_cast<HWND>(window), static_cast<HWND>(after),
                        x, y, width, height, flags);
}

std::int32_t default_list_width() noexcept { return kDefaultListWidth; }

std::int32_t default_list_height() noexcept { return kDefaultListHeight; }

constexpr ListControlInitializationDependencies kDefaultDependencies = {
    &default_store,
    &default_draw_dialog,
    &select_surface_draw_base_47cae3,
    &retain_render_frame_41e5db,
    &default_container,
    &default_record_width,
    &default_decode,
    &default_probe,
    &draw_surface_bitmap_47e09b,
    &default_text_color,
    &default_text_tail_color,
    &default_move_text,
    &default_nondigits,
    &default_format,
    &configure_selected_primary_surface_47d1f1,
    &fill_dialog_rectangle_41e6a3,
    &release_render_frame_41e5f6,
    &default_list_window,
    &default_main_window,
    &system_set_parent,
    &system_move_window,
    &system_show_window,
    &system_client_to_screen,
    &system_set_window_pos,
    &default_list_width,
    &default_list_height,
};

ListControlInitializationDependencies dependencies = kDefaultDependencies;

}  // namespace

ListControlInitializationDependencies&
list_control_initialization_dependencies() noexcept {
  return dependencies;
}

void reset_list_control_initialization_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::int32_t __fastcall initialize_list_control_46d749(void* object) noexcept {
  auto& hooks = dependencies;
  const auto window = load_u32(object, 0x04U);
  hooks.store_object(object, nullptr, 0U);
  hooks.draw_dialog(pointer(kDialogObject), nullptr, 1U, 1U,
                    static_cast<std::uint32_t>(hooks.width() - 4),
                    static_cast<std::uint32_t>(hooks.height() - 4), 0U, 0x14U);
  hooks.select_surface(0x14);
  hooks.retain_frame();

  auto* const image_output = pointer(hooks.container_extent(
      pointer(kImageResource), nullptr, 0U, 0U, 4U));
  const auto record_index = load_u32(object, 0x24U);
  const auto record = pointer(kRecordTable + record_index * kRecordStride);
  const auto width = hooks.record_width(record, nullptr);
  (void)hooks.decode_resource(
      pointer(0x004AC538U), width, static_cast<std::uint8_t*>(image_output));
  const auto image = pointer(hooks.probe_container(pointer(kImageResource)));
  hooks.draw_bitmap(9, 9, 0x40U, 0x50, static_cast<const std::uint8_t*>(image));

  auto* const text_object = pointer(0x00492F38U);
  hooks.set_text_color(text_object, nullptr, 0x3AU);
  hooks.set_text_tail_color(text_object, nullptr, 0U);
  hooks.move_text(text_object, nullptr, 0x0CU, 7U);
  const auto* const text = hooks.copy_nondigits(record, nullptr);
  hooks.format_text(text_object,
                    static_cast<const std::uint8_t*>(pointer(0x0048E780U)),
                    static_cast<std::uint32_t>(
                        reinterpret_cast<std::uintptr_t>(text)));
  hooks.configure_primary(4U, 0x1FU, 0U);

  auto* const left_bitmap = pointer(hooks.container_extent(
      pointer(kBitmapContainer), nullptr, 0x198C0U, 0U, 4U));
  hooks.draw_bitmap(0x51, 0x3D, 0x10U, 0x10,
                    static_cast<const std::uint8_t*>(left_bitmap));
  auto* const middle_bitmap = pointer(hooks.container_extent(
      pointer(kBitmapContainer), nullptr, 0x19AC0U, 0U, 4U));
  hooks.draw_bitmap(0x61, 0x1B, 0x10U, 0x40,
                    static_cast<const std::uint8_t*>(middle_bitmap));
  auto* const right_bitmap = pointer(hooks.container_extent(
      pointer(kBitmapContainer), nullptr, 0x19EC0U, 0U, 4U));
  hooks.draw_bitmap(hooks.width() - 0x23, 0x1B, 0x10U, 0x40,
                    static_cast<const std::uint8_t*>(right_bitmap));
  hooks.fill_rectangle(0x71, 0x1B, hooks.width() - 0x94, 0x40, 0, 0x12U);
  hooks.set_text_color(text_object, nullptr, 0x1FU);
  hooks.release_frame();
  hooks.select_surface(0);

  auto* const list_window = hooks.list_window();
  (void)hooks.set_parent(list_window, pointer(window));
  (void)hooks.move_window(list_window, 0, 0, hooks.width(), hooks.height(), 0);
  (void)hooks.show_window(list_window, 5);
  ListControlInitializePoint point{0x10, 0x38};
  (void)hooks.client_to_screen(hooks.main_window(), &point);
  return hooks.set_window_pos(pointer(window), nullptr, point.x, point.y,
                              hooks.width(), hooks.height(), 4U);
}

}  // namespace caocao::native
