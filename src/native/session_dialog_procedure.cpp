#include <caocao/native/session_dialog_procedure.hpp>

#include <caocao/native/action_record_operations.hpp>
#include <caocao/native/action_records.hpp>
#include <caocao/native/action_stats.hpp>
#include <caocao/native/action_list.hpp>
#include <caocao/native/dialog_support.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_lookup_tables.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/scene_resource_loading.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/session_dialog_surfaces.hpp>
#include <caocao/native/session_dialog_ui.hpp>
#include <caocao/native/session_detail_background.hpp>
#include <caocao/native/session_status_panel.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/window_dialog_content.hpp>
#include <caocao/native/window_client_rectangle.hpp>
#include <caocao/native/window_paint_forwarders.hpp>
#include <caocao/native/window_state.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kSessionUnitResource = 0x004AC538U;
constexpr std::uintptr_t kSessionPortraitHolder = 0x004A1110U;
constexpr std::uintptr_t kClassNameTable = 0x0048BEA8U;
constexpr std::uintptr_t kUnavailableLevelText = 0x00486AD4U;
constexpr std::uintptr_t kSessionObjectSlot = 0x004B5E84U;
constexpr std::uintptr_t kGameWindowSlot = 0x004B6A68U;
constexpr std::uintptr_t kSessionResourceHolder = 0x004AAB80U;
constexpr std::uintptr_t kFirstSessionWindowSlot = 0x004B5FE8U;
constexpr std::uintptr_t kSecondSessionWindowSlot = 0x004B5FECU;
constexpr std::uintptr_t kThirdSessionWindowSlot = 0x004B600CU;
constexpr std::uintptr_t kPrimaryWidthSlot = 0x00486858U;
constexpr std::uintptr_t kPrimaryHeightSlot = 0x0048685CU;
constexpr std::uintptr_t kSecondaryWidthSlot = 0x00486868U;
constexpr std::uintptr_t kSecondaryHeightSlot = 0x0048686CU;
constexpr std::uintptr_t kThirdWidthSlot = 0x004868E8U;
constexpr std::uintptr_t kThirdHeightSlot = 0x004868ECU;
constexpr std::uintptr_t kTimingState = 0x004B1B18U;
constexpr std::uintptr_t kDirectSoundState = 0x004B69B0U;
constexpr char kSelectResource[] = {
    'U', '_', 'S', 'E', 'L', 'E', 'C', 'T', '.', 'E', '5', '\0'};
constexpr std::size_t kWindowOffset = 0x88U;
constexpr std::size_t kSelectedIndexOffset = 0x08U;
constexpr std::size_t kRecordTableOffset = 0x00U;

std::uint8_t load_u8(const void* object, std::size_t offset) noexcept {
  return static_cast<const std::uint8_t*>(object)[offset];
}

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value,
              static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::uint32_t load_fixed_u32(std::uintptr_t address) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, reinterpret_cast<const void*>(address), sizeof(value));
  return value;
}

template <typename T>
T* native_pointer(std::uintptr_t address) noexcept {
  return reinterpret_cast<T*>(address);
}

void set_detail_integer(
    HWND window, int control, std::uint32_t value) noexcept {
  ::SetDlgItemInt(window, control, value, FALSE);
}

void set_detail_text(
    HWND window, int control, const char* text) noexcept {
  ::SetDlgItemTextA(window, control, text);
}

void invalidate_control_rectangle(
    const SessionDetailInvalidationDependencies& hooks,
    HWND dialog, HWND control) noexcept {
  NativeClientRectangle rectangle{};
  (void)hooks.get_client_rectangle(control, &rectangle);
  (void)hooks.invalidate_rectangle(
      dialog, reinterpret_cast<const RECT*>(&rectangle), FALSE);
}

void* fixed_pointer(std::uintptr_t address) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      load_fixed_u32(address)));
}

void draw_resource_surface(
    SessionDialogLayoutDependencies& hooks,
    void* resource, std::int32_t index, std::uint32_t output_offset,
    std::int32_t width, std::int32_t height) noexcept {
  auto* const holder = hooks.get_fixed_address(kSessionResourceHolder);
  auto* const output = native_pointer<std::uint8_t>(
      static_cast<std::uintptr_t>(hooks.get_container_extent(
          holder, output_offset, 0U, 4U)));
  (void)hooks.decode_resource(resource, index, output);
  const auto* const draw_output = native_pointer<const std::uint8_t>(
      static_cast<std::uintptr_t>(hooks.get_container_extent(
          holder, output_offset, 0U, 4U)));
  hooks.draw_bitmap(
      0, 0, static_cast<std::uint32_t>(width), height, draw_output);
}

void* __stdcall default_get_dialog_item(
    void* window, int control) noexcept {
  return ::GetDlgItem(static_cast<HWND>(window), control);
}

