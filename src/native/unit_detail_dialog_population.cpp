#include <caocao/native/unit_detail_dialog_population.hpp>

#include <caocao/native/action_unit_label.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/item_label.hpp>
#include <caocao/native/resource_record_loaders.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <array>
#include <cstddef>
#include <cstdint>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kSkillDefinitions = 0x004ABFA0U;
constexpr std::uint32_t kSkillStride = 0x1BU;
constexpr std::uint32_t kSkillRowCount = 0x26U;
constexpr std::uint32_t kFirstSkillControl = 0x5C0U;
constexpr std::size_t kLevelOffset = 0x11U;
constexpr std::size_t kCostOffset = 0x12U;

constexpr std::array<const char*, 11> kClassLabels = {
    "\xBD\xA3", "\xC7\xB9", "\xB9\xAD", "\xB9\xF7", "\xC5\xDA\xB3\xB5",
    "\xC9\xC8", "\xB1\xA6\xBD\xA3", "\xEE\xF8\xBC\xD7", "\xD2\xC2\xB7\xFE",
    "\xB8\xA8\xD6\xFA", "\xB5\xC0\xBE\xDF"};

void __cdecl default_load_record(
    void* destination, std::uint32_t unit_index) noexcept {
  load_resource_record(destination, unit_index);
}

int __stdcall default_set_text(
    void* dialog, int control, const char* text) noexcept {
  return ::SetDlgItemTextA(
      static_cast<HWND>(dialog), control, text);
}

void* __stdcall default_get_item(void* dialog, int control) noexcept {
  return ::GetDlgItem(static_cast<HWND>(dialog), control);
}

int __stdcall default_show_window(void* window, int command) noexcept {
  return ::ShowWindow(static_cast<HWND>(window), command);
}

int __stdcall default_set_integer(
    void* dialog, int control, std::uint32_t value, int is_signed) noexcept {
  return ::SetDlgItemInt(
      static_cast<HWND>(dialog), control, value, is_signed);
}

int __stdcall default_enable_window(void* window, int enabled) noexcept {
  return ::EnableWindow(static_cast<HWND>(window), enabled);
}

std::uint32_t __fastcall default_nested_band(
    const void* record, void*) noexcept {
  return nested_state_band_is_below_two(record) ? 1U : 0U;
}

std::uint8_t __fastcall default_state_class(
    const void* record, void*) noexcept {
  return nested_state_class(record);
}

std::uint32_t __fastcall default_action_cost(
    const void* record, void*) noexcept {
  return measure_action_cost(record);
}

void __cdecl default_format_detail(
    char* output, std::uint32_t unit_index,
    std::uint8_t quantity) noexcept {
  format_item_detail_label(
      output, static_cast<std::int32_t>(unit_index), quantity);
}

void __cdecl default_format_unit(
    char* output, std::uint32_t unit_index) noexcept {
  format_action_unit_label(
      output, static_cast<std::int32_t>(unit_index));
}

std::uint8_t __fastcall default_availability(
    const void* record, void*) noexcept {
  return field_u8_scaled_state_value(record);
}

std::uint32_t __cdecl default_classify(std::uint32_t index) noexcept {
  return classify_byte(index);
}

std::uint8_t __fastcall default_skill_available(
    const void* row, void*, std::uint32_t level) noexcept {
  return record_indexed_byte_09(
      static_cast<const std::uint8_t*>(row),
      static_cast<std::int32_t>(level));
}

const char* __cdecl default_class_text(std::uint8_t class_index) noexcept {
  return kClassLabels[class_index];
}

constexpr UnitDetailDialogPopulationDependencies kDefaultDependencies = {
    &default_load_record,
    &default_set_text,
    &default_get_item,
    &default_show_window,
    &default_set_integer,
    &default_enable_window,
    &default_nested_band,
    &default_state_class,
    &default_action_cost,
    &default_format_detail,
    &default_format_unit,
    &default_availability,
    &default_classify,
    &default_skill_available,
    &default_class_text,
    "",
    "",
    "---",
};

