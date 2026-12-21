#include <caocao/native/unit_info_preview.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/resource_record_loaders.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/window_transition.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kActionRecordBase = 0x004AF4C0U;
constexpr std::uintptr_t kClassNames = 0x0048BD40U;
constexpr std::uintptr_t kImageListSource = 0x00492E10U;
constexpr std::uintptr_t kHitAreaWindowAddress = 0x004B5FF8U;
constexpr std::uintptr_t kEffectAreaWindowAddress = 0x004B5FFCU;
constexpr std::uintptr_t kHitAreaWidthAddress = 0x00486898U;
constexpr std::uintptr_t kHitAreaHeightAddress = 0x0048689CU;
constexpr std::uintptr_t kEffectAreaWidthAddress = 0x004868A8U;
constexpr std::uintptr_t kEffectAreaHeightAddress = 0x004868ACU;
constexpr char kHitAreaResource[] = "HITAREA.E5";
constexpr char kEffectAreaResource[] = "EFFAREA.E5";
constexpr std::size_t kRecordSize = 0x46U;
constexpr std::size_t kSelectionOffset = 0x2024U;
constexpr std::size_t kTrackerOffset = 0x2028U;
constexpr std::size_t kHitBitmapOffset = 0x24U;
constexpr std::size_t kEffectBitmapOffset = 0x1024U;

template <typename T>
T read_native_value(std::uintptr_t address) noexcept {
  T value{};
  std::memcpy(&value, reinterpret_cast<const void*>(address), sizeof(value));
  return value;
}

void* subobject(void* object, std::size_t offset) noexcept {
  return static_cast<std::uint8_t*>(object) + offset;
}

std::uint8_t field_byte(const void* object, std::size_t offset) noexcept {
  return *reinterpret_cast<const std::uint8_t*>(
      static_cast<const std::uint8_t*>(object) + offset);
}

std::int32_t add_i32(std::int32_t first, std::int32_t second) noexcept {
  return std::bit_cast<std::int32_t>(
      static_cast<std::uint32_t>(first) +
      static_cast<std::uint32_t>(second));
}

std::int32_t subtract_i32(
    std::int32_t first, std::int32_t second) noexcept {
  return std::bit_cast<std::int32_t>(
      static_cast<std::uint32_t>(first) -
      static_cast<std::uint32_t>(second));
}

std::int32_t divide_by_two(std::int32_t value) noexcept {
  return value / 2;
}

void* __stdcall default_get_dlg_item(
    void* dialog, std::int32_t identifier) noexcept {
  return static_cast<void*>(::GetDlgItem(
      static_cast<HWND>(dialog), identifier));
}

std::int32_t __stdcall default_set_window_text(
    void* window, const char* text) noexcept {
  return ::SetWindowTextA(static_cast<HWND>(window), text);
}

std::int32_t __stdcall default_set_dlg_item_text(
    void* dialog, std::int32_t identifier, const char* text) noexcept {
  return ::SetDlgItemTextA(static_cast<HWND>(dialog), identifier, text);
}

std::int32_t __stdcall default_set_dlg_item_int(
    void* dialog, std::int32_t identifier, std::uint32_t value,
    std::int32_t signed_value) noexcept {
  return ::SetDlgItemInt(
      static_cast<HWND>(dialog), identifier, value, signed_value);
}

const char* __fastcall default_record_name(
    const void* record, void*) noexcept {
  return static_cast<const char*>(record);
}

void __fastcall default_attach_control(
    void* tracker, void* unused_edx, void* control) noexcept {
  install_window_tracker_46280a(
      tracker, unused_edx,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(control)));
}

std::uint8_t __fastcall default_hit_area_index(
    const void* record, void*) noexcept {
  return field_byte(record, 0x0cU);
}

std::uint8_t __fastcall default_effect_area_index(
    const void* record, void*) noexcept {
  return field_u8_425b50(record);
}

std::uint8_t __fastcall default_movement_value(
    const void* record, void*) noexcept {
  return field_u8_425ad0(record);
}

std::uint8_t __fastcall default_class_index(
    const void* record, void*) noexcept {
  return field_u8_43e320(record);
}

std::uint8_t __fastcall default_tracker_y(
    const void* record, void*) noexcept {
  return field_u8_41c330(record);
}

std::uint32_t __fastcall default_image_list(
    const void* source, void*) noexcept {
  return field_u32_45f670(source);
}