int __stdcall default_get_client_rectangle(
    void* control, void* rectangle) noexcept {
  return get_client_rectangle_in_parent(
      static_cast<HWND>(control),
      static_cast<NativeClientRectangle*>(rectangle));
}

int __stdcall default_invalidate_rectangle(
    void* window, const void* rectangle, int erase) noexcept {
  return ::InvalidateRect(
      static_cast<HWND>(window), static_cast<const RECT*>(rectangle), erase);
}

int __stdcall default_update_dialog_window(void* window) noexcept {
  return ::UpdateWindow(static_cast<HWND>(window));
}

SessionDetailInvalidationDependencies kDefaultInvalidationDependencies = {
    &default_get_dialog_item,
    &default_get_client_rectangle,
    &default_invalidate_rectangle,
    &default_update_dialog_window};

SessionDetailInvalidationDependencies invalidate_dependencies =
    kDefaultInvalidationDependencies;

std::uint32_t __cdecl default_refresh_container_extent(
    void* object, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  return container_extent_pointer(object, offset, first_index, count);
}

std::int32_t __fastcall default_refresh_record_width(
    const void* record, void* unused_edx) noexcept {
  return dialog_record_width(record, unused_edx);
}

std::uint32_t __cdecl default_refresh_decompress(
    void* resource, std::int32_t index, std::uint8_t* output) noexcept {
  return decompress_lzss_resource(resource, index, output);
}

void __cdecl default_refresh_surface(std::uint32_t surface) noexcept {
  select_surface_draw_base(static_cast<std::int32_t>(surface));
}

void __cdecl default_refresh_mode(std::uint32_t mode) noexcept {
  set_selected_surface_mode(mode);
}

void __cdecl default_refresh_configure(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  configure_selected_primary_surface(state, color, tail_color);
}

std::uint32_t __cdecl default_refresh_probe(void* object) noexcept {
  return container_initial_probe(object);
}

void __cdecl default_refresh_draw(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  draw_surface_bitmap(x, y, width, height, bitmap);
}

std::uint8_t* __cdecl default_refresh_copy_nondigits(
    void* record) noexcept {
  return copy_nondigits(record);
}

int __stdcall default_refresh_set_text(
    void* window, int control, const char* text) noexcept {
  return ::SetDlgItemTextA(static_cast<HWND>(window), control, text);
}

int __stdcall default_refresh_set_integer(
    void* window, int control, std::uint32_t value,
    int signed_value) noexcept {
  return ::SetDlgItemInt(
      static_cast<HWND>(window), control, value, signed_value);
}

std::uint8_t __cdecl default_refresh_record_byte_2b(
    const std::uint8_t* record) noexcept {
  return record_byte_2b(record);
}

std::uint8_t __cdecl default_refresh_record_byte_2c(
    const std::uint8_t* record) noexcept {
  return record_byte_2c(record);
}

std::uint8_t __cdecl default_refresh_record_byte_2d(
    const std::uint8_t* record) noexcept {
  return record_byte_2d(record);
}

std::uint8_t __cdecl default_refresh_selector_0(
    const void* record, std::uint32_t doubled) noexcept {
  return query_doubled_selector_0(record, doubled);
}

std::uint8_t __cdecl default_refresh_selector_1(
    const void* record, std::uint32_t doubled) noexcept {
  return query_doubled_selector_1(record, doubled);
}

std::uint8_t __cdecl default_refresh_selector_2(
    const void* record, std::uint32_t doubled) noexcept {
  return query_doubled_selector_2(record, doubled);
}

std::uint8_t __cdecl default_refresh_selector_3(
    const void* record, std::uint32_t doubled) noexcept {
  return query_doubled_selector_3(record, doubled);
}

std::uint8_t __cdecl default_refresh_selector_4(
    const void* record, std::uint32_t doubled) noexcept {
  return query_doubled_selector_4(record, doubled);
}

std::uint32_t __fastcall default_refresh_score_500(
    const void* record, void* unused_edx) noexcept {
  return action_score_limit_500(record, unused_edx);
}

std::uint32_t __fastcall default_refresh_score_250(
    const void* record, void* unused_edx) noexcept {
  return action_score_limit_250(record, unused_edx);
}

std::uint32_t __cdecl default_refresh_initialize_block(
    void* object, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  return initialize_three_default_configure_block(
      object, first, second, third);
}

// The session detail panel (native 0x0045C697) receives the general's
// 0x48-byte unit record directly and calls the five direct action-score
// routines (0x00407126, 0x00407188, 0x00407157, 0x004071B9, 0x004071EA).
// The unit_stat_default_unit_stat_* family instead expects a battle unit
// record whose first dword indexes the general table; feeding a general
// record to it dereferences a wild pointer.
std::uint32_t __fastcall default_refresh_unit_stat_1(
    const void* record, void* unused_edx) noexcept {
  return action_stat_default_action_score_slot_1(record, unused_edx);
}

