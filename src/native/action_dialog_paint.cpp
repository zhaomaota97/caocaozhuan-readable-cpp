#include <caocao/native/action_dialog_paint.hpp>

#include <caocao/native/bitmap_surface_cleanup_wrappers.hpp>
#include <caocao/native/character_glyph.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/micro_wrappers.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/runtime_primitives.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/startup_heap.hpp>
#include <caocao/native/trivial_calls.hpp>
#include <caocao/native/window_paint_tiled.hpp>
#include <caocao/native/window_palette.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::size_t kDialogOffset = 0x04U;
constexpr std::uint32_t kActionListControl = 0x44AU;
constexpr std::uint32_t kNormalColor = 0x01000013U;
constexpr std::uint32_t kNormalTextColor = 0x0100001EU;
constexpr std::uint32_t kHoverColor = 0x010000AAU;
constexpr std::uint32_t kDisabledTextColor = 0x01000018U;
constexpr std::uint32_t kWhite = 0x00FFFFFFU;
constexpr std::uint32_t kNoShadow = 0xFFFFFFFFU;
constexpr std::uint32_t kQualifiedClassTextColor = 0x00000080U;
constexpr std::uint32_t kClassTextTable = 0x0048BEA8U;
constexpr std::uintptr_t kPaletteAddress = 0x00492E08U;
constexpr std::uintptr_t kGlobalModeAddress = 0x00492E20U;
constexpr std::uintptr_t kFirstLabelAddress = 0x00486BF0U;
constexpr std::uintptr_t kSecondLabelAddress = 0x00486AB8U;
constexpr std::uintptr_t kNativeNormalResource = 0x004B66A8U;
constexpr std::uintptr_t kNativeSelectedResource = 0x004B67B4U;
constexpr std::uintptr_t kNativeInitializationFlags = 0x004B68C4U;
constexpr std::uint32_t kTextFlags = 0x25U;
constexpr std::uint32_t kListGetItemRectangle = 0x152U;
constexpr std::uint32_t kListPointToIndex = 0x157U;
constexpr std::uint32_t kListItemRecord = 0x148U;
constexpr std::uint32_t kListItemHeight = 0x15BU;
constexpr std::uint32_t kListHeaderHeight = 0x154U;

struct alignas(4) PaintResourceStorage {
  std::array<std::byte, 0x10C> bytes{};
};

std::array<PaintResourceStorage, 2> paint_resources{};
std::uint8_t initialization_flags = 0;

template <typename Value>
Value load_field(const void* object, std::size_t offset) noexcept {
  Value value{};
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void store_rectangle(NativeTextRectangle* rectangle,
                     const NativeTextRectangle& source) noexcept {
  *rectangle = source;
}

void* __fastcall default_initialize_resource(
    void* resource, void*, std::uint32_t width,
    std::uint32_t height) noexcept {
  return initialize_stride_blocks(
      resource, nullptr, width, height);
}

std::uint32_t __fastcall default_global_mode_is_one(
    const void* object, void*) noexcept {
  return first_u32_equals_one(object);
}

void* normal_resource() noexcept {
  if (native_image_is_mapped()) {
    return reinterpret_cast<void*>(kNativeNormalResource);
  }
  return &paint_resources[0];
}

void* selected_resource() noexcept {
  if (native_image_is_mapped()) {
    return reinterpret_cast<void*>(kNativeSelectedResource);
  }
  return &paint_resources[1];
}

std::uint8_t& initialization_flags_state() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint8_t*>(kNativeInitializationFlags);
  }
  return initialization_flags;
}

std::uint32_t __cdecl cleanup_paint_resources() noexcept {
  cleanup_bitmap_surface(normal_resource(), nullptr);
  return 0U;
}

std::uint32_t __cdecl default_register_exit() noexcept {
  return static_cast<std::uint32_t>(append_heap_vector_boolean(
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          &cleanup_paint_resources))));
}

void* __stdcall default_get_dialog_item(
    void* dialog, std::int32_t control) noexcept {
  return static_cast<void*>(::GetDlgItem(
      static_cast<HWND>(dialog), control));
}

std::int32_t __stdcall default_send_message(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uintptr_t lparam) noexcept {
  return static_cast<std::int32_t>(::SendMessageA(
      static_cast<HWND>(window), message, static_cast<WPARAM>(wparam),
      static_cast<LPARAM>(lparam)));
}

std::int32_t __stdcall default_get_cursor_position(
    ActionDialogPaintPoint* point) noexcept {
  return ::GetCursorPos(reinterpret_cast<POINT*>(point));
}