void __fastcall default_move_to(
    void* rectangle, void*, std::int32_t x, std::int32_t y) noexcept {
  move_window_image_46341d(
      rectangle, nullptr, static_cast<std::uint32_t>(x),
      static_cast<std::uint32_t>(y));
}

const char* __cdecl default_fixed_text() noexcept {
  return "";
}

const char* __fastcall default_class_name(
    std::uint8_t index, void*) noexcept {
  return reinterpret_cast<const char* const*>(kClassNames)[index];
}

void __cdecl default_format_name(
    char* output, std::uint32_t index) noexcept {
  load_resource_records_96_40bf82(output, index);
}

void* __fastcall default_reset_resource(void* resource) noexcept {
  return clear_first_u32_and_return_4032b0(resource);
}

bool __fastcall default_open_resource(
    void* resource, void*, const char* path) noexcept {
  return read_lzss_resource_41fb35(resource, path);
}

std::uint32_t __fastcall default_decode_resource(
    void* resource, void*, std::int32_t index,
    std::uint8_t* output) noexcept {
  return decompress_lzss_resource_41fc89(resource, index, output);
}

std::uint32_t __fastcall default_close_resource(
    void* resource, void*) noexcept {
  return close_owned_handle_4192c5(static_cast<std::uint32_t*>(resource));
}

std::uint32_t __fastcall default_destroy_resource(
    void* resource, void*) noexcept {
  return destroy_action_record_4032d0(static_cast<std::uint32_t*>(resource));
}

std::int32_t __stdcall default_show_window(
    void* window, std::int32_t command) noexcept {
  return ::ShowWindow(static_cast<HWND>(window), command);
}

void __cdecl default_select_surface(std::int32_t surface) noexcept {
  select_surface_draw_base_47cae3(surface);
}

void __cdecl default_set_surface_mode(std::uint32_t mode) noexcept {
  set_selected_surface_mode_47d1ca(mode);
}

void __cdecl default_configure_surface(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  configure_selected_primary_surface_47d1f1(state, color, tail_color);
}

void __cdecl default_draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  draw_surface_bitmap_47e09b(x, y, width, height, bitmap);
}

std::uint32_t __cdecl default_global_u32(
    std::uintptr_t address) noexcept {
  return read_native_value<std::uint32_t>(address);
}

void* __cdecl default_hit_area_window() noexcept {
  return read_native_value<void*>(kHitAreaWindowAddress);
}

void* __cdecl default_effect_area_window() noexcept {
  return read_native_value<void*>(kEffectAreaWindowAddress);
}

std::int32_t __cdecl default_client_rectangle_in_parent(
    void* window, NativeClientRectangle* rectangle) noexcept {
  return get_client_rectangle_in_parent_461b6a(window, rectangle);
}

void* __stdcall default_set_parent(
    void* child, void* parent) noexcept {
  return static_cast<void*>(::SetParent(
      static_cast<HWND>(child), static_cast<HWND>(parent)));
}

std::int32_t __stdcall default_set_window_position(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept {
  return ::SetWindowPos(
      static_cast<HWND>(window), static_cast<HWND>(insert_after), x, y,
      width, height, flags);
}

std::int32_t __stdcall default_move_window(
    void* window, std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t repaint) noexcept {
  return ::MoveWindow(
      static_cast<HWND>(window), x, y, width, height, repaint);
}

constexpr UnitInfoPreviewDependencies kDefaultDependencies = {
    &default_get_dlg_item,
    &default_set_window_text,
    &default_set_dlg_item_text,
    &default_set_dlg_item_int,
    &default_record_name,
    &default_attach_control,
    &default_hit_area_index,
    &default_effect_area_index,
    &default_movement_value,
    &default_class_index,
    &default_tracker_y,
    &default_image_list,
    &default_move_to,
    &default_fixed_text,
    &default_class_name,
    &default_format_name,
    &default_reset_resource,
    &default_open_resource,
    &default_decode_resource,
    &default_close_resource,
    &default_destroy_resource,
    &default_show_window,
    &default_select_surface,
    &default_set_surface_mode,
    &default_configure_surface,
    &default_draw_bitmap,
    &default_global_u32,
    &default_hit_area_window,
    &default_effect_area_window,
    &default_client_rectangle_in_parent,
    &default_set_parent,
    &default_set_window_position,
    &default_move_window,
};

UnitInfoPreviewDependencies dependencies = kDefaultDependencies;

void* dialog_for(void* receiver) noexcept {
  return read_native_value<void*>(
      reinterpret_cast<std::uintptr_t>(receiver) + 4U);
}

const void* selected_record(void* receiver) noexcept {
  const auto index = field_byte(receiver, kSelectionOffset);
  return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(
      kActionRecordBase + static_cast<std::uintptr_t>(index) * kRecordSize));
}

