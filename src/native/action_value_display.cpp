#include <caocao/native/action_value_display.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/action_unit_card_draw.hpp>
#include <caocao/native/campaign_transition_event.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/item_use_presentation.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/startup_title_scene.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kProgressEventRecord = 0x004B5DF0U;
constexpr std::uintptr_t kDirectSoundState = 0x004B69B0U;
constexpr std::uintptr_t kItemTable = 0x004AF4C0U;
constexpr std::uintptr_t kProgressText = 0x0048B150U;
constexpr std::uintptr_t kItemText = 0x0048B160U;
constexpr std::uint32_t kItemStride = 0x46U;

void __fastcall default_progress_event(
    void*, void*, std::uint32_t value, std::uint32_t event,
    std::uint32_t first, std::uint32_t second) noexcept {
  play_campaign_transition_action_event(value, event, first, second);
}

void __cdecl default_render(std::uint32_t value, std::uint32_t mode) noexcept {
  render_item_use_presentation(nullptr, nullptr, value,
                               static_cast<std::uint8_t>(mode));
}

void __cdecl unavailable_draw(
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t) noexcept {}

std::uint32_t __cdecl default_title_four(
    std::uint32_t mode, const void* format, const void* argument,
    std::uint32_t value) noexcept {
  const std::array<std::uint32_t, 4> arguments = {
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(format)),
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(argument)),
      value,
      0U,
  };
  return execute_title_menu_action(mode, arguments.data());
}

std::uint32_t __cdecl default_title_three(
    std::uint32_t mode, const void* format, const void* argument) noexcept {
  const std::array<std::uint32_t, 4> arguments = {
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(format)),
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(argument)),
      0U,
      0U,
  };
  return execute_title_menu_action(mode, arguments.data());
}

std::uint16_t __fastcall fast_record_word(
    const void* record, void*) noexcept {
  return record_word_mask_0fff(static_cast<const std::uint8_t*>(record));
}

std::uint8_t __fastcall fast_indexed_byte_02(
    const void* record, void*, std::int32_t index) noexcept {
  return record_indexed_byte_02(static_cast<const std::uint8_t*>(record),
                                index);
}

std::uint8_t __fastcall fast_indexed_byte_11(
    const void* record, void*, std::int32_t index) noexcept {
  return record_indexed_byte_11(static_cast<const std::uint8_t*>(record),
                                index);
}

std::uint8_t __fastcall fast_tier(
    const void* record, void*, std::uint32_t index) noexcept {
  return field_tier(record, index);
}

std::uint8_t __fastcall fast_triple_2f(
    const void* record, void*, std::uint32_t index) noexcept {
  return record_triple_2f(static_cast<const std::uint8_t*>(record), index);
}

std::uint8_t __fastcall fast_triple_30(
    const void* record, void*, std::uint32_t index) noexcept {
  return record_triple_30(static_cast<const std::uint8_t*>(record), index);
}

void __fastcall fast_store_triple_2f(
    void* record, void*, std::uint32_t index,
    std::uint32_t value) noexcept {
  set_record_triple_2f(static_cast<std::uint8_t*>(record), index, value);
}

void __fastcall fast_store_triple_30(
    void* record, void*, std::uint32_t index,
    std::uint32_t value) noexcept {
  set_record_triple_30(static_cast<std::uint8_t*>(record), index, value);
}

std::uint8_t __fastcall fast_record_byte_2d(
    const void* record, void*) noexcept {
  return record_byte_2d(static_cast<const std::uint8_t*>(record));
}

std::uint8_t __fastcall fast_indexed_byte_2e(
    const void* record, void*, std::uint32_t index) noexcept {
  return record_triple_2e(static_cast<const std::uint8_t*>(record), index);
}

std::uint32_t __fastcall fast_active(
    const void* record, void*) noexcept {
  return nested_early_state_flag(record) ? 1U : 0U;
}

void* __fastcall fast_self(void* record, void*) noexcept {
  return reinterpret_cast<void*>(pointer_self(record));
}

void __fastcall default_sound(
    void* state, std::int32_t sound, std::int32_t restart) noexcept {
  play_sound_reset(
      static_cast<DirectSoundState*>(state), sound, restart);
}

constexpr ActionValueDisplayDependencies kDefaultDependencies = {
    &signed_saturating_sum,
    &fast_record_word,
    &fast_indexed_byte_02,
    &fast_tier,
    &increment_action_value,
    &add_action_progress,
    &configuration_byte_is_three,
    &default_progress_event,
    &default_sound,
    &default_title_four,
    &default_title_three,
    &fast_indexed_byte_11,
    &fast_self,
    &fast_triple_2f,
    &fast_triple_30,
    &fast_store_triple_2f,
    &fast_store_triple_30,
    &fast_indexed_byte_2e,
    &fast_record_byte_2d,
    &fast_active,
    &toggle_action_selection,
    &default_render,
    &draw_action_unit_card,
};