std::uint32_t __fastcall default_refresh_unit_stat_2(
    const void* record, void* unused_edx) noexcept {
  return action_stat_default_action_score_slot_3(record, unused_edx);
}

std::uint32_t __fastcall default_refresh_unit_stat_3(
    const void* record, void* unused_edx) noexcept {
  return action_stat_default_action_score_slot_2(record, unused_edx);
}

std::uint32_t __fastcall default_refresh_unit_stat_4(
    const void* record, void* unused_edx) noexcept {
  return action_stat_default_action_score_slot_4(record, unused_edx);
}

std::uint32_t __fastcall default_refresh_unit_stat_5(
    const void* record, void* unused_edx) noexcept {
  return action_stat_default_action_score_slot_5(record, unused_edx);
}

std::uint8_t __fastcall default_refresh_final_score(
    const void* record, void* unused_edx) noexcept {
  return action_record_score_default_stat_49f(record, unused_edx);
}

void __fastcall default_refresh_invalidate(
    void* object, void* unused_edx) noexcept {
  invalidate_session_detail_controls(object, unused_edx);
}

std::uint32_t __fastcall default_refresh_read_width(
    const void*, void*) noexcept {
  return load_fixed_u32(kThirdWidthSlot);
}

std::uint32_t __fastcall default_refresh_read_height(
    const void*, void*) noexcept {
  return load_fixed_u32(kThirdHeightSlot);
}

void* __cdecl default_dispatch_get_session_object() noexcept {
  return fixed_pointer(kSessionObjectSlot);
}

void* __cdecl default_dispatch_get_game_window() noexcept {
  return fixed_pointer(kGameWindowSlot);
}

void* __cdecl default_dispatch_get_timing_state() noexcept {
  return reinterpret_cast<void*>(kTimingState);
}

void* __cdecl default_dispatch_get_direct_sound_state() noexcept {
  return reinterpret_cast<void*>(kDirectSoundState);
}

void __cdecl default_dispatch_attach_window(void* object, void* window) noexcept {
  attach_session_dialog_window(object, window);
}

void __cdecl default_dispatch_initialize_graphics(void* object) noexcept {
  initialize_session_dialog_graphics(object);
}

void __cdecl default_dispatch_render_items(void* object) noexcept {
  render_session_items(object);
}

void __cdecl default_dispatch_refresh_units(void* object) noexcept {
  refresh_session_units(object);
}

void __cdecl default_dispatch_paint_status(void* object) noexcept {
  paint_session_status_panel(object);
}

void __cdecl default_dispatch_refresh_details(void* object) noexcept {
  refresh_session_unit_details(object, nullptr);
}

void __cdecl default_dispatch_center_window(void* window, void* anchor) noexcept {
  center_action_window(window, anchor);
}

void __cdecl default_dispatch_draw_list_item(
    void* item, std::int32_t mode, std::int32_t* point) noexcept {
  draw_window_list_item_default(item, mode, point);
}

void __cdecl default_dispatch_draw_owner_item(
    void* device_context, void* window, std::int32_t mode, void* parameters,
    std::int32_t* rectangle) noexcept {
  draw_window_owner_draw_default(
      device_context, window, mode, parameters, rectangle);
}

void __cdecl default_dispatch_set_deadline(
    void* timing, void* unused, std::uint32_t amount) noexcept {
  set_timing_deadline_default_set_deadline(timing, unused, amount);
}

void __cdecl default_dispatch_wait_for_timing(void*) noexcept {
  wait_for_timing();
}

void __cdecl default_dispatch_play_sound(
    void* state, std::uint32_t sound, std::uint32_t restart) noexcept {
  play_sound_reset(
      static_cast<DirectSoundState*>(state), static_cast<std::int32_t>(sound),
      static_cast<std::int32_t>(restart));
}

void __cdecl default_dispatch_restore_surfaces(void*) noexcept {
  restore_session_dialog_surfaces();
}

int __stdcall default_dispatch_end_dialog(
    void* dialog, std::intptr_t result) noexcept {
  return ::EndDialog(static_cast<HWND>(dialog), result);
}

void __cdecl default_dispatch_set_selection(
    void* object, std::uint32_t selection) noexcept {
  set_session_selection(object, static_cast<std::uint8_t>(selection));
}

void __cdecl default_dispatch_clear_list(void* object) noexcept {
  clear_list_state(object);
}

std::uint32_t __cdecl default_dispatch_rebuild_action_table() noexcept {
  return rebuild_action_table();
}

void __cdecl default_dispatch_reparent_child(void* window) noexcept {
  reparent_child_window(window);
}

void __cdecl default_dispatch_draw_border(
    void* device_context, void* window, std::int32_t mode,
    std::int32_t* rectangle) noexcept {
  draw_window_border_default(device_context, window, mode, rectangle);
}