std::int32_t __stdcall default_point_in_rectangle(
    const NativeTextRectangle* rectangle, std::int32_t x,
    std::int32_t y) noexcept {
  return ::PtInRect(reinterpret_cast<const RECT*>(rectangle),
                    POINT{x, y});
}

std::int32_t __stdcall default_is_window_enabled(void* window) noexcept {
  return ::IsWindowEnabled(static_cast<HWND>(window));
}

void __cdecl default_select_palette(
    void* palette, void* device_context,
    std::int32_t foreground) noexcept {
  select_holder_palette(palette, device_context, foreground);
}

void* __stdcall default_create_rectangle_region(
    const NativeTextRectangle* rectangle) noexcept {
  return static_cast<void*>(::CreateRectRgnIndirect(
      reinterpret_cast<const RECT*>(rectangle)));
}

std::int32_t __stdcall default_select_clip_region(
    void* device_context, void* region) noexcept {
  return ::SelectClipRgn(static_cast<HDC>(device_context),
                         static_cast<HRGN>(region));
}

std::uint32_t __cdecl default_draw_tiled_background(
    void* resource, void* device_context, std::uint32_t color,
    const std::int32_t* rectangle, const std::int32_t* point,
    std::int32_t mode) noexcept {
  return draw_tiled_background(
      resource, device_context, color, rectangle, point, mode);
}

void* __stdcall default_create_solid_brush(std::uint32_t color) noexcept {
  return static_cast<void*>(::CreateSolidBrush(color));
}

std::int32_t __stdcall default_fill_rectangle(
    void* device_context, const NativeTextRectangle* rectangle,
    void* brush) noexcept {
  return ::FillRect(static_cast<HDC>(device_context),
                    reinterpret_cast<const RECT*>(rectangle),
                    static_cast<HBRUSH>(brush));
}

std::int32_t __stdcall default_delete_object(void* object) noexcept {
  return ::DeleteObject(static_cast<HGDIOBJ>(object));
}

std::int32_t __stdcall default_get_text_extent(
    void* device_context, const char* text, std::int32_t count,
    ActionDialogPaintSize* size) noexcept {
  return ::GetTextExtentPoint32A(
      static_cast<HDC>(device_context), text, count,
      reinterpret_cast<SIZE*>(size));
}

void* __fastcall default_extract_record_text(void* record, void*) noexcept {
  return copy_nondigits(record);
}

void __cdecl default_draw_text(
    void* device_context, const char* text, std::int32_t count,
    NativeTextRectangle* rectangle, std::uint32_t flags,
    std::uint32_t text_color, std::uint32_t shadow_color,
    void* parameters) noexcept {
  draw_native_text(
      device_context, text, count, rectangle, flags, text_color,
      shadow_color, parameters);
}

std::uint8_t __fastcall default_record_class(const void* record, void*) noexcept {
  return record_byte_2b(static_cast<const std::uint8_t*>(record));
}

std::uint8_t __fastcall default_record_condition(
    const void* record, void*) noexcept {
  return record_byte_2c(static_cast<const std::uint8_t*>(record));
}

const char* __cdecl default_class_text(std::uint32_t index) noexcept {
  std::uint32_t pointer = 0;
  std::memcpy(&pointer,
              reinterpret_cast<const void*>(static_cast<std::uintptr_t>(
                  kClassTextTable + (index & 0xFFU) * sizeof(pointer))),
              sizeof(pointer));
  return reinterpret_cast<const char*>(
      static_cast<std::uintptr_t>(pointer));
}

void* __stdcall default_create_pen(
    std::int32_t style, std::int32_t width,
    std::uint32_t color) noexcept {
  return static_cast<void*>(::CreatePen(style, width, color));
}

void* __stdcall default_select_object(
    void* device_context, void* object) noexcept {
  return static_cast<void*>(::SelectObject(
      static_cast<HDC>(device_context), static_cast<HGDIOBJ>(object)));
}

std::int32_t __stdcall default_move_to(
    void* device_context, std::int32_t x, std::int32_t y,
    ActionDialogPaintPoint* previous) noexcept {
  return ::MoveToEx(static_cast<HDC>(device_context), x, y,
                    reinterpret_cast<LPPOINT>(previous));
}

std::int32_t __stdcall default_line_to(
    void* device_context, std::int32_t x, std::int32_t y) noexcept {
  return ::LineTo(static_cast<HDC>(device_context), x, y);
}

