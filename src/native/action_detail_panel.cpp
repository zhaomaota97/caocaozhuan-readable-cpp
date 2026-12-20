#include <caocao/native/action_detail_panel.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <caocao/native/action_records.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <cstdio>

namespace caocao::native {
namespace {

constexpr std::int32_t kDetailPresenceControl = 0x56F;
constexpr std::uint32_t kConditionEntryBase = 0x004A1140U;
constexpr std::uint32_t kConditionEntryStride = 0x19U;

constexpr std::array<const char*, 3> kEntryFormats = {
    "\xCE\xE4\xC6\xF7\xA1\xC3 %s",
    "\xBB\xA4\xBE\xDF\xA1\xC3 %s",
    "\xB8\xA8\xD6\xFA\xA1\xC3 %s",
};
constexpr std::array<const char*, 3> kMissingEntries = {
    "\xCE\xDE", "\xCE\xDE", "\xCE\xDE"};
constexpr std::array<std::int32_t, 3> kEntryControls = {0x56F, 0x572, 0x575};
constexpr std::array<std::int32_t, 2> kValueControls = {0x570, 0x573};
constexpr std::array<std::array<std::int32_t, 2>, 2> kExtraControls = {{
    {0x58A, 0x58B},
    {0x58C, 0x58D},
}};
constexpr std::array<std::int32_t, 2> kValueGauges = {0x58E, 0x58F};
constexpr std::array<std::int32_t, 3> kDescriptionControls = {
    0x579, 0x578, 0x57A};
constexpr std::array<const char*, 3> kMissingDescriptions = {"", "", ""};
constexpr std::array<std::uintptr_t, 3> kColorObjects = {
    0x004B6CD8U, 0x004B6A78U, 0x004B74F0U};

void* __stdcall default_get_dlg_item(
    void* dialog, std::int32_t id) noexcept {
  return static_cast<void*>(::GetDlgItem(static_cast<HWND>(dialog), id));
}

std::int32_t __stdcall default_show_window(
    void* control, std::int32_t command) noexcept {
  return ::ShowWindow(static_cast<HWND>(control), command);
}

std::int32_t __stdcall default_set_window_text(
    void* control, const char* text) noexcept {
  return ::SetWindowTextA(static_cast<HWND>(control), text);
}

std::uint32_t __stdcall default_set_dlg_item_text(
    void* dialog, std::int32_t id, const char* text) noexcept {
  return ::SetDlgItemTextA(static_cast<HWND>(dialog), id, text);
}

std::uint32_t __stdcall default_set_dlg_item_int(
    void* dialog, std::int32_t id, std::uint32_t value,
    std::int32_t signed_value) noexcept {
  return ::SetDlgItemInt(static_cast<HWND>(dialog), id, value, signed_value);
}

std::int32_t __stdcall default_redraw_window(
    void* window, const void* update_rect, void* update_region,
    std::uint32_t flags) noexcept {
  return ::RedrawWindow(
      static_cast<HWND>(window), static_cast<const RECT*>(update_rect),
      static_cast<HRGN>(update_region), flags);
}

std::uint8_t __fastcall default_record_unit(
    const void* action_record, void*, std::uint32_t index) noexcept {
  return record_triple_2e(
      static_cast<const std::uint8_t*>(action_record), index);
}

std::uint8_t __fastcall default_record_value(
    const void* action_record, void*, std::uint32_t index) noexcept {
  return record_triple_2f(
      static_cast<const std::uint8_t*>(action_record), index);
}

void* __fastcall default_resolve_entry(
    const void* entry, void*) noexcept {
  return const_cast<void*>(static_cast<const void*>(
      pointer_self_45f710(entry) == 0U ? nullptr : entry));
}

void __cdecl default_format_entry_text(
    char* output, const char* format, const void* entry) noexcept {
  std::snprintf(output, 256, format,
                static_cast<const char*>(entry));
}

void __fastcall default_format_unit_text(
    void* context, void*, char* output, std::uint32_t unit_index,
    std::uint32_t value) noexcept {
  (void)context;
  if (unit_index == 0xFFU) {
    output[0] = '\0';
    return;
  }
  const auto condition_class = action_condition_class_40681a(unit_index);
  static constexpr std::array<const char*, 3> labels = {
      "\xB9\xA5\xBB\xF7\xC1\xA6",
      "\xB7\xC0\xD3\xF9\xC1\xA6",
      "\xBE\xAB\xC9\xF1\xC1\xA6",
  };
  if (condition_class >= labels.size()) {
    output[0] = '\0';
    return;
  }
  auto* const entry = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(kConditionEntryBase +
                                  unit_index * kConditionEntryStride));
  const auto scaled = scaled_state_value_40c674(
      entry, nullptr, value & 0xFFU);
  std::snprintf(output, 32, "%s +%u", labels[condition_class],
                static_cast<unsigned int>(scaled));
}

std::uint8_t __fastcall default_color_field(
    const void* entry, void*) noexcept {
  return field_u8_472c70(entry);
}

void __fastcall default_set_color(
    void* color_object, void*, std::uint32_t value) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(color_object);
  *reinterpret_cast<std::uint32_t*>(bytes + 0x10) = value;
  std::uint32_t enabled = 0;
  std::memcpy(&enabled, bytes + 0x0C, sizeof(enabled));
  if (enabled == 0U) return;
  auto* const window = *reinterpret_cast<HWND*>(bytes + 0x08);
  if (!::IsWindowVisible(window)) return;
  (void)::InvalidateRect(window, nullptr, TRUE);
  (void)::UpdateWindow(window);
}