void __cdecl default_dispatch_draw_styled_border(
    void* device_context, void* window, std::int32_t mode,
    std::int32_t* rectangle) noexcept {
  draw_window_styled_border_default(device_context, window, mode, rectangle);
}

void __cdecl default_dispatch_paint_detail_background(
    void* object, void* device_context, void* control) noexcept {
  paint_session_detail_background(object, nullptr, device_context, control);
}

void __cdecl default_dispatch_repaint_window(void* window) noexcept {
  repaint_window_default_refresh_window(window);
}

void* __cdecl default_layout_get_fixed_pointer(
    std::uintptr_t address) noexcept {
  return fixed_pointer(address);
}

void* __cdecl default_layout_get_fixed_address(
    std::uintptr_t address) noexcept {
  return reinterpret_cast<void*>(address);
}

std::uint32_t __cdecl default_layout_get_fixed_u32(
    std::uintptr_t address) noexcept {
  return load_fixed_u32(address);
}

int __stdcall default_layout_show_window(void* window, int command) noexcept {
  return ::ShowWindow(static_cast<HWND>(window), command);
}

int __stdcall default_layout_get_client_rectangle(
    void* window, void* rectangle) noexcept {
  return ::GetClientRect(
      static_cast<HWND>(window), static_cast<RECT*>(rectangle));
}

void* __stdcall default_layout_get_dialog_item(
    void* dialog, int control) noexcept {
  return ::GetDlgItem(static_cast<HWND>(dialog), control);
}

std::int32_t __cdecl default_layout_get_parent_rectangle(
    void* window, void* rectangle) noexcept {
  return get_client_rectangle_in_parent(
      window, static_cast<NativeClientRectangle*>(rectangle));
}

int __stdcall default_layout_move_window(
    void* window, int x, int y, int width, int height,
    int repaint) noexcept {
  return ::MoveWindow(
      static_cast<HWND>(window), x, y, width, height, repaint);
}

void* __stdcall default_layout_set_parent(
    void* child, void* parent) noexcept {
  return ::SetParent(static_cast<HWND>(child), static_cast<HWND>(parent));
}

int __stdcall default_layout_message_box(
    void* window, const char* text, const char* caption,
    std::uint32_t type) noexcept {
  return ::MessageBoxA(
      static_cast<HWND>(window), text, caption, type);
}

int __stdcall default_layout_set_window_position(
    void* window, void* insert_after, int x, int y, int width, int height,
    std::uint32_t flags) noexcept {
  return ::SetWindowPos(
      static_cast<HWND>(window), static_cast<HWND>(insert_after), x, y,
      width, height, flags);
}

void __cdecl default_layout_select_surface(std::int32_t surface) noexcept {
  select_surface_draw_base(surface);
}

void __cdecl default_layout_set_surface_mode(std::uint32_t mode) noexcept {
  set_selected_surface_mode(mode);
}

void __cdecl default_layout_configure_surface(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  configure_selected_primary_surface(state, color, tail_color);
}

void* __cdecl default_layout_initialize_resource(void* resource) noexcept {
  return clear_first_u32_and_return(resource);
}

bool __cdecl default_layout_open_resource(
    void* resource, const char* path) noexcept {
  return read_lzss_resource(resource, path);
}

std::uint32_t __cdecl default_layout_get_container_extent(
    void* object, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  return container_extent_pointer(object, offset, first_index, count);
}

std::uint32_t __cdecl default_layout_decode_resource(
    void* resource, std::int32_t index, std::uint8_t* output) noexcept {
  return decompress_lzss_resource(resource, index, output);
}

void __cdecl default_layout_draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  draw_surface_bitmap(x, y, width, height, bitmap);
}

std::uint32_t __fastcall default_layout_close_resource(void* handle) noexcept {
  return close_owned_handle(static_cast<std::uint32_t*>(handle));
}

std::uint32_t __fastcall default_layout_release_resource(
    void* handle) noexcept {
  return release_owned_handle(static_cast<std::uint32_t*>(handle));
}

SessionDialogLayoutDependencies kDefaultLayoutDependencies = {
    &default_layout_get_fixed_pointer,
    &default_layout_get_fixed_address,
    &default_layout_get_fixed_u32,
    &default_layout_show_window,
    &default_layout_get_client_rectangle,
    &default_layout_get_dialog_item,
    &default_layout_get_parent_rectangle,
    &default_layout_move_window,
    &default_layout_set_parent,
    &default_layout_message_box,
    &default_layout_set_window_position,
    &default_layout_select_surface,
    &default_layout_set_surface_mode,
    &default_layout_configure_surface,
    &default_layout_initialize_resource,
    &default_layout_open_resource,
    &default_layout_get_container_extent,
    &default_layout_decode_resource,
    &default_layout_draw_bitmap,
    &default_layout_close_resource,
    &default_layout_release_resource};

SessionDialogLayoutDependencies layout_dependencies =
    kDefaultLayoutDependencies;

