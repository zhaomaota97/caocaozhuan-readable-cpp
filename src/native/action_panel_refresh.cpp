#include <caocao/native/action_panel_refresh.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <caocao/native/action_list.hpp>
#include <caocao/native/action_detail_panel.hpp>
#include <caocao/native/action_equipment_panel.hpp>
#include <caocao/native/action_search.hpp>
#include <caocao/native/action_status_text.hpp>
#include <caocao/native/action_summary_panel.hpp>
#include <caocao/native/action_terrain_panel.hpp>
#include <caocao/native/action_unit_panel.hpp>
#include <caocao/native/complete_action_layout.hpp>
#include <caocao/native/dialog_support.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_lookup_tables.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/text_scanning.hpp>

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr char kArmyText[] = "[ \xCE\xD2\xBE\xFC ]";
constexpr char kAllyText[] = "[ \xD3\xD1\xBE\xFC ]";
constexpr char kEnemyText[] = "[ \xB5\xD0\xBE\xFC ]";
constexpr char kEmptyText[] = "";

constexpr std::array<const char*, 53> kClassNames = {
    "\xC8\xBA\xD0\xDB",             "\xD3\xA2\xD0\xDB",
    "\xB0\xD4\xCD\xF5",             "\xC7\xE1\xB2\xBD\xB1\xF8",
    "\xD6\xD8\xB2\xBD\xB1\xF8",     "\xBD\xFC\xCE\xC0\xB1\xF8",
    "\xB9\xAD\xB1\xF8",             "\xE5\xF3\xB1\xF8",
    "\xC1\xAC\xE5\xF3\xB1\xF8",     "\xC7\xE1\xC6\xEF\xB1\xF8",
    "\xD6\xD8\xC6\xEF\xB1\xF8",     "\xC7\xD7\xCE\xC0\xB6\xD3",
    "\xB9\xAD\xC6\xEF\xB1\xF8",     "\xE5\xF3\xC6\xEF\xB1\xF8",
    "\xC1\xAC\xE5\xF3\xC6\xEF\xB1\xF8", "\xC7\xE1\xC5\xDA\xB3\xB5",
    "\xD6\xD8\xC5\xDA\xB3\xB5",     "\xC5\xF9\xF6\xA8\xB3\xB5",
    "\xCE\xE4\xCA\xF5\xBC\xD2",     "\xC8\xAD\xCA\xBF",
    "\xC8\xAD\xCA\xA5",             "\xD4\xF4\xB1\xF8",
    "\xD2\xE5\xD4\xF4",             "\xBA\xC0\xBD\xDC",
    "\xB2\xDF\xCA\xBF",             "\xB2\xCE\xC4\xB1",
    "\xBE\xFC\xCA\xA6",             "\xB7\xE7\xCB\xAE\xCA\xBF",
    "\xB7\xBD\xCA\xF5\xCA\xBF",     "\xCF\xC9\xCA\xF5\xCA\xBF",
    "\xB5\xC0\xCA\xBF",             "\xBB\xC3\xCA\xF5\xCA\xBF",
    "\xD1\xFD\xCA\xF5\xCA\xBF",     "\xC6\xEF\xC2\xED\xB2\xDF\xCA\xBF",
    "\xC6\xEF\xC2\xED\xB2\xCE\xC4\xB1", "\xC6\xEF\xC2\xED\xBE\xFC\xCA\xA6",
    "\xCE\xE8\xC4\xEF",             "\xCE\xE8\xBC\xA7",
    "\xCE\xD7\xC5\xAE",             "\xCE\xF7\xC1\xB9\xC6\xEF\xB1\xF8",
    "\xBB\xC6\xBD\xED\xBE\xFC",     "\xBA\xA3\xB5\xC1",
    "\xD1\xB1\xD0\xDC\xCA\xA6",     "\xD1\xB1\xBB\xA2\xCA\xA6",
    "\xB6\xBC\xB6\xBD",             "\xD6\xE4\xCA\xF5\xCA\xBF",
    "\xCF\xC9\xC8\xCB",             "\xEA\xA2\xD6\xD8\xB6\xD3",
    "\xC1\xB8\xB2\xDD\xB6\xD3",     "\xC4\xBE\xC8\xCB",
    "\xCD\xC1\xC5\xBC",             "\xBB\xCA\xB5\xDB",
    "\xB0\xD9\xD0\xD5",
};

constexpr std::uint32_t kHeaderTextAddress = 0x004B7540U;
constexpr std::uint32_t kUnknownTeamAddress = 0x004B7544U;
constexpr std::uint32_t kActionWidthAddress = 0x004867F8U;
constexpr std::uint32_t kActionHeightAddress = 0x004867FCU;
constexpr std::uint32_t kSummaryHandleAddress = 0x004B6BA8U;
constexpr std::uint32_t kDetailHandleAddress = 0x004B6BACU;
constexpr std::uint32_t kEquipmentHandleAddress = 0x004B6BB0U;
constexpr std::uint32_t kUnitHandleAddress = 0x004B6BB4U;
constexpr std::uint32_t kTerrainHandleAddress = 0x004B6BB8U;

