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
#include <caocao/native/mouse_input.hpp>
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
constexpr std::size_t kSelectedIndexOffset = 0x02U;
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
    void* resource, std::int32_t index, std::uint32_t output_offset,
    std::int32_t width, std::int32_t height) noexcept {
  auto* const holder = native_pointer<void>(kSessionResourceHolder);
  auto* const output = native_pointer<std::uint8_t>(
      static_cast<std::uintptr_t>(container_extent_pointer(
          holder, output_offset, 0U, 4U)));
  (void)decompress_lzss_resource(resource, index, output);
  draw_surface_bitmap(
      0, 0, static_cast<std::uint32_t>(width), height, output);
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

}  // namespace

SessionDetailInvalidationDependencies&
session_detail_invalidation_dependencies() noexcept {
  return invalidate_dependencies;
}

void reset_session_detail_invalidation_dependencies() noexcept {
  invalidate_dependencies = kDefaultInvalidationDependencies;
}

void __fastcall refresh_session_unit_details(
    void* object, void*) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(object);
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
      static_cast<std::uintptr_t>(container_extent_pointer(
          native_pointer<void>(kSessionPortraitHolder), 0U, 0U, 4U)));
  const auto portrait_size = dialog_record_width(unit, nullptr);
  (void)decompress_lzss_resource(
      native_pointer<void>(kSessionUnitResource), portrait_size, portrait);

  select_surface_draw_base(0x10);
  set_selected_surface_mode(7U);
  configure_selected_primary_surface(4U, 0x12U, 0U);
  draw_surface_bitmap(
      0, 0,
      *reinterpret_cast<const std::uint32_t*>(
          static_cast<std::uintptr_t>(0x004868E8U)),
      static_cast<std::int32_t>(*reinterpret_cast<const std::uint32_t*>(
          static_cast<std::uintptr_t>(0x004868ECU))),
      native_pointer<const std::uint8_t>(static_cast<std::uintptr_t>(
          container_initial_probe(
              native_pointer<void>(kSessionPortraitHolder)))));
  select_surface_draw_base(0);

  set_detail_text(
      window, 0x473,
      reinterpret_cast<const char*>(
          reinterpret_cast<std::uintptr_t>(copy_nondigits(
              const_cast<std::uint8_t*>(unit)))));
  const auto class_index = record_byte_2b(unit);
  set_detail_text(
      window, 0x475,
      native_pointer<const char*>(kClassNameTable)[class_index]);

  set_detail_integer(window, 0x3F9, record_byte_2c(unit));
  set_detail_integer(window, 0x3FA, query_doubled_selector_0(unit, 1U));
  set_detail_integer(window, 0x561, query_doubled_selector_2(unit, 1U));
  set_detail_integer(window, 0x3F1, query_doubled_selector_1(unit, 1U));
  set_detail_integer(window, 0x562, query_doubled_selector_3(unit, 1U));
  set_detail_integer(window, 0x563, query_doubled_selector_4(unit, 1U));

  const auto attack = action_score_limit_500(unit, nullptr);
  set_detail_integer(window, 0x3FE, attack);
  (void)initialize_three_default_configure_block(
      bytes + 0x45U, action_score_limit_500(unit, nullptr), 0U, 500U);

  const auto defense = action_score_limit_250(unit, nullptr);
  set_detail_integer(window, 0x3F3, defense);
  (void)initialize_three_default_configure_block(
      bytes + 0x4DU, action_score_limit_250(unit, nullptr), 0U, 250U);

  const auto level = record_byte_2d(unit);
  if (level == 0xffU) {
    set_detail_text(
        window, 0x3F5,
        reinterpret_cast<const char*>(kUnavailableLevelText));
    (void)initialize_three_default_configure_block(
        bytes + 0x55U, 100U, 0U, 100U);
  } else {
    set_detail_integer(window, 0x3F5, record_byte_2d(unit));
    (void)initialize_three_default_configure_block(
        bytes + 0x55U, record_byte_2d(unit), 0U, 100U);
  }

  const auto morale = unit_stat_default_unit_stat_slot_1(unit, nullptr);
  set_detail_integer(window, 0x3EE, morale);
  (void)initialize_three_default_configure_block(
      bytes + 0x5DU,
      unit_stat_default_unit_stat_slot_1(unit, nullptr), 0U, 400U);

  const auto training = unit_stat_default_unit_stat_2(unit, nullptr);
  set_detail_integer(window, 0x3FF, training);
  (void)initialize_three_default_configure_block(
      bytes + 0x65U,
      unit_stat_default_unit_stat_2(unit, nullptr), 0U, 400U);

  const auto unit_stat_2 = unit_stat_default_unit_stat_slot_2(unit, nullptr);
  set_detail_integer(window, 0x400, unit_stat_2);
  (void)initialize_three_default_configure_block(
      bytes + 0x6DU,
      unit_stat_default_unit_stat_slot_2(unit, nullptr), 0U, 400U);

  const auto unit_stat_3 = unit_stat_default_unit_stat_3(unit, nullptr);
  set_detail_integer(window, 0x3F4, unit_stat_3);
  (void)initialize_three_default_configure_block(
      bytes + 0x75U,
      unit_stat_default_unit_stat_3(unit, nullptr), 0U, 400U);

  const auto unit_stat_4 = unit_stat_default_unit_stat_4(unit, nullptr);
  set_detail_integer(window, 0x3EF, unit_stat_4);
  (void)initialize_three_default_configure_block(
      bytes + 0x7DU,
      unit_stat_default_unit_stat_4(unit, nullptr), 0U, 400U);

  set_detail_integer(
      window, 0x3F0,
      action_record_score_default_stat_49f(unit, nullptr));
  invalidate_session_detail_controls(object, nullptr);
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
  const auto dialog = static_cast<HWND>(window);
  const auto first_window = static_cast<HWND>(fixed_pointer(kFirstSessionWindowSlot));
  const auto second_window = static_cast<HWND>(fixed_pointer(kSecondSessionWindowSlot));
  const auto third_window = static_cast<HWND>(fixed_pointer(kThirdSessionWindowSlot));
  const auto primary_width =
      static_cast<std::int32_t>(load_fixed_u32(kPrimaryWidthSlot));
  const auto primary_height =
      static_cast<std::int32_t>(load_fixed_u32(kPrimaryHeightSlot));
  const auto secondary_width =
      static_cast<std::int32_t>(load_fixed_u32(kSecondaryWidthSlot));
  const auto secondary_height =
      static_cast<std::int32_t>(load_fixed_u32(kSecondaryHeightSlot));

  ::ShowWindow(first_window, SW_HIDE);
  RECT dialog_rectangle{};
  ::GetClientRect(dialog, &dialog_rectangle);
  auto remaining_height = dialog_rectangle.bottom -
      (primary_height + 4 + secondary_height);

  auto* const list_control = ::GetDlgItem(dialog, 0x56C);
  RECT list_client_rectangle{};
  ::GetClientRect(list_control, &list_client_rectangle);
  remaining_height -= list_client_rectangle.top;
  ::GetClientRect(list_control, &list_client_rectangle);
  remaining_height -= list_client_rectangle.bottom - list_client_rectangle.top;
  if (remaining_height < 0) remaining_height = 0;

  NativeClientRectangle child_rectangle{};
  auto* const primary = ::GetDlgItem(dialog, 0x43F);
  (void)get_client_rectangle_in_parent(primary, &child_rectangle);
  const auto center_x = (child_rectangle.right + child_rectangle.left -
                         primary_width - 2) / 2;
  auto center_y = remaining_height / 2;
  ::MoveWindow(primary, center_x, center_y,
               primary_width + 2, primary_height + 2, FALSE);

  select_surface_draw_base(7);
  set_selected_surface_mode(7U);
  configure_selected_primary_surface(0U, 0x1FU, 0U);
  std::array<std::uint32_t, 0x41> resource{};
  (void)clear_first_u32_and_return(resource.data());
  (void)read_lzss_resource(resource.data(), kSelectResource);
  draw_resource_surface(resource.data(), 3, 0xBB800U,
                        primary_width, primary_height);

  if (::SetParent(first_window, primary) == nullptr) {
    ::MessageBoxA(
        dialog,
        reinterpret_cast<const char*>(static_cast<std::uintptr_t>(0x0048E4BCU)),
        reinterpret_cast<const char*>(static_cast<std::uintptr_t>(0x0048E4B8U)),
        0);
  }
  ::MoveWindow(first_window, 0, 0,
               primary_width, primary_height, FALSE);

  center_y += primary_height + 2;
  RECT list_rectangle{};
  ::GetClientRect(list_control, &list_rectangle);
  ::MoveWindow(list_control, center_x, center_y,
               list_rectangle.right, list_rectangle.bottom, FALSE);
  center_y += list_rectangle.bottom;

  auto* const secondary = ::GetDlgItem(dialog, 0x441);
  ::MoveWindow(secondary, center_x, center_y,
               secondary_width + 2, secondary_height + 2, FALSE);

  select_surface_draw_base(8);
  set_selected_surface_mode(7U);
  configure_selected_primary_surface(0U, 0x1FU, 0U);
  draw_resource_surface(resource.data(), 4, 0xBB800U,
                        secondary_width, secondary_height);

  select_surface_draw_base(4);
  for (std::uint32_t index = 0; index < 3U; ++index) {
    auto* const output = native_pointer<std::uint8_t>(
        static_cast<std::uintptr_t>(container_extent_pointer(
            native_pointer<void>(kSessionResourceHolder),
            index * 0xC80U + 0xBB800U, 0U, 4U)));
    (void)decompress_lzss_resource(
        resource.data(), static_cast<std::int32_t>(index), output);
  }

  const auto session = fixed_pointer(kSessionObjectSlot);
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
        static_cast<std::uintptr_t>(container_extent_pointer(
            native_pointer<void>(kSessionResourceHolder),
            output_offset, 0U, 4U)));
    draw_surface_bitmap(
        static_cast<std::int32_t>((index % 8U) * 0x32U),
        static_cast<std::int32_t>((index >> 3U) * 0x40U + 0x0DU),
        0x32U, 0x32, pixels);
  }

  (void)close_owned_handle(resource.data());
  if (::SetParent(second_window, secondary) == nullptr) {
    ::MessageBoxA(
        dialog,
        reinterpret_cast<const char*>(static_cast<std::uintptr_t>(0x0048E4C4U)),
        reinterpret_cast<const char*>(static_cast<std::uintptr_t>(0x0048E4C0U)),
        0);
  }
  ::MoveWindow(second_window, 0, 0,
               secondary_width, secondary_height, FALSE);
  select_surface_draw_base(0);
  ::ShowWindow(first_window, SW_SHOW);
  ::ShowWindow(second_window, SW_SHOW);

  auto* const third_parent = ::GetDlgItem(dialog, 0x434);
  (void)::SetParent(third_window, third_parent);
  (void)get_client_rectangle_in_parent(third_parent, &child_rectangle);
  const auto third_width =
      static_cast<std::int32_t>(load_fixed_u32(kThirdWidthSlot));
  const auto third_height =
      static_cast<std::int32_t>(load_fixed_u32(kThirdHeightSlot));
  const auto third_x = (child_rectangle.left - 2 + child_rectangle.right -
                        third_width) / 2;
  const auto third_y = (child_rectangle.top - 2 + child_rectangle.bottom -
                        third_height) / 2;
  ::SetWindowPos(third_parent, nullptr, third_x, third_y,
                 third_width + 2, third_height + 2,
                 SWP_NOZORDER | SWP_NOACTIVATE);
  ::MoveWindow(third_window, 0, 0, third_width, third_height, FALSE);
  ::ShowWindow(third_window, SW_SHOW);
  (void)release_owned_handle(resource.data());
}