SessionUnitDetailRefreshDependencies kDefaultRefreshDependencies = {
    &default_refresh_container_extent,
    &default_refresh_record_width,
    &default_refresh_decompress,
    &default_refresh_surface,
    &default_refresh_mode,
    &default_refresh_configure,
    &default_refresh_probe,
    &default_refresh_draw,
    &default_refresh_copy_nondigits,
    &default_refresh_set_text,
    &default_refresh_set_integer,
    &default_refresh_record_byte_2b,
    &default_refresh_record_byte_2c,
    &default_refresh_record_byte_2d,
    &default_refresh_selector_0,
    &default_refresh_selector_1,
    &default_refresh_selector_2,
    &default_refresh_selector_3,
    &default_refresh_selector_4,
    &default_refresh_score_500,
    &default_refresh_score_250,
    &default_refresh_initialize_block,
    &default_refresh_unit_stat_1,
    &default_refresh_unit_stat_2,
    &default_refresh_unit_stat_3,
    &default_refresh_unit_stat_4,
    &default_refresh_unit_stat_5,
    &default_refresh_final_score,
    &default_refresh_invalidate,
    reinterpret_cast<void*>(kSessionPortraitHolder),
    reinterpret_cast<void*>(kSessionUnitResource),
    reinterpret_cast<const char* const*>(kClassNameTable),
    reinterpret_cast<const char*>(kUnavailableLevelText),
    &default_refresh_read_width,
    &default_refresh_read_height};

SessionUnitDetailRefreshDependencies refresh_dependencies =
    kDefaultRefreshDependencies;

SessionDialogDispatchDependencies kDefaultDispatchDependencies = {
    &default_dispatch_get_session_object,
    &default_dispatch_get_game_window,
    &default_dispatch_get_timing_state,
    &default_dispatch_get_direct_sound_state,
    &initialize_session_dialog_layout,
    &default_dispatch_attach_window,
    &default_dispatch_initialize_graphics,
    &default_dispatch_render_items,
    &default_dispatch_refresh_units,
    &default_dispatch_paint_status,
    &default_dispatch_refresh_details,
    &default_dispatch_center_window,
    &default_dispatch_draw_list_item,
    &default_dispatch_draw_owner_item,
    &default_dispatch_set_deadline,
    &default_dispatch_wait_for_timing,
    &default_dispatch_play_sound,
    &default_dispatch_restore_surfaces,
    &default_dispatch_end_dialog,
    &default_dispatch_set_selection,
    &default_dispatch_clear_list,
    &default_dispatch_rebuild_action_table,
    &default_dispatch_reparent_child,
    &default_dispatch_draw_border,
    &default_dispatch_draw_styled_border,
    &default_dispatch_paint_detail_background,
    &default_dispatch_repaint_window};

SessionDialogDispatchDependencies dispatch_dependencies =
    kDefaultDispatchDependencies;

}  // namespace

SessionDetailInvalidationDependencies&
session_detail_invalidation_dependencies() noexcept {
  return invalidate_dependencies;
}

SessionDialogLayoutDependencies&
session_dialog_layout_dependencies() noexcept {
  return layout_dependencies;
}

void reset_session_dialog_layout_dependencies() noexcept {
  layout_dependencies = kDefaultLayoutDependencies;
}

void reset_session_detail_invalidation_dependencies() noexcept {
  invalidate_dependencies = kDefaultInvalidationDependencies;
}

SessionUnitDetailRefreshDependencies&
session_unit_detail_refresh_dependencies() noexcept {
  return refresh_dependencies;
}

void reset_session_unit_detail_refresh_dependencies() noexcept {
  refresh_dependencies = kDefaultRefreshDependencies;
}

SessionDialogDispatchDependencies&
session_dialog_dispatch_dependencies() noexcept {
  return dispatch_dependencies;
}

void reset_session_dialog_dispatch_dependencies() noexcept {
  dispatch_dependencies = kDefaultDispatchDependencies;
}