void draw_area_preview(
    void* receiver, const void* record, UnitInfoRecordByteEntry selector_entry,
    std::uint8_t fallback,
    const char* resource_name, std::size_t bitmap_offset,
    void* preview_window, std::int32_t surface,
    std::uintptr_t width_address, std::uintptr_t height_address) noexcept {
  auto& hooks = dependencies;
  std::array<std::uint32_t, 65> resource{};
  (void)hooks.reset_resource(resource.data());
  const auto selector = selector_entry(record, nullptr);
  const auto index = selector == 0xffU ? fallback : selector;
  (void)hooks.open_resource(resource.data(), nullptr, resource_name);
  (void)hooks.decode_resource(
      resource.data(), nullptr, static_cast<std::int32_t>(index),
      static_cast<std::uint8_t*>(subobject(receiver, bitmap_offset)));
  (void)hooks.close_resource(resource.data(), nullptr);

  (void)hooks.show_window(preview_window, 0);
  hooks.select_surface(surface);
  hooks.set_surface_mode(7U);
  hooks.configure_surface(0U, 0U, 0U);
  const auto width = hooks.global_u32(width_address);
  const auto height = hooks.global_u32(height_address);
  hooks.draw_bitmap(
      0, 0, width, static_cast<std::int32_t>(height),
      static_cast<const std::uint8_t*>(subobject(receiver, bitmap_offset)));
  hooks.select_surface(0);
  (void)hooks.destroy_resource(resource.data(), nullptr);
}

}  // namespace

UnitInfoPreviewDependencies& unit_info_preview_dependencies() noexcept {
  return dependencies;
}

void reset_unit_info_preview_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall refresh_unit_info_preview_46fa85(
    void* receiver, void*) noexcept {
  auto& hooks = unit_info_preview_dependencies();
  void* const dialog = dialog_for(receiver);

  const char* const fixed_text = hooks.fixed_text();
  void* const fixed_control = hooks.get_dlg_item(dialog, 0x523);
  (void)hooks.set_window_text(fixed_control, fixed_text);

  const void* const record = selected_record(receiver);
  const char* const record_name = hooks.record_name(record, nullptr);
  void* const record_control = hooks.get_dlg_item(dialog, 0x522);
  (void)hooks.set_window_text(record_control, record_name);

  void* const tracker_control = hooks.get_dlg_item(dialog, 0x526);
  (void)hooks.attach_control(
      subobject(receiver, kTrackerOffset), nullptr, tracker_control);

  const auto tracker_y = hooks.tracker_y(record, nullptr);
  const auto image_list = hooks.image_list(
      reinterpret_cast<const void*>(kImageListSource), nullptr);
  hooks.move_to(
      subobject(receiver, kTrackerOffset), nullptr,
      static_cast<std::int32_t>(image_list),
      static_cast<std::int32_t>(tracker_y));

  const auto class_index = hooks.class_index(record, nullptr);
  const char* const class_text = hooks.class_name(class_index, nullptr);
  (void)hooks.set_dlg_item_text(
      dialog, 0x3FF, class_text);
  const auto movement = hooks.movement_value(record, nullptr);
  (void)hooks.set_dlg_item_int(
      dialog, 0x3F2, movement, 0);

  std::array<char, 204> text{};
  hooks.format_name(text.data(), field_byte(receiver, kSelectionOffset));
  void* const name_control = hooks.get_dlg_item(dialog, 0x525);
  (void)hooks.set_window_text(name_control, text.data());

  refresh_hit_area_preview_46fc40(receiver, nullptr);
  refresh_effect_area_preview_46fd6f(receiver, nullptr);
  layout_unit_info_previews_46fe96(receiver, nullptr);
  hooks.select_surface(0);
}

void __fastcall refresh_hit_area_preview_46fc40(
    void* receiver, void*) noexcept {
  auto& hooks = unit_info_preview_dependencies();
  const void* const record = selected_record(receiver);
  draw_area_preview(
      receiver, record, hooks.hit_area_index, 0x10U,
      kHitAreaResource, kHitBitmapOffset,
      hooks.hit_area_window(), 0x0B, kHitAreaWidthAddress,
      kHitAreaHeightAddress);
}