void* __stdcall default_get_dlg_item(
    void* dialog, std::int32_t id) noexcept {
  return static_cast<void*>(::GetDlgItem(static_cast<HWND>(dialog), id));
}

std::int32_t __stdcall default_enable_window(
    void* control, std::int32_t enabled) noexcept {
  return ::EnableWindow(static_cast<HWND>(control), enabled);
}

std::int32_t __stdcall default_show_window(
    void* control, std::int32_t command) noexcept {
  return ::ShowWindow(static_cast<HWND>(control), command);
}

std::int32_t __stdcall default_set_window_text(
    void* control, const char* text) noexcept {
  return ::SetWindowTextA(static_cast<HWND>(control), text);
}

std::int32_t __stdcall default_set_dlg_item_text(
    void* dialog, std::int32_t id, const char* text) noexcept {
  return ::SetDlgItemTextA(static_cast<HWND>(dialog), id, text);
}

std::uint32_t __stdcall default_set_dlg_item_int(
    void* dialog, std::int32_t id, std::uint32_t value,
    std::int32_t signed_value) noexcept {
  return ::SetDlgItemInt(static_cast<HWND>(dialog), id, value,
                         signed_value);
}

const char* __cdecl default_constant_text(
    std::uint32_t native_address) noexcept {
  (void)native_address;
  return kEmptyText;
}

const char* __cdecl default_class_name(
    std::uint32_t class_index) noexcept {
  return class_index < kClassNames.size() ? kClassNames[class_index]
                                          : kEmptyText;
}

void* __cdecl default_window_handle(std::uint32_t native_address) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      *reinterpret_cast<const volatile std::uint32_t*>(native_address)));
}

std::uint32_t __cdecl default_global_value(
    std::uint32_t native_address) noexcept {
  return *reinterpret_cast<const volatile std::uint32_t*>(native_address);
}

const std::uint8_t* __cdecl default_container_probe() noexcept {
  return reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(container_extent_pointer_47fa40(
          reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004A1110U)),
          0U, 0U, 4U)));
}

std::int32_t __fastcall default_dialog_width(
    const void* action_record, void*) noexcept {
  return dialog_record_width_4075a7(action_record, nullptr);
}

std::uint32_t __cdecl default_decode(
    std::int32_t width, const std::uint8_t* source) noexcept {
  return decompress_lzss_resource_41fc89(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004AC538U)),
      width, const_cast<std::uint8_t*>(source));
}

void __cdecl default_complete_layout() noexcept {
  complete_action_layout_460863();
}
void __fastcall default_refresh_summary(
    void* action_record, void*, void* dialog) noexcept {
  refresh_action_summary_panel_476987(action_record, nullptr, dialog);
}
void __fastcall default_refresh_detail(
    void* action_record, void*, void* dialog) noexcept {
  refresh_action_detail_panel_476eab(action_record, nullptr, dialog);
}
void __fastcall default_refresh_equipment(
    void*, void*, void* dialog) noexcept {
  refresh_action_equipment_panel_478615(dialog);
}
void __fastcall default_refresh_unit(
    void* action_record, void* unused_edx, void* dialog) noexcept {
  refresh_action_unit_panel_4783c1(action_record, unused_edx, dialog);
}
void __fastcall default_refresh_terrain(
    void* action_record, void* unused_edx, void* dialog) noexcept {
  refresh_action_terrain_panel_477b62(action_record, unused_edx, dialog);
}

std::uint32_t __fastcall default_global_level(
    const void* object, void*) noexcept {
  return read_available_action_value(object);
}

std::uint8_t __fastcall default_find_unit(
    const std::uint16_t* action_identifier, void*) noexcept {
  return find_unit_by_record_identity_477adc(action_identifier, nullptr);
}

constexpr ActionPanelRefreshDependencies kDefaultDependencies = {
    &default_get_dlg_item,
    &default_enable_window,
    &default_show_window,
    &default_set_window_text,
    &default_set_dlg_item_text,
    &default_set_dlg_item_int,
    &default_find_unit,
    &copy_nondigits_407757,
    &default_constant_text,
    &default_class_name,
    &default_window_handle,
    &default_global_value,
    &set_action_status_text_478a0f,
    &default_container_probe,
    &default_dialog_width,
    &default_decode,
    &select_surface_draw_base_47cae3,
    &set_selected_surface_mode_47d1ca,
    &configure_selected_primary_surface_47d1f1,
    &draw_surface_bitmap_47e09b,
    &default_complete_layout,
    &default_refresh_summary,
    &default_refresh_detail,
    &default_refresh_equipment,
    &default_refresh_unit,
    &default_refresh_terrain,
    &default_global_level,
};