void __fastcall refresh_session_unit_details(
    void* object, void*) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(object);
  auto& hooks = session_unit_detail_refresh_dependencies();
  const auto window = reinterpret_cast<HWND>(static_cast<std::uintptr_t>(
      load_u32(object, kWindowOffset)));
  const auto selected = bytes[kSelectedIndexOffset];
  if (window == nullptr || selected == 0xffU) return;

  const auto records = reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(load_u32(object, kRecordTableOffset)));
  const auto* const unit = reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(
          load_u32(records, static_cast<std::size_t>(selected) * 4U)));

  auto* const portrait = reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(hooks.container_extent(
          hooks.portrait_holder, 0U, 0U, 4U)));
  const auto portrait_size = hooks.record_width(unit, nullptr);
  (void)hooks.decompress(hooks.unit_resource, portrait_size, portrait);

  hooks.select_surface(0x10U);
  hooks.set_surface_mode(7U);
  hooks.configure_surface(4U, 0x12U, 0U);
  hooks.draw_bitmap(
      0, 0, hooks.read_width(nullptr, nullptr),
      static_cast<std::int32_t>(hooks.read_height(nullptr, nullptr)),
      native_pointer<const std::uint8_t>(static_cast<std::uintptr_t>(
          hooks.container_probe(hooks.portrait_holder))));
  hooks.select_surface(0U);

  (void)hooks.set_text(
      window, 0x473,
      reinterpret_cast<const char*>(
          reinterpret_cast<std::uintptr_t>(hooks.copy_nondigits(
              const_cast<std::uint8_t*>(unit)))));
  const auto class_index = hooks.record_byte_2b(unit);
  (void)hooks.set_text(window, 0x475, hooks.class_names[class_index]);

  (void)hooks.set_integer(window, 0x3F9, hooks.record_byte_2c(unit), 0);
  (void)hooks.set_integer(window, 0x3FA, hooks.selector_0(unit, 1U), 0);
  (void)hooks.set_integer(window, 0x561, hooks.selector_1(unit, 1U), 0);
  (void)hooks.set_integer(window, 0x3F1, hooks.selector_2(unit, 1U), 0);
  (void)hooks.set_integer(window, 0x562, hooks.selector_3(unit, 1U), 0);
  (void)hooks.set_integer(window, 0x563, hooks.selector_4(unit, 1U), 0);

  (void)hooks.set_integer(
      window, 0x3FE, hooks.score_500(unit, nullptr), 0);
  (void)hooks.initialize_block(
      bytes + 0x114U, hooks.score_500(unit, nullptr), 0U, 500U);

  (void)hooks.set_integer(
      window, 0x3F3, hooks.score_250(unit, nullptr), 0);
  (void)hooks.initialize_block(
      bytes + 0x134U, hooks.score_250(unit, nullptr), 0U, 250U);

  const auto level = hooks.record_byte_2d(unit);
  if (level == 0xffU) {
    (void)hooks.set_text(window, 0x3F5, hooks.unavailable_level_text);
    (void)hooks.initialize_block(bytes + 0x154U, 100U, 0U, 100U);
  } else {
    (void)hooks.set_integer(
        window, 0x3F5, hooks.record_byte_2d(unit), 0);
    (void)hooks.initialize_block(
        bytes + 0x154U, hooks.record_byte_2d(unit), 0U, 100U);
  }

  (void)hooks.set_integer(
      window, 0x3EE, hooks.unit_stat_1(unit, nullptr), 0);
  (void)hooks.initialize_block(
      bytes + 0x174U, hooks.unit_stat_1(unit, nullptr), 0U, 400U);

  (void)hooks.set_integer(
      window, 0x3FF, hooks.unit_stat_2(unit, nullptr), 0);
  (void)hooks.initialize_block(
      bytes + 0x194U, hooks.unit_stat_2(unit, nullptr), 0U, 400U);

  (void)hooks.set_integer(
      window, 0x400, hooks.unit_stat_3(unit, nullptr), 0);
  (void)hooks.initialize_block(
      bytes + 0x1B4U, hooks.unit_stat_3(unit, nullptr), 0U, 400U);

  (void)hooks.set_integer(
      window, 0x3F4, hooks.unit_stat_4(unit, nullptr), 0);
  (void)hooks.initialize_block(
      bytes + 0x1D4U, hooks.unit_stat_4(unit, nullptr), 0U, 400U);

  (void)hooks.set_integer(
      window, 0x3EF, hooks.unit_stat_5(unit, nullptr), 0);
  (void)hooks.initialize_block(
      bytes + 0x1F4U, hooks.unit_stat_5(unit, nullptr), 0U, 400U);

  (void)hooks.set_integer(
      window, 0x3F0, hooks.final_score(unit, nullptr), 0);
  hooks.invalidate(object, nullptr);
}

void __fastcall invalidate_session_detail_controls(
    void* object, void*) noexcept {
  const auto window = reinterpret_cast<HWND>(static_cast<std::uintptr_t>(
      load_u32(object, kWindowOffset)));
  auto& hooks = session_detail_invalidation_dependencies();

  constexpr std::array<int, 8> kDetailControls = {
      0x560, 0x564, 0x565, 0x566,
      0x567, 0x568, 0x569, 0x56A};
  for (const auto control : kDetailControls) {
    invalidate_control_rectangle(
        hooks, window,
        static_cast<HWND>(hooks.get_dialog_item(window, control)));
  }
  (void)hooks.update_dialog_window(window);
}