void __fastcall refresh_effect_area_preview_46fd6f(
    void* receiver, void*) noexcept {
  auto& hooks = unit_info_preview_dependencies();
  const void* const record = selected_record(receiver);
  draw_area_preview(
      receiver, record, hooks.effect_area_index, 1U,
      kEffectAreaResource, kEffectBitmapOffset,
      hooks.effect_area_window(), 0x0C, kEffectAreaWidthAddress,
      kEffectAreaHeightAddress);
}

void __fastcall layout_unit_info_previews_46fe96(
    void* receiver, void*) noexcept {
  auto& hooks = unit_info_preview_dependencies();
  void* const dialog = dialog_for(receiver);

  NativeClientRectangle rectangle{};
  (void)hooks.client_rectangle_in_parent(
      hooks.get_dlg_item(dialog, 0x527), &rectangle);

  const auto hit_height_plus_two = add_i32(
      static_cast<std::int32_t>(hooks.global_u32(kHitAreaHeightAddress)), 2);
  const auto hit_width_plus_two = add_i32(
      static_cast<std::int32_t>(hooks.global_u32(kHitAreaWidthAddress)), 2);
  const auto hit_top_term = add_i32(rectangle.top, -2);
  const auto hit_y = divide_by_two(subtract_i32(
      add_i32(hit_top_term, rectangle.bottom),
      static_cast<std::int32_t>(hooks.global_u32(kHitAreaHeightAddress))));
  const auto hit_left_term = add_i32(rectangle.left, -2);
  const auto hit_x = divide_by_two(subtract_i32(
      add_i32(hit_left_term, rectangle.right),
      static_cast<std::int32_t>(hooks.global_u32(kHitAreaWidthAddress))));

  void* const hit_control = hooks.get_dlg_item(dialog, 0x527);
  (void)hooks.set_window_position(
      hit_control, nullptr, hit_x, hit_y, hit_width_plus_two,
      hit_height_plus_two, 0x0CU);

  void* const hit_window = hooks.hit_area_window();
  void* const hit_parent = hooks.get_dlg_item(dialog, 0x527);
  (void)hooks.set_parent(hit_window, hit_parent);
  const auto hit_move_width =
      static_cast<std::int32_t>(hooks.global_u32(kHitAreaWidthAddress));
  const auto hit_move_height =
      static_cast<std::int32_t>(hooks.global_u32(kHitAreaHeightAddress));
  (void)hooks.move_window(
      hit_window, 0, 0, hit_move_width, hit_move_height, 0);

  (void)hooks.client_rectangle_in_parent(
      hooks.get_dlg_item(dialog, 0x528), &rectangle);

  const auto effect_height_plus_two = add_i32(
      static_cast<std::int32_t>(hooks.global_u32(kEffectAreaHeightAddress)), 2);
  const auto effect_width_plus_two = add_i32(
      static_cast<std::int32_t>(hooks.global_u32(kEffectAreaWidthAddress)), 2);
  const auto effect_top_term = add_i32(rectangle.top, -2);
  const auto effect_y = divide_by_two(subtract_i32(
      add_i32(effect_top_term, rectangle.bottom),
      static_cast<std::int32_t>(hooks.global_u32(kEffectAreaHeightAddress))));
  const auto effect_left_term = add_i32(rectangle.left, -2);
  const auto effect_x = divide_by_two(subtract_i32(
      add_i32(effect_left_term, rectangle.right),
      static_cast<std::int32_t>(hooks.global_u32(kEffectAreaWidthAddress))));

  void* const effect_control = hooks.get_dlg_item(dialog, 0x528);
  (void)hooks.set_window_position(
      effect_control, nullptr, effect_x, effect_y, effect_width_plus_two,
      effect_height_plus_two, 0x0CU);

  void* const effect_window = hooks.effect_area_window();
  void* const effect_parent = hooks.get_dlg_item(dialog, 0x528);
  (void)hooks.set_parent(effect_window, effect_parent);
  const auto effect_move_width =
      static_cast<std::int32_t>(hooks.global_u32(kEffectAreaWidthAddress));
  const auto effect_move_height =
      static_cast<std::int32_t>(hooks.global_u32(kEffectAreaHeightAddress));
  (void)hooks.move_window(
      effect_window, 0, 0, effect_move_width, effect_move_height, 0);

  (void)hooks.show_window(hit_window, 5);
  (void)hooks.show_window(effect_window, 5);
}

}  // namespace caocao::native