ActionValueDisplayDependencies dependencies = kDefaultDependencies;

std::uint32_t read_u32(const void* object, std::uint32_t offset) noexcept {
  const auto* const bytes = static_cast<const std::uint8_t*>(object);
  return static_cast<std::uint32_t>(bytes[offset]) |
      (static_cast<std::uint32_t>(bytes[offset + 1U]) << 8U) |
      (static_cast<std::uint32_t>(bytes[offset + 2U]) << 16U) |
      (static_cast<std::uint32_t>(bytes[offset + 3U]) << 24U);
}

void write_u32(void* object, std::uint32_t offset,
               std::uint32_t value) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(object);
  bytes[offset] = static_cast<std::uint8_t>(value);
  bytes[offset + 1U] = static_cast<std::uint8_t>(value >> 8U);
  bytes[offset + 2U] = static_cast<std::uint8_t>(value >> 16U);
  bytes[offset + 3U] = static_cast<std::uint8_t>(value >> 24U);
}

}  // namespace

ActionValueDisplayDependencies&
action_value_display_dependencies() noexcept {
  return dependencies;
}

void reset_action_value_display_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall increment_action_value(
    void* record, void* unused_edx, std::uint8_t field,
    std::int32_t amount) noexcept {
  store_incremented_action_value(
      record, unused_edx, field, amount, dependencies);
}

void __fastcall store_incremented_action_value(
    void* record, void*, std::uint8_t field, std::int32_t amount,
    const ActionValueDisplayDependencies& hooks) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(record);
  if (field < 5U) {
    const auto offset = 0x15U + field;
    bytes[offset] = static_cast<std::uint8_t>(hooks.saturating_sum_action_value_display_dependencies(
        bytes[offset], static_cast<std::uint32_t>(amount), 0xFFU));
  } else if (field == 5U) {
    write_u32(record, 0x1C,
              hooks.saturating_sum_action_value_display_dependencies(read_u32(record, 0x1C),
                  static_cast<std::uint32_t>(amount), 500U));
  } else if (field == 6U) {
    bytes[0x20] = static_cast<std::uint8_t>(hooks.saturating_sum_action_value_display_dependencies(
        bytes[0x20], static_cast<std::uint32_t>(amount), 250U));
  }
}

std::uint8_t __fastcall add_action_progress(
    void* record, void* unused_edx, std::uint8_t amount,
    std::int32_t rebuild) noexcept {
  return store_action_progress(
      record, unused_edx, amount, rebuild, dependencies);
}

std::uint8_t __fastcall store_action_progress(
    void* record, void*, std::uint8_t amount, std::int32_t rebuild,
    const ActionValueDisplayDependencies& hooks) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(record);
  const auto selected = static_cast<std::uint32_t>(
      hooks.record_word(record, nullptr));
  const std::uint32_t requested = 0x32U - static_cast<std::uint32_t>(amount);
  if (requested < bytes[0x2C]) {
    amount = static_cast<std::uint8_t>(0x32U - bytes[0x2C]);
  }

  for (std::uint8_t lane = 0; lane < 7U; ++lane) {
    const std::uint32_t row = static_cast<std::uint32_t>(bytes[0x2B]) * 0x1BU;
    const std::uintptr_t row_address = 0x004ABFA0U + row;
    std::uint32_t value = hooks.indexed_byte_action_growth_accumulator_dependencies(
        reinterpret_cast<const void*>(row_address), nullptr, lane);
    value &= 0xFFU;
    if (lane < 5U) {
      value = (value + hooks.tier(record, nullptr, lane)) >> 1U;
    }
    if (value != 0U) {
      for (std::uint32_t iteration = 0; iteration < amount; ++iteration) {
        hooks.increment_action_value_display_dependencies(record, nullptr, lane,
                               static_cast<std::int32_t>(value));
      }
    }
  }

  bytes[0x2C] = static_cast<std::uint8_t>(bytes[0x2C] + amount);
  if (bytes[0x2C] >= 0x32U) bytes[0x2D] = 0xFFU;

  if (rebuild != 0) {
    if (hooks.mode_three()) {
      hooks.progress_event(
          reinterpret_cast<void*>(kProgressEventRecord), nullptr,
          selected, 0x0BU, 0U, 0U);
    }
    hooks.sound_render_campaign_transition_third_page(
        reinterpret_cast<void*>(kDirectSoundState), 0x0B, 1);
    (void)hooks.title_action_four(
        2U, reinterpret_cast<const void*>(kProgressText),
        bytes + 8U, bytes[0x2C]);

    for (std::uint32_t index = 0; index < 0x44U; ++index) {
      auto* const item = reinterpret_cast<void*>(
          kItemTable + index * kItemStride);
      const auto value = hooks.indexed_byte_action_value_display_dependencies(
          item, nullptr, bytes[0x2B]);
      if (value == bytes[0x2C]) {
        (void)hooks.title_action_three(
            2U, reinterpret_cast<const void*>(kItemText),
            hooks.self(item, nullptr));
      }
    }
  }
  return bytes[0x2C];
}