void __cdecl initialize_session_dialog_layout(void* window) noexcept {
  auto& hooks = session_dialog_layout_dependencies();
  const auto dialog = static_cast<HWND>(window);
  const auto first_window = static_cast<HWND>(
      hooks.get_fixed_pointer(kFirstSessionWindowSlot));
  const auto second_window = static_cast<HWND>(
      hooks.get_fixed_pointer(kSecondSessionWindowSlot));
  const auto third_window = static_cast<HWND>(
      hooks.get_fixed_pointer(kThirdSessionWindowSlot));
  const auto primary_width =
      static_cast<std::int32_t>(hooks.get_fixed_u32(kPrimaryWidthSlot));
  const auto primary_height =
      static_cast<std::int32_t>(hooks.get_fixed_u32(kPrimaryHeightSlot));
  const auto secondary_width =
      static_cast<std::int32_t>(hooks.get_fixed_u32(kSecondaryWidthSlot));
  const auto secondary_height =
      static_cast<std::int32_t>(hooks.get_fixed_u32(kSecondaryHeightSlot));

  hooks.show_window(first_window, SW_HIDE);
  RECT dialog_rectangle{};
  hooks.get_client_rectangle(dialog, &dialog_rectangle);
  auto remaining_height = dialog_rectangle.bottom -
      (primary_height + 4 + secondary_height);

  auto* const list_control = hooks.get_dialog_item(dialog, 0x56C);
  RECT list_client_rectangle{};
  hooks.get_client_rectangle(list_control, &list_client_rectangle);
  remaining_height -= list_client_rectangle.top;
  auto* const refreshed_list_control = hooks.get_dialog_item(dialog, 0x56C);
  hooks.get_client_rectangle(refreshed_list_control, &list_client_rectangle);
  remaining_height -= list_client_rectangle.bottom - list_client_rectangle.top;
  if (remaining_height < 0) remaining_height = 0;

  NativeClientRectangle child_rectangle{};
  auto* const primary = hooks.get_dialog_item(dialog, 0x43F);
  (void)hooks.get_parent_rectangle(primary, &child_rectangle);
  const auto center_x = (child_rectangle.right + child_rectangle.left -
                         primary_width - 2) / 2;
  auto center_y = remaining_height / 2;
  hooks.move_window(primary, center_x, center_y,
                    primary_width + 2, primary_height + 2, FALSE);

  hooks.select_surface(7);
  hooks.set_surface_mode(7U);
  hooks.configure_surface(0U, 0x1FU, 0U);
  std::array<std::uint32_t, 0x41> resource{};
  (void)hooks.initialize_resource(resource.data());
  (void)hooks.open_resource(resource.data(), kSelectResource);
  draw_resource_surface(hooks, resource.data(), 3, 0xBB800U,
                        primary_width, primary_height);

  if (hooks.set_parent(first_window, primary) == nullptr) {
    hooks.message_box(
        dialog,
        reinterpret_cast<const char*>(static_cast<std::uintptr_t>(0x0048E4BCU)),
        reinterpret_cast<const char*>(static_cast<std::uintptr_t>(0x0048E4B8U)),
        0);
  }
  hooks.move_window(first_window, 0, 0,
                    primary_width, primary_height, FALSE);

  center_y += primary_height + 2;
  auto* const positioned_list_control = hooks.get_dialog_item(dialog, 0x56C);
  RECT list_rectangle{};
  hooks.get_client_rectangle(positioned_list_control, &list_rectangle);
  hooks.move_window(positioned_list_control, center_x, center_y,
                    list_rectangle.right, list_rectangle.bottom, FALSE);
  center_y += list_rectangle.bottom;

  auto* const secondary = hooks.get_dialog_item(dialog, 0x441);
  RECT secondary_rectangle{};
  hooks.get_client_rectangle(secondary, &secondary_rectangle);
  hooks.move_window(secondary, center_x, center_y,
                    secondary_width + 2, secondary_height + 2, FALSE);

  hooks.select_surface(8);
  hooks.set_surface_mode(7U);
  hooks.configure_surface(0U, 0x1FU, 0U);
  draw_resource_surface(hooks, resource.data(), 4, 0xBB800U,
                        secondary_width, secondary_height);
  hooks.configure_surface(4U, 0x1FU, 0U);

  for (std::uint32_t index = 0; index < 3U; ++index) {
    auto* const output = native_pointer<std::uint8_t>(
        static_cast<std::uintptr_t>(hooks.get_container_extent(
            hooks.get_fixed_address(kSessionResourceHolder),
            index * 0xC80U + 0xBB800U, 0U, 4U)));
    (void)hooks.decode_resource(
        resource.data(), static_cast<std::int32_t>(index), output);
  }

  const auto session = hooks.get_fixed_pointer(kSessionObjectSlot);
  const auto item_count = load_u32(session, 0x10CU);
  const auto selected_count = load_u32(session, 0x110U);
  for (std::uint32_t index = 0; index < item_count; ++index) {
    std::uint32_t output_offset = 0xBB800U;
    if (index >= selected_count) {
      output_offset = index < (item_count * 2U) / 3U
                          ? 0xBC480U : 0xBB800U;
    } else {
      output_offset = 0xBD100U;
    }
    const auto* const pixels = native_pointer<const std::uint8_t>(
        static_cast<std::uintptr_t>(hooks.get_container_extent(
            hooks.get_fixed_address(kSessionResourceHolder),
            output_offset, 0U, 4U)));
    hooks.draw_bitmap(
        static_cast<std::int32_t>((index % 8U) * 0x32U),
        static_cast<std::int32_t>((index >> 3U) * 0x40U + 0x0DU),
        0x32U, 0x32, pixels);
  }

  (void)hooks.close_resource(resource.data());
  if (hooks.set_parent(second_window, secondary) == nullptr) {
    hooks.message_box(
        dialog,
        reinterpret_cast<const char*>(static_cast<std::uintptr_t>(0x0048E4C4U)),
        reinterpret_cast<const char*>(static_cast<std::uintptr_t>(0x0048E4C0U)),
        0);
  }
  hooks.move_window(second_window, 0, 0,
                    secondary_width, secondary_height, FALSE);
  hooks.select_surface(0);
  hooks.show_window(first_window, SW_SHOW);
  hooks.show_window(second_window, SW_SHOW);

  auto* const third_parent = hooks.get_dialog_item(dialog, 0x434);
  (void)hooks.set_parent(third_window, third_parent);
  auto* const third_rectangle_parent = hooks.get_dialog_item(dialog, 0x434);
  (void)hooks.get_parent_rectangle(
      third_rectangle_parent, &child_rectangle);
  const auto third_width =
      static_cast<std::int32_t>(hooks.get_fixed_u32(kThirdWidthSlot));
  const auto third_height =
      static_cast<std::int32_t>(hooks.get_fixed_u32(kThirdHeightSlot));
  const auto third_x = (child_rectangle.left - 2 + child_rectangle.right -
                        third_width) / 2;
  const auto third_y = (child_rectangle.top - 2 + child_rectangle.bottom -
                        third_height) / 2;
  auto* const third_position_parent = hooks.get_dialog_item(dialog, 0x434);
  hooks.set_window_position(third_position_parent, nullptr, third_x, third_y,
                            third_width + 2, third_height + 2, 0x0CU);
  hooks.move_window(third_window, 0, 0,
                    third_width, third_height, FALSE);
  hooks.show_window(third_window, SW_SHOW);
  (void)hooks.release_resource(resource.data());
}