const ActionDialogPaintDependencies kDefaultDependencies{
    &default_initialize_resource,
    &default_global_mode_is_one,
    &default_register_exit,
    &default_get_dialog_item,
    &default_send_message,
    &default_get_cursor_position,
    &default_point_in_rectangle,
    &default_is_window_enabled,
    &default_select_palette,
    &default_create_rectangle_region,
    &default_select_clip_region,
    &default_draw_tiled_background,
    &default_create_solid_brush,
    &default_fill_rectangle,
    &default_delete_object,
    &default_get_text_extent,
    &native_strlen,
    &default_extract_record_text,
    &default_draw_text,
    &default_record_class,
    &default_record_condition,
    &threshold_from_remainder,
    &default_class_text,
    &default_create_pen,
    &default_select_object,
    &default_move_to,
    &default_line_to,
};

ActionDialogPaintDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionDialogPaintDependencies& action_dialog_paint_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_paint_dependencies() noexcept {
  dependencies = kDefaultDependencies;
  initialization_flags_state() = 0;
  std::memset(normal_resource(), 0, sizeof(PaintResourceStorage));
  std::memset(selected_resource(), 0, sizeof(PaintResourceStorage));
}

std::uint8_t action_dialog_paint_initialization_flags() noexcept {
  return initialization_flags_state();
}

void set_action_dialog_paint_initialization_flags(std::uint8_t flags) noexcept {
  initialization_flags_state() = flags;
}

void* action_dialog_paint_normal_resource() noexcept {
  return normal_resource();
}

void* action_dialog_paint_selected_resource() noexcept {
  return selected_resource();
}

