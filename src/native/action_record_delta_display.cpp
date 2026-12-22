#include <caocao/native/action_record_delta_display.hpp>

#include <caocao/native/action_delta_format.hpp>
#include <caocao/native/action_list.hpp>
#include <caocao/native/action_record_operations.hpp>
#include <caocao/native/action_records.hpp>
#include <caocao/native/action_record_stat_value.hpp>
#include <caocao/native/action_stats.hpp>
#include <caocao/native/dialog_value_sync.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>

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

constexpr std::uintptr_t kConditionTableBase = 0x004A1140U;
constexpr std::uint32_t kConditionStride = 0x19U;

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0U;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::uint8_t load_u8(const void* object, std::size_t offset) noexcept {
  return static_cast<const std::uint8_t*>(object)[offset];
}

const void* condition_entry(std::uint8_t action) noexcept {
  return reinterpret_cast<const void*>(
      kConditionTableBase + static_cast<std::uint32_t>(action) *
          kConditionStride);
}

std::uint8_t __fastcall default_triple_first(
    const void* record, void*, std::uint32_t index) noexcept {
  return record_triple_2e(static_cast<const std::uint8_t*>(record), index);
}

std::uint8_t __fastcall default_triple_second(
    const void* record, void*, std::uint32_t index) noexcept {
  return record_triple_2f(static_cast<const std::uint8_t*>(record), index);
}

std::uint32_t __cdecl default_validate(
    const void* source, std::uint8_t action) noexcept {
  return evaluate_action_condition_value(source, action);
}

std::uint32_t __fastcall default_band(
    const void* entry, void*) noexcept {
  return nested_state_band_40c6ea(entry);
}

std::uint8_t __fastcall default_byte_2c(
    const void* source, void*) noexcept {
  return record_byte_2c(static_cast<const std::uint8_t*>(source));
}

std::uint32_t __cdecl default_value(
    std::int32_t action, std::uint8_t unit,
    std::uint32_t class_code) noexcept {
  return action_record_stat_value_461e1b(action, unit, class_code);
}

std::uint32_t __fastcall default_stat_49f(
    const void* source, void*) noexcept {
  return action_record_score_40727b(source, nullptr);
}

void* __stdcall default_get_dialog_item(
    void* dialog, std::int32_t control) noexcept {
  return ::GetDlgItem(static_cast<HWND>(dialog), control);
}

constexpr ActionDeltaDisplayDependencies kDefaultDependencies = {
    &default_triple_first,
    &default_triple_second,
    &default_validate,
    &default_band,
    &default_byte_2c,
    &default_value,
    &action_score_limit_500_40721b,
    &action_score_limit_250_40724a,
    &action_stat_407126,
    &action_stat_407188,
    &action_stat_407157,
    &action_stat_4071b9,
    &action_stat_4071ea,
    &default_stat_49f,
    &format_action_delta_4693cd,
    &default_get_dialog_item,
    &sync_dialog_uint_468e1a,
    &sync_window_text_468e67,
};

ActionDeltaDisplayDependencies dependencies = kDefaultDependencies;

const std::uint8_t* __fastcall default_resolve_selected_record(
    void* receiver, void*, std::int32_t index) noexcept {
  return reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(
          lookup_action_record(receiver, nullptr, index)));
}

std::uint32_t __fastcall default_display_delta(
    void* controller, void*, const std::uint8_t* record) noexcept {
  return display_action_record_delta_468ebe(controller, nullptr, record);
}

constexpr ActionDeltaSelectionDependencies kDefaultSelectionDependencies = {
    &default_resolve_selected_record,
    &default_display_delta,
};

ActionDeltaSelectionDependencies selection_dependencies =
    kDefaultSelectionDependencies;

std::int32_t difference(std::uint32_t current,
                        std::uint32_t candidate) noexcept {
  return static_cast<std::int32_t>(current - candidate);
}

std::int32_t class_difference(
    ActionDeltaDisplayDependencies& hooks, std::int32_t current,
    std::uint8_t current_unit, std::int32_t candidate,
    std::uint8_t candidate_unit, std::uint32_t class_code) noexcept {
  const auto current_value =
      hooks.value_461e1b(current, current_unit, class_code);
  const auto candidate_value =
      hooks.value_461e1b(candidate, candidate_unit, class_code);
  return difference(current_value, candidate_value);
}

std::uint32_t add_difference(std::uint32_t value,
                             std::int32_t delta) noexcept {
  return value + static_cast<std::uint32_t>(delta);
}

void synchronize_text(
    ActionDeltaDisplayDependencies& hooks, void* receiver,
    std::array<char, 32>& buffer, std::int32_t delta,
    std::int32_t control) noexcept {
  char* const text = hooks.format_4693cd(
      receiver, nullptr, buffer.data(), delta);
  void* const item = hooks.get_dialog_item(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(
          load_u32(receiver, 4))),
      control);
  hooks.sync_text_468e67(
      item, reinterpret_cast<const std::uint8_t*>(text));
}

}  // namespace

ActionDeltaDisplayDependencies&
action_delta_display_dependencies() noexcept {
  return dependencies;
}

void reset_action_delta_display_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

ActionDeltaSelectionDependencies&
action_delta_selection_dependencies() noexcept {
  return selection_dependencies;
}