ActionPanelRefreshDependencies dependencies = kDefaultDependencies;

void* control(ActionPanelRefreshDependencies& hooks, void* dialog,
              std::int32_t id) noexcept {
  return hooks.get_dlg_item(dialog, id);
}

void show_control(ActionPanelRefreshDependencies& hooks, void* dialog,
                  std::int32_t id, std::int32_t command) noexcept {
  (void)hooks.show_window(control(hooks, dialog, id), command);
}

}  // namespace

ActionPanelRefreshDependencies&
action_panel_refresh_dependencies() noexcept {
  return dependencies;
}

void reset_action_panel_refresh_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall refresh_action_panel_478688(
    void* action_record, void*, void* dialog) noexcept {
  auto& hooks = action_panel_refresh_dependencies();
  const auto selected = selected_action_list_index_4b7504();

  (void)hooks.enable_window(control(hooks, dialog, 0x403),
                            selected == 0U ? 0 : 1);
  const auto next_index = signed_saturating_sum_47fa89(selected, 1U, 0x200U);
  (void)hooks.enable_window(
      control(hooks, dialog, 0x404),
      action_identity_table_word_at_index(next_index) < 0x200U ? 1 : 0);

  const auto unit_index = hooks.find_unit(
      static_cast<const std::uint16_t*>(action_record), nullptr);
  (void)hooks.set_window_text(
      control(hooks, dialog, 0x3EB),
      hooks.constant_text(kHeaderTextAddress));
  (void)hooks.set_window_text(
      control(hooks, dialog, 0x3EA),
      reinterpret_cast<const char*>(hooks.copy_nondigits(action_record)));

  if (unit_index == 0xFFU) {
    show_control(hooks, dialog, 0x3F7, 0);
  } else {
    auto* const unit_record = differential_unit_record_4b2c50(unit_index);
    const auto team = byte_if_at_most_three_43fc1a(unit_record);
    const char* team_text = hooks.constant_text(kUnknownTeamAddress);
    if (team == 0U) team_text = kArmyText;
    if (team == 1U) team_text = kAllyText;
    if (team == 2U || team == 3U) team_text = kEnemyText;
    (void)hooks.set_dlg_item_text(dialog, 0x3F7, team_text);
    show_control(hooks, dialog, 0x3F7, 5);
  }

  const auto class_index =
      static_cast<const std::uint8_t*>(action_record)[0x2B];
  (void)hooks.set_window_text(control(hooks, dialog, 0x3F8),
                              hooks.class_name(class_index));
  std::array<char, 100> level_text{};
  (void)hooks.set_window_text(
      control(hooks, dialog, 0x3F9),
      reinterpret_cast<const char*>(format_signed_radix_4758d0(
          static_cast<const std::uint8_t*>(action_record)[0x2C],
          reinterpret_cast<std::uint8_t*>(level_text.data()), 10U)));

  const auto action_unit = hooks.find_unit(
      static_cast<const std::uint16_t*>(action_record), nullptr);
  hooks.set_status_text(control(hooks, dialog, 0x5A3), action_unit);

  const auto* const source = hooks.container_probe();
  const auto width = hooks.dialog_width(action_record, nullptr);
  (void)hooks.decode(width, source);
  hooks.select_surface(1);
  hooks.set_surface_mode(7U);
  hooks.configure_surface(4U, 0x12U, 0U);
  const auto* const decoded_source = hooks.container_probe();
  hooks.draw_bitmap(
      0, 0, hooks.global_value(kActionWidthAddress),
      static_cast<std::int32_t>(hooks.global_value(kActionHeightAddress)),
      decoded_source);
  hooks.select_surface(0);
  hooks.complete_layout();
  hooks.refresh_action_summary(
      action_record, nullptr, hooks.window_handle(kSummaryHandleAddress));
  hooks.refresh_detail_panel(
      action_record, nullptr, hooks.window_handle(kDetailHandleAddress));
  hooks.refresh_equipment_panel(
      action_record, nullptr, hooks.window_handle(kEquipmentHandleAddress));
  hooks.refresh_unit_panel(
      action_record, nullptr, hooks.window_handle(kUnitHandleAddress));
  hooks.refresh_terrain_panel(
      action_record, nullptr, hooks.window_handle(kTerrainHandleAddress));

  if (record_word_mask_0fff(
          static_cast<const std::uint8_t*>(action_record)) == 0U) {
    show_control(hooks, dialog, 0x52B, 5);
    show_control(hooks, dialog, 0x432, 5);
    (void)hooks.set_dlg_item_int(
        dialog, 0x432,
        hooks.global_level(global_state_4b0770(), nullptr), 0);
  } else {
    show_control(hooks, dialog, 0x52B, 0);
    show_control(hooks, dialog, 0x432, 0);
  }
}

}  // namespace caocao::native