std::intptr_t __stdcall session_dialog_procedure(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  const auto dialog = static_cast<HWND>(window);
  auto* const session = fixed_pointer(kSessionObjectSlot);

  if (message == WM_INITDIALOG) {
    initialize_session_dialog_layout(window);
    attach_session_dialog_window(session, window);
    initialize_session_dialog_graphics(session);
    render_session_items(session);
    refresh_session_units(session);
    paint_session_status_panel(session);
    refresh_session_unit_details(session, nullptr);
    center_action_window(window, fixed_pointer(kGameWindowSlot));
    return 0;
  }
  if (message == 0x2BU) {
    draw_window_list_item_default(
        reinterpret_cast<void*>(lparam), 1, nullptr);
    return 0;
  }
  if (message == 0x135U) {
    draw_window_owner_draw_default(
        reinterpret_cast<void*>(wparam), reinterpret_cast<void*>(lparam),
        1, nullptr, nullptr);
    return 0;
  }
  if (message == WM_COMMAND) {
    const auto command = static_cast<unsigned>(wparam) & 0xFFFFU;
    if (command == 1U) {
      set_timing_deadline_default_set_deadline(
          reinterpret_cast<void*>(kTimingState), nullptr, 2U);
      wait_for_timing();
      wait_for_cursor_interaction_end();
      play_sound_reset(
          reinterpret_cast<DirectSoundState*>(
              static_cast<std::uintptr_t>(kDirectSoundState)),
          5, 1);
      restore_session_dialog_surfaces();
      ::EndDialog(dialog, 0);
    } else if (command == 2U) {
      set_session_selection(session, 0xFFU);
      clear_list_state(session);
      restore_session_dialog_surfaces();
      (void)rebuild_action_table();
      ::EndDialog(dialog, 0);
    }
    return 0;
  }
  if (message == 0x30FU) {
    reparent_child_window(window);
    return 0;
  }
  if (message == WM_CTLCOLOREDIT) {
    draw_window_border_default(
        reinterpret_cast<void*>(wparam), reinterpret_cast<void*>(lparam),
        1, nullptr);
    return 0;
  }
  if (message == WM_CTLCOLORBTN) {
    draw_window_border_default(
        reinterpret_cast<void*>(wparam), reinterpret_cast<void*>(lparam),
        1, nullptr);
    return 0;
  }
  if (message == WM_CTLCOLORSTATIC) {
    draw_window_styled_border_default(
        reinterpret_cast<void*>(wparam), reinterpret_cast<void*>(lparam),
        1, nullptr);
    paint_session_detail_background(
        session, nullptr, reinterpret_cast<void*>(wparam),
        reinterpret_cast<void*>(lparam));
    return 0;
  }
  if (message == 0x311U) {
    repaint_window_default_refresh_window(window);
  }
  return 0;
}

}  // namespace caocao::native
