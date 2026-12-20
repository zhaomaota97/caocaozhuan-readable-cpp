#include <caocao/native/action_unit_panel.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <caocao/native/game_record.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <array>
#include <cstdint>
#include <cstdio>

namespace caocao::native {
namespace {

constexpr std::int32_t kUnitPresenceControl = 0x5A6;
constexpr std::int32_t kStatusControl = 0x5A6;
constexpr std::int32_t kCountsControl = 0x5CE;
constexpr std::uint32_t kStatusLimit = 0xAEU;
constexpr std::int32_t kUnitDescriptionRecordBase = 0x1C2;
constexpr std::int32_t kMessageRecordSize = 200;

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

std::uint8_t __fastcall default_selector_zero(
    const void* action_record, void*, std::uint32_t doubled) noexcept {
  return query_doubled_selector_0_41de30(action_record, doubled);
}

std::uint8_t __fastcall default_selector_two(
    const void* action_record, void*, std::uint32_t doubled) noexcept {
  return query_doubled_selector_2_41deb0(action_record, doubled);
}

std::uint8_t __fastcall default_selector_one(
    const void* action_record, void*, std::uint32_t doubled) noexcept {
  return query_doubled_selector_1_41de70(action_record, doubled);
}

std::uint8_t __fastcall default_selector_three(
    const void* action_record, void*, std::uint32_t doubled) noexcept {
  return query_doubled_selector_3_41df30(action_record, doubled);
}

std::uint8_t __fastcall default_selector_four(
    const void* action_record, void*, std::uint32_t doubled) noexcept {
  return query_doubled_selector_4_41def0(action_record, doubled);
}

std::uint16_t __fastcall default_status_id(
    const void* action_record, void*) noexcept {
  return record_word_mask_0fff(static_cast<const std::uint8_t*>(action_record));
}

void __cdecl default_format_status(
    char* output, std::uint32_t status_id) noexcept {
  if (status_id >= kStatusLimit) return;
  get_lzss_read_at_entry()(
      fixed_owned_handle_4ae4bc(), nullptr,
      (static_cast<std::int32_t>(status_id) + kUnitDescriptionRecordBase) *
          kMessageRecordSize,
      output, kMessageRecordSize);
  output[kMessageRecordSize] = '\0';
}

constexpr ActionUnitPanelDependencies kDefaultDependencies = {
    &default_get_dlg_item,
    &default_set_dlg_item_int,
    &default_set_dlg_item_text,
    &default_selector_zero,
    &default_selector_two,
    &default_selector_one,
    &default_selector_three,
    &default_selector_four,
    &default_status_id,
    &default_format_status,
    &action_record_configuration_is_clear_41a190,
};

ActionUnitPanelDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionUnitPanelDependencies& action_unit_panel_dependencies() noexcept {
  return dependencies;
}

void reset_action_unit_panel_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall refresh_action_unit_panel_4783c1(
    void* action_record, void*, void* dialog) noexcept {
  auto& hooks = action_unit_panel_dependencies();
  if (hooks.get_dlg_item(dialog, kUnitPresenceControl) == nullptr) return;

  (void)hooks.set_dlg_item_int(
      dialog, 0x3FA, hooks.selector_zero(action_record, nullptr, 1U), 0);
  (void)hooks.set_dlg_item_int(
      dialog, 0x561, hooks.selector_two(action_record, nullptr, 1U), 0);
  (void)hooks.set_dlg_item_int(
      dialog, 0x3F1, hooks.selector_one(action_record, nullptr, 1U), 0);
  (void)hooks.set_dlg_item_int(
      dialog, 0x562, hooks.selector_three(action_record, nullptr, 1U), 0);
  (void)hooks.set_dlg_item_int(
      dialog, 0x563, hooks.selector_four(action_record, nullptr, 1U), 0);

  const auto status_id = hooks.status_id(action_record, nullptr);
  std::array<char, 204> text{};
  if (status_id < kStatusLimit) {
    hooks.format_status(text.data(), status_id);
  }
  (void)hooks.set_dlg_item_text(dialog, kStatusControl, text.data());

  if (!hooks.configuration_is_clear(status_id)) {
    text[0] = '\0';
  } else {
    const auto* const bytes = static_cast<const std::uint8_t*>(action_record);
    std::snprintf(
        text.data(), text.size(),
        "\xB3\xF6\xD5\xF3\xCA\xFD %2d  \xB3\xB7\xCD\xCB\xCA\xFD %2d",
        static_cast<int>(bytes[0x27]), static_cast<int>(bytes[0x29]));
  }
  (void)hooks.set_dlg_item_text(dialog, kCountsControl, text.data());
}

}  // namespace caocao::native