void reset_action_delta_selection_dependencies() noexcept {
  selection_dependencies = kDefaultSelectionDependencies;
}

std::uint32_t __fastcall display_action_record_delta_468ebe(
    void* receiver, void*, const std::uint8_t* record) noexcept {
  auto& hooks = action_delta_display_dependencies();
  const auto* const source = reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(load_u32(receiver, 0x20)));

  std::uint32_t current_action = record[0];
  std::uint32_t candidate_action = record[0];
  std::uint8_t candidate_unit = 0U;
  if (record[0] == 0xFFU) {
    const auto index = load_u8(receiver, 0x28);
    if (index < 3U) {
      candidate_action =
          hooks.triple_first_4065f0(source, nullptr, index) & 0xFFU;
      candidate_unit =
          hooks.triple_second_4095e0(source, nullptr, index);
    } else {
      candidate_action = 0xFFU;
    }
  } else if (hooks.validate_407907(source, record[0]) == 0U) {
    candidate_action = 0xFFU;
    current_action = 0xFFU;
  } else {
    const auto* const entry = condition_entry(record[0]);
    const auto first_band = hooks.band_40c6ea(entry, nullptr);
    candidate_action =
        hooks.triple_first_4065f0(source, nullptr, first_band) & 0xFFU;
    const auto second_band = hooks.band_40c6ea(entry, nullptr);
    candidate_unit =
        hooks.triple_second_4095e0(source, nullptr, second_band);
  }

  const auto current = static_cast<std::int32_t>(current_action);
  const auto candidate = static_cast<std::int32_t>(candidate_action);
  const auto delta_5 = class_difference(
      hooks, current, record[2], candidate, candidate_unit, 5U);
  const auto delta_6 = class_difference(
      hooks, current, record[2], candidate, candidate_unit, 6U);
  const auto delta_0 = class_difference(
      hooks, current, record[2], candidate, candidate_unit, 0U);
  const auto delta_2 = class_difference(
      hooks, current, record[2], candidate, candidate_unit, 2U);
  const auto delta_1 = class_difference(
      hooks, current, record[2], candidate, candidate_unit, 1U);
  const auto delta_3 = class_difference(
      hooks, current, record[2], candidate, candidate_unit, 3U);
  const auto delta_4 = class_difference(
      hooks, current, record[2], candidate, candidate_unit, 4U);
  const auto delta_7 = class_difference(
      hooks, current, record[2], candidate, candidate_unit, 7U);

  void* const dialog = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(load_u32(receiver, 4)));
  hooks.sync_int_468e1a(
      dialog, 0x471, hooks.byte_2c_4065d0(source, nullptr), 0);
  hooks.sync_int_468e1a(
      dialog, 0x495,
      add_difference(hooks.stat_495_40721b(source, nullptr), delta_5), 0);
  hooks.sync_int_468e1a(
      dialog, 0x496,
      add_difference(hooks.stat_496_40724a(source, nullptr), delta_6), 0);
  hooks.sync_int_468e1a(
      dialog, 0x49B,
      add_difference(hooks.stat_49b_407126(source, nullptr), delta_0), 0);
  hooks.sync_int_468e1a(
      dialog, 0x49D,
      add_difference(hooks.stat_49d_407188(source, nullptr), delta_2), 0);
  hooks.sync_int_468e1a(
      dialog, 0x49C,
      add_difference(hooks.stat_49c_407157(source, nullptr), delta_1), 0);
  hooks.sync_int_468e1a(
      dialog, 0x487,
      add_difference(hooks.stat_487_4071b9(source, nullptr), delta_3), 0);
  hooks.sync_int_468e1a(
      dialog, 0x49E,
      add_difference(hooks.stat_49e_4071ea(source, nullptr), delta_4), 0);
  hooks.sync_int_468e1a(
      dialog, 0x49F,
      add_difference(hooks.stat_49f_40727b(source, nullptr) & 0xFFU,
                     delta_7), 0);

  std::array<char, 32> buffer{};
  synchronize_text(hooks, receiver, buffer, delta_5, 0x3F8);
  synchronize_text(hooks, receiver, buffer, delta_6, 0x3F9);
  synchronize_text(hooks, receiver, buffer, delta_0, 0x49A);
  synchronize_text(hooks, receiver, buffer, delta_2, 0x498);
  synchronize_text(hooks, receiver, buffer, delta_1, 0x499);
  synchronize_text(hooks, receiver, buffer, delta_3, 0x3FB);
  synchronize_text(hooks, receiver, buffer, delta_4, 0x3F7);
  synchronize_text(hooks, receiver, buffer, delta_7, 0x3FA);
  return 1U;
}

void __fastcall display_selected_action_record_delta(
    void* receiver, void*, std::int32_t index) noexcept {
  auto& hooks = selection_dependencies;
  const auto controller = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(load_u32(receiver, 0x50)));
  if (index < 0) {
    constexpr std::array<std::uint8_t, 8> kUnselectedRecord = {
        0xFFU, 0U, 0U, 1U, 0U, 0U, 0U, 0U,
    };
    (void)hooks.display_delta(
        controller, nullptr, kUnselectedRecord.data());
    return;
  }

  const auto* const record = hooks.resolve_selected_record(
      receiver, nullptr, index);
  (void)hooks.display_delta(controller, nullptr, record);
}

}  // namespace caocao::native