void __fastcall set_action_digit(
    void* record, void* unused_edx, std::uint32_t value,
    std::int32_t refresh) noexcept {
  store_action_digit(
      record, unused_edx, value, refresh, dependencies);
}

void __fastcall store_action_digit(
    void* record, void*, std::uint32_t value, std::int32_t refresh,
    const ActionValueDisplayDependencies& hooks) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(record);
  const auto selected = static_cast<std::uint32_t>(
      hooks.record_word(record, nullptr));
  if (selected < 0x1AU && bytes[0x2C] < 0x32U) {
    while (value >= 100U) {
      (void)hooks.add_progress(record, nullptr, 1U, refresh);
      value -= 100U;
    }
    bytes[0x2D] = bytes[0x2C] < 0x32U
        ? static_cast<std::uint8_t>(value)
        : 0xFFU;
    hooks.action(selected);
  }
}

void __fastcall set_action_secondary_digit(
    void* record, void* unused_edx, std::uint32_t mode,
    std::int32_t value) noexcept {
  store_action_secondary_digit(
      record, unused_edx, mode, value, dependencies);
}

void __fastcall store_action_secondary_digit(
    void* record, void*, std::uint32_t mode, std::int32_t value,
    const ActionValueDisplayDependencies& hooks) noexcept {
  const std::uint8_t mode_byte = static_cast<std::uint8_t>(mode);
  if (mode_byte > 1U) return;

  const auto index = hooks.indexed_byte_2e(record, nullptr, mode_byte);
  if (index == 0xFFU) return;
  const auto active = hooks.active(
      reinterpret_cast<const void*>(0x004A1140U +
          static_cast<std::uint32_t>(index) * 0x19U), nullptr);
  const std::uint8_t limit = static_cast<std::uint8_t>(
      (active != 0U ? 6U : 0U) + 3U);
  std::uint8_t lane = hooks.triple_action_value_display_dependencies_slot_1(record, nullptr, mode_byte);
  std::uint32_t total = static_cast<std::uint32_t>(
      hooks.triple_action_value_display_dependencies_slot_2(record, nullptr, mode_byte)) +
      static_cast<std::uint32_t>(value);

  while (total >= 100U && lane < limit) {
    lane = static_cast<std::uint8_t>(
        static_cast<std::uint8_t>(
            static_cast<std::int8_t>(lane) + 1));
    hooks.store_triple_action_value_display_dependencies(record, nullptr, mode_byte, lane);
    const auto panel = static_cast<std::uint32_t>(
        hooks.record_word(record, nullptr));
    hooks.render_action_value_display_dependencies(panel, mode_byte);
    total -= 100U;
  }
  if (lane < limit) {
    hooks.store_action_secondary_digit_triple(
        record, nullptr, mode_byte,
        static_cast<std::uint8_t>(total));
  } else {
    hooks.store_action_secondary_digit_triple(record, nullptr, mode_byte, 0xFFU);
  }
}

void __fastcall refresh_action_value_display(
    void* receiver, void* unused_edx) noexcept {
  redraw_action_value_display(
      receiver, unused_edx, dependencies);
}

void __fastcall redraw_action_value_display(
    void* receiver, void*,
    const ActionValueDisplayDependencies& hooks) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  const auto child = *reinterpret_cast<void**>(bytes + 8U);
  hooks.draw_action_panel_secondary_dependencies(
      bytes[0], bytes[1], 0U, 0U,
      read_u32(receiver, 0x428), read_u32(receiver, 0x42C), 0U, 1U);
  const auto digit = static_cast<std::uint32_t>(
      hooks.record_byte_2d(child, nullptr));
  store_action_digit(
      child, nullptr, digit + read_u32(receiver, 0x428), 1, hooks);
  store_action_secondary_digit(
      child, nullptr, 0U,
      static_cast<std::int32_t>(read_u32(receiver, 0x42C)), hooks);
}

}  // namespace caocao::native