UnitDetailDialogPopulationDependencies dependencies = kDefaultDependencies;

std::uint8_t read_byte(const void* object, std::size_t offset) noexcept {
  return static_cast<const std::uint8_t*>(object)[offset];
}

}  // namespace

UnitDetailDialogPopulationDependencies&
unit_detail_dialog_population_dependencies() noexcept {
  return dependencies;
}

void reset_unit_detail_dialog_population_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall fill_unit_detail_dialog(
    void* record, void*, void* dialog, std::uint32_t unit_index,
    std::uint32_t quantity, std::uint32_t) noexcept {
  auto& hooks = dependencies;
  char work[204];
  hooks.load_record(work, unit_index);
  (void)hooks.set_text(dialog, 0x42E, work);
  (void)hooks.set_text(dialog, 0x3F9, hooks.empty_class_text);
  (void)hooks.set_text(
      dialog, 0x3F8, static_cast<const char*>(record));

  if (hooks.nested_band(record, nullptr) == 0U ||
      (quantity & 0xffU) == 0xffU) {
    auto* const control = hooks.get_item(dialog, 0x5AB);
    (void)hooks.show_window(control, 0);
    (void)hooks.set_text(dialog, 0x5AC, hooks.empty_quantity_text);
  } else {
    auto* const control = hooks.get_item(dialog, 0x5AB);
    (void)hooks.show_window(control, 5);
    (void)hooks.set_integer(dialog, 0x5AC, quantity & 0xffU, 0);
  }

  if (hooks.nested_band(record, nullptr) == 0U) {
    auto* const quantity_control = hooks.get_item(dialog, 0x565);
    (void)hooks.show_window(quantity_control, 0);
    auto* const value_control = hooks.get_item(dialog, 0x5AD);
    (void)hooks.show_window(value_control, 0);
  }

  const auto class_index =
      static_cast<std::uint8_t>(hooks.state_class(record, nullptr));
  (void)hooks.set_text(
      dialog, 0x3FF, hooks.class_text(class_index));
  if (read_byte(record, kCostOffset) == 0xffU) {
    (void)hooks.set_text(dialog, 0x3FA, hooks.unavailable_cost_text);
  } else {
    (void)hooks.set_integer(
        dialog, 0x3FA, hooks.action_cost(record, nullptr), 0);
  }

  hooks.format_detail(
      work, unit_index, static_cast<std::uint8_t>(quantity & 0xffU));
  (void)hooks.set_text(dialog, 0x401, work);
  hooks.format_unit(work, unit_index);
  (void)hooks.set_text(dialog, 0x5AF, work);

  const auto available =
      static_cast<std::uint8_t>(hooks.availability(record, nullptr));
  const auto level = read_byte(record, kLevelOffset);
  std::uint8_t previous_control = 0xffU;
  for (std::uint32_t index = 0U; index < kSkillRowCount; ++index) {
    const auto control = static_cast<std::uint8_t>(
        hooks.classify(index) & 0xffU);
    if (previous_control == control) continue;
    previous_control = control;
    if (level < 0x12U) {
      const auto* const row = reinterpret_cast<const void*>(
          kSkillDefinitions + index * kSkillStride);
      const auto enabled = static_cast<int>(
          hooks.skill_available(row, nullptr, level));
      auto* const item = hooks.get_item(
          dialog, static_cast<int>(kFirstSkillControl + control));
      (void)hooks.enable_window(item, enabled);
    } else if (level < 0x3fU) {
      const auto enabled =
          available == control || available == 0xffU;
      auto* const item = hooks.get_item(
          dialog, static_cast<int>(kFirstSkillControl + control));
      (void)hooks.enable_window(item, enabled ? 1 : 0);
    }
  }
}

}  // namespace caocao::native