std::intptr_t __stdcall session_dialog_procedure(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  auto& hooks = session_dialog_dispatch_dependencies();

  if (message == WM_INITDIALOG) {
    hooks.initialize_layout(window);
    hooks.attach_window(hooks.get_session_object(), window);
    hooks.initialize_graphics(hooks.get_session_object());
    hooks.render_items(hooks.get_session_object());
    hooks.refresh_units(hooks.get_session_object());
    hooks.paint_status(hooks.get_session_object());
    hooks.refresh_details(hooks.get_session_object());
    hooks.center_window(window, hooks.get_game_window());
    return 0;
  }
  if (message == 0x2BU) {
    hooks.draw_list_item(reinterpret_cast<void*>(lparam), 1, nullptr);
    return 0;
  }
  if (message == 0x135U) {
    hooks.draw_owner_item(
        reinterpret_cast<void*>(wparam), reinterpret_cast<void*>(lparam),
        1, nullptr, nullptr);
    return 0;
  }
  if (message == WM_COMMAND) {
    const auto command = static_cast<unsigned>(wparam) & 0xFFFFU;
    if (command == 1U) {
      hooks.set_deadline(hooks.get_timing_state(), nullptr, 2U);
      hooks.wait_for_timing(nullptr);
      hooks.play_sound(hooks.get_direct_sound_state(), 5U, 1U);
      hooks.restore_surfaces(nullptr);
      (void)hooks.end_dialog(window, 0);
    } else if (command == 2U) {
      const auto session = hooks.get_session_object();
      hooks.set_selection(session, 0xFFU);
      hooks.clear_list(session);
      hooks.restore_surfaces(nullptr);
      (void)hooks.rebuild_action_table();
      (void)hooks.end_dialog(window, 0);
    }
    return 0;
  }
  if (message == 0x30FU) {
    hooks.reparent_child(window);
    return 0;
  }
  if (message == 0x136U) {
    hooks.draw_border(
        reinterpret_cast<void*>(wparam), reinterpret_cast<void*>(lparam),
        1, nullptr);
    return 0;
  }
  if (message == WM_CTLCOLORSTATIC) {
    hooks.draw_styled_border(
        reinterpret_cast<void*>(wparam), reinterpret_cast<void*>(lparam),
        1, nullptr);
    hooks.paint_detail_background(
        hooks.get_session_object(), reinterpret_cast<void*>(wparam),
        reinterpret_cast<void*>(lparam));
    return 0;
  }
  if (message == 0x311U) {
    hooks.repaint_window(window);
  }
  return 0;
}

}  // namespace caocao::native