std::uint32_t __fastcall paint_action_dialog_item_default_paint(
    void* receiver, void*, void* draw_item_pointer) noexcept {
  auto& hooks = dependencies;
  auto& flags = initialization_flags_state();
  if ((flags & 1U) == 0U) {
    flags = static_cast<std::uint8_t>(flags | 1U);
    (void)hooks.initialize_resource(
        action_dialog_paint_normal_resource(), nullptr, 2U, 5U);
    (void)hooks.initialize_resource(
        action_dialog_paint_selected_resource(), nullptr, 2U, 5U);
    (void)hooks.register_exit();
  }

  auto* const draw_item =
      static_cast<ActionDialogDrawItem*>(draw_item_pointer);

  std::uint32_t shadow_color = kNoShadow;
  if (hooks.global_mode_is_one(
          reinterpret_cast<const void*>(kGlobalModeAddress), nullptr) != 0U) {
    shadow_color = kWhite;
  }

  void* const dialog = load_field<void*>(receiver, kDialogOffset);
  void* const list = hooks.get_dialog_item(
      dialog, static_cast<std::int32_t>(kActionListControl));

  NativeTextRectangle list_rectangle{};
  (void)hooks.send_message(
      list, kListGetItemRectangle, 0U,
      reinterpret_cast<std::uintptr_t>(&list_rectangle));

  ActionDialogPaintPoint cursor{};
  (void)hooks.get_cursor_position(&cursor);
  cursor.x = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(cursor.x) -
      (static_cast<std::uint32_t>(list_rectangle.left) + 1U));

  std::int32_t vertical_adjustment = list_rectangle.top;
  vertical_adjustment = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(vertical_adjustment) +
      static_cast<std::uint32_t>(draw_item->rectangle.bottom));
  vertical_adjustment = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(vertical_adjustment) -
      static_cast<std::uint32_t>(draw_item->rectangle.top));
  vertical_adjustment = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(vertical_adjustment) + 7U);
  cursor.y = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(cursor.y) -
      static_cast<std::uint32_t>(vertical_adjustment));

  bool hovered = false;
  if (hooks.point_in_rectangle(
          &draw_item->rectangle, cursor.x, cursor.y) != 0) {
    hovered = hooks.send_message(list, kListPointToIndex, 0U, 0U) != 0;
  }

  void* resource = action_dialog_paint_normal_resource();
  std::uint32_t background_color = kNormalColor;
  std::uint32_t text_color = kNormalTextColor;

  if (hovered) {
    resource = action_dialog_paint_selected_resource();
    background_color = kHoverColor;
    text_color = kWhite;
    shadow_color = kNoShadow;
  }
  if (hooks.is_window_enabled(list) == 0) {
    text_color = kDisabledTextColor;
    shadow_color = kWhite;
  }

  if (draw_item->item_window != list) return 0U;

  hooks.select_palette(
      reinterpret_cast<void*>(kPaletteAddress), draw_item->device_context, 1);

  ActionDialogPaintPoint tile_origin{};
  const auto item_height = hooks.send_message(
      list, kListItemHeight, 0U, 0U);
  const auto header_height = hooks.send_message(
      list, kListHeaderHeight, 0U, 0U);
  if (item_height != -1 && header_height != -1) {
    tile_origin.y = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(item_height) *
        static_cast<std::uint32_t>(header_height));
  }

  NativeTextRectangle clipped = draw_item->rectangle;
  if (clipped.left > 0) {
    draw_item->rectangle.left = --clipped.left;
    draw_item->rectangle.right = ++clipped.right;
    draw_item->rectangle.top = --clipped.top;
    draw_item->rectangle.bottom = ++clipped.bottom;
  }

  void* const region = hooks.create_rectangle_region(&clipped);
  (void)hooks.select_clip_region(draw_item->device_context, region);
  const std::int32_t rectangle_array[4] = {
      clipped.left, clipped.top, clipped.right, clipped.bottom};
  const std::int32_t point_array[2] = {tile_origin.x, tile_origin.y};
  if (hooks.draw_tiled_background(
          resource, draw_item->device_context, background_color,
          rectangle_array, point_array, 0) == 0U) {
    void* const brush = hooks.create_solid_brush(background_color);
    (void)hooks.fill_rectangle(
        draw_item->device_context, &clipped, brush);
    (void)hooks.delete_object(brush);
  }

  void* record = nullptr;
  if (hooks.send_message(
          list, kListItemRecord, draw_item->item_id,
          reinterpret_cast<std::uintptr_t>(&record)) != -1) {
    NativeTextRectangle text_rectangle = draw_item->rectangle;
    text_rectangle.left = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(text_rectangle.left) + 5U);
    if (draw_item->rectangle.left > 0) --text_rectangle.left;

    ActionDialogPaintSize extent{};
    const auto* const first_label =
        reinterpret_cast<const char*>(kFirstLabelAddress);
    (void)hooks.get_text_extent(
        draw_item->device_context, first_label,
        static_cast<std::int32_t>(hooks.string_length(first_label)),
        &extent);
    text_rectangle.right = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(text_rectangle.left) +
        static_cast<std::uint32_t>(extent.width));

    const auto* const record_text =
        static_cast<const char*>(hooks.extract_record_text(record, nullptr));
    hooks.draw_text(
        draw_item->device_context, record_text, -1, &text_rectangle,
        kTextFlags, text_color, shadow_color, nullptr);

    text_rectangle.left = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(text_rectangle.right) + 5U);
    const auto* const second_label =
        reinterpret_cast<const char*>(kSecondLabelAddress);
    (void)hooks.get_text_extent(
        draw_item->device_context, second_label,
        static_cast<std::int32_t>(hooks.string_length(second_label)),
        &extent);
    text_rectangle.right = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(text_rectangle.left) + 7U +
        static_cast<std::uint32_t>(extent.width));

    void* const white_pen = hooks.create_pen(0, 1, kWhite);
    void* const silver_pen = hooks.create_pen(0, 1, 0x00C0C0C0U);
    void* const original_pen = hooks.select_object(
        draw_item->device_context, silver_pen);
    (void)hooks.move_to(
        draw_item->device_context, text_rectangle.left,
        text_rectangle.top, nullptr);
    (void)hooks.line_to(
        draw_item->device_context, text_rectangle.left,
        text_rectangle.bottom);
    ++text_rectangle.left;
    (void)hooks.select_object(draw_item->device_context, white_pen);
    (void)hooks.move_to(
        draw_item->device_context, text_rectangle.left,
        text_rectangle.top, nullptr);
    (void)hooks.line_to(
        draw_item->device_context, text_rectangle.left,
        text_rectangle.bottom);
    ++text_rectangle.left;
    (void)hooks.select_object(draw_item->device_context, original_pen);
    (void)hooks.delete_object(white_pen);
    (void)hooks.delete_object(silver_pen);
    text_rectangle.left = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(text_rectangle.left) + 5U);

    if (!hovered && hooks.is_window_enabled(list) != 0) {
      const auto condition = hooks.record_condition(record, nullptr);
      const auto class_index = hooks.record_class(record, nullptr);
      if (hooks.class_threshold(class_index, condition) != 0U) {
        text_color = kQualifiedClassTextColor;
      }
    }

    hooks.draw_text(
        draw_item->device_context,
        hooks.class_text(hooks.record_class(record, nullptr)), -1,
        &text_rectangle, kTextFlags, text_color, shadow_color, nullptr);
  }
  (void)hooks.delete_object(region);
  return 0U;
}

}  // namespace caocao::native
