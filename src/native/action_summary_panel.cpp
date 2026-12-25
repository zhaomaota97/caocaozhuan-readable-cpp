#include <caocao/native/action_summary_panel.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <caocao/native/action_record_operations.hpp>
#include <caocao/native/action_search.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <array>
#include <cstdint>
#include <cstdio>

namespace caocao::native {
namespace {

constexpr std::int32_t kSummaryPresenceControl = 0x566;
constexpr std::int32_t kSummaryValueControl = 0x3F0;
constexpr std::array<std::int32_t, 5> kSummaryControls = {
    0x566, 0x567, 0x568, 0x569, 0x56A};
constexpr std::uintptr_t kNativeSummaryMode = 0x0048E9A8U;

std::uint32_t summary_mode = 0U;

std::uint32_t& summary_mode_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(kNativeSummaryMode);
  }
  return summary_mode;
}

void* __stdcall default_get_dlg_item(
    void* dialog, std::int32_t id) noexcept {
  return static_cast<void*>(::GetDlgItem(static_cast<HWND>(dialog), id));
}

std::uint32_t __stdcall default_set_dlg_item_int(
    void* dialog, std::int32_t id, std::uint32_t value,
    std::int32_t signed_value) noexcept {
  return ::SetDlgItemInt(static_cast<HWND>(dialog), id, value, signed_value);
}

std::uint32_t __stdcall default_set_dlg_item_text(
    void* dialog, std::int32_t id, const char* text) noexcept {
  return ::SetDlgItemTextA(static_cast<HWND>(dialog), id, text);
}

std::int32_t __stdcall default_redraw_window(
    void* window, const void* update_rect, void* update_region,
    std::uint32_t flags) noexcept {
  return ::RedrawWindow(
      static_cast<HWND>(window), static_cast<const RECT*>(update_rect),
      static_cast<HRGN>(update_region), flags);
}

std::uint8_t __fastcall default_find_unit(
    const std::uint16_t* identifier, void*) noexcept {
  return find_unit_index_by_action_identity(identifier, nullptr);
}

std::uint8_t __fastcall default_action_score(
    const void* action_record, void*) noexcept {
  return action_record_score_default_stat_49f(action_record, nullptr);
}

const void* __cdecl default_unit_record(std::uint32_t unit_index) noexcept {
  return differential_unit_record(unit_index);
}

std::uint8_t __fastcall default_unit_team(
    const void* unit_record, void*) noexcept {
  return field_u8_default_byte_1d(unit_record);
}

std::uint32_t __cdecl default_summary_mode() noexcept {
  return summary_mode_storage();
}

constexpr ActionSummaryPanelDependencies kDefaultDependencies = {
    &default_get_dlg_item,
    &default_set_dlg_item_int,
    &default_set_dlg_item_text,
    &default_redraw_window,
    &default_find_unit,
    &default_action_score,
    &default_unit_record,
    &default_unit_team,
    &default_summary_mode,
};

ActionSummaryPanelDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionSummaryPanelDependencies&
action_summary_panel_dependencies() noexcept {
  return dependencies;
}

void reset_action_summary_panel_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void set_differential_action_summary_mode(
    std::uint32_t value) noexcept {
  summary_mode_storage() = value;
}

std::uint32_t differential_action_summary_mode() noexcept {
  return summary_mode_storage();
}

void __fastcall refresh_action_summary_panel(
    void* action_record, void*, void* dialog) noexcept {
  auto& hooks = action_summary_panel_dependencies();
  if (hooks.get_dlg_item(dialog, kSummaryPresenceControl) == nullptr) return;

  const auto unit_index = hooks.find_unit(
      static_cast<const std::uint16_t*>(action_record), nullptr);
  if (unit_index == 0xFFU) {
    const auto score = hooks.action_score(action_record, nullptr);
    (void)hooks.set_dlg_item_int(
        dialog, kSummaryValueControl, static_cast<std::uint32_t>(score), 0);
  } else {
    const auto team = hooks.unit_team(hooks.unit_record(unit_index), nullptr);
    const auto score = hooks.action_score(action_record, nullptr);
    if (team < 4U) {
      (void)hooks.set_dlg_item_int(
          dialog, kSummaryValueControl, static_cast<std::uint32_t>(score), 0);
    } else {
      std::array<char, 32> text{};
      std::snprintf(text.data(), text.size(), "%u ( +%d )",
                    static_cast<unsigned int>(score) + 2U,
                    2);
      (void)hooks.set_dlg_item_text(
          dialog, kSummaryValueControl, text.data());
    }
  }

  if (hooks.summary_mode() == 0U) {
    redraw_action_summary_children(dialog);
  }
}

void __cdecl redraw_action_summary_children(void* dialog) noexcept {
  auto& hooks = action_summary_panel_dependencies();
  for (const auto id : kSummaryControls) {
    hooks.redraw_window(hooks.get_dlg_item(dialog, id), nullptr, nullptr, 1U);
  }
}

}  // namespace caocao::native