constexpr ActionDetailPanelDependencies kDefaultDependencies = {
    &default_get_dlg_item,
    &default_show_window,
    &default_set_window_text,
    &default_set_dlg_item_text,
    &default_set_dlg_item_int,
    &default_redraw_window,
    &default_record_unit,
    &default_record_value,
    &default_resolve_entry,
    &default_format_entry_text,
    &default_format_unit_text,
    &default_color_field,
    &default_set_color,
};

ActionDetailPanelDependencies dependencies = kDefaultDependencies;

void set_entry_name(ActionDetailPanelDependencies& hooks, void* dialog,
                    std::uint32_t row, const void* entry) noexcept {
  std::array<char, 256> text{};
  hooks.format_entry_text(text.data(), kEntryFormats[row], entry);
  (void)hooks.set_window_text(
      hooks.get_dlg_item(dialog, kEntryControls[row]), text.data());
}

void set_missing_row(ActionDetailPanelDependencies& hooks, void* dialog,
                     std::uint32_t row) noexcept {
  const void* const fallback = kMissingEntries[row];
  set_entry_name(hooks, dialog, row, fallback);
  if (row < kValueControls.size()) {
    (void)hooks.set_dlg_item_text(dialog, kValueControls[row], "");
    (void)hooks.set_dlg_item_text(dialog, kExtraControls[row][0], "");
    (void)hooks.set_dlg_item_text(dialog, kExtraControls[row][1], "");
    (void)hooks.show_window(
        hooks.get_dlg_item(dialog, kValueGauges[row]), 0);
  }
  (void)hooks.set_dlg_item_text(dialog, kDescriptionControls[row],
                                kMissingDescriptions[row]);
  hooks.set_color(reinterpret_cast<void*>(kColorObjects[row]), nullptr, 0x68U);
}

void set_present_row(ActionDetailPanelDependencies& hooks, void* dialog,
                     void* action_record, std::uint32_t row) noexcept {
  const auto entry_unit = hooks.record_unit(action_record, nullptr, row);
  const auto* const raw_entry = reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(kConditionEntryBase +
                                  entry_unit * kConditionEntryStride));
  auto* const entry = hooks.resolve_entry(raw_entry, nullptr);
  set_entry_name(hooks, dialog, row, entry);

  const auto value = hooks.record_value(action_record, nullptr, row);
  if (row < kValueControls.size()) {
    (void)hooks.set_dlg_item_int(dialog, kValueControls[row], value, 0);
    hooks.redraw_window(
        hooks.get_dlg_item(dialog, kValueGauges[row]), nullptr, nullptr, 1U);
    (void)hooks.show_window(
        hooks.get_dlg_item(dialog, kValueGauges[row]), 5);
  }

  std::array<char, 32> text{};
  const auto format_value = row < kValueControls.size()
                                ? hooks.record_value(action_record, nullptr,
                                                     row)
                                : value;
  const auto format_unit = hooks.record_unit(action_record, nullptr, row);
  hooks.format_unit_text(action_record, nullptr, text.data(), format_unit,
                         format_value);
  (void)hooks.set_dlg_item_text(
      dialog, kDescriptionControls[row], text.data());
  const auto color_unit = hooks.record_unit(action_record, nullptr, row);
  const auto* const color_entry = reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(kConditionEntryBase +
                                  color_unit * kConditionEntryStride));
  hooks.set_color(reinterpret_cast<void*>(kColorObjects[row]), nullptr,
                  hooks.color_field(color_entry, nullptr));
}

}  // namespace

ActionDetailPanelDependencies& action_detail_panel_dependencies() noexcept {
  return dependencies;
}

void reset_action_detail_panel_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall refresh_action_detail_panel_476eab(
    void* action_record, void*, void* dialog) noexcept {
  auto& hooks = action_detail_panel_dependencies();
  if (hooks.get_dlg_item(dialog, kDetailPresenceControl) == nullptr) return;

  for (std::uint32_t row = 0; row < 3U; ++row) {
    const auto unit_index = hooks.record_unit(action_record, nullptr, row);
    if (unit_index == 0xFFU) {
      set_missing_row(hooks, dialog, row);
    } else {
      set_present_row(hooks, dialog, action_record, row);
    }
  }
}

}  // namespace caocao::native
