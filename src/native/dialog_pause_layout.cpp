#include <caocao/native/dialog_pause_layout.hpp>

#include <caocao/native/action_search.hpp>
#include <caocao/native/action_image_refresh.hpp>
#include <caocao/native/action_unit_card_draw.hpp>
#include <caocao/native/action_value_display.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/micro_wrappers.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kActionRecordBase = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;
constexpr std::uint32_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kCdAudioState = 0x004B69B8U;

std::uint32_t load_value(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0U;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void store_value(void* object, std::size_t offset,
                 std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

std::uint8_t load_byte(const void* object, std::size_t offset) noexcept {
  std::uint8_t value = 0U;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void store_byte(void* object, std::size_t offset,
                std::uint8_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

std::uint32_t as_unsigned(std::int32_t value) noexcept {
  return std::bit_cast<std::uint32_t>(value);
}

std::int32_t as_signed(std::uint32_t value) noexcept {
  return std::bit_cast<std::int32_t>(value);
}

std::int32_t wrapping_add(std::uint32_t value,
                          std::uint32_t amount) noexcept {
  return as_signed(value + amount);
}

std::int32_t wrapping_subtract(std::uint32_t value,
                               std::uint32_t amount) noexcept {
  return as_signed(value - amount);
}

std::uint32_t truncating_signed_divide(std::int32_t value,
                                       std::uint32_t divisor) noexcept {
  return as_unsigned(value / static_cast<std::int32_t>(divisor));
}

std::uint32_t truncating_signed_half(std::int32_t value) noexcept {
  return as_unsigned(value / 2);
}

std::uint8_t __fastcall default_find_unit_index(
    const std::uint16_t* action_record, void*) noexcept {
  const auto address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(action_record));
  const auto offset = address - kActionRecordBase;
  if (offset % kActionRecordStride != 0U) return 0xFFU;
  auto* const mapped = differential_action_record_4a1b68(
      offset / kActionRecordStride);
  return mapped == nullptr
      ? 0xFFU
      : find_unit_index_by_action_identity(
            reinterpret_cast<const std::uint16_t*>(mapped), nullptr);
}

std::uint32_t __fastcall default_unit_mask(
    const void* unit_record, void*, std::uint32_t mask) noexcept {
  const auto address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(unit_record));
  const auto offset = address - kUnitRecordBase;
  if (offset % kUnitRecordStride != 0U) return 0U;
  const auto* const mapped = differential_unit_record_4b2c50(
      offset / kUnitRecordStride);
  return mapped == nullptr ? 0U : byte_mask_is_set_425af0(mapped, mask);
}

std::uint32_t __fastcall default_width(const void* layout, void*) noexcept {
  return field_u32_455e44(layout);
}

std::uint32_t __fastcall default_height(const void* layout, void*) noexcept {
  return field_u32_455e6b(layout);
}

std::uint8_t __cdecl default_action_record_is_clear(
    std::uint32_t action_index) noexcept {
  return action_record_configuration_is_clear_41a190(action_index) ? 1U : 0U;
}

std::uint8_t __fastcall default_record_is_below_class_limit(
    const void* unit_record, void*) noexcept {
  return record_byte_04_is_below_23(
      static_cast<const std::uint8_t*>(unit_record)) ? 1U : 0U;
}

std::uint32_t __fastcall default_initialize_layout(
    void* receiver, void* unused_edx) noexcept {
  return initialize_dialog_pause_layout(receiver, unused_edx);
}

void __fastcall default_run_pause_transition(void* receiver, void*) noexcept {
  using RawEntry = void(__fastcall*)(void*, void*);
  reinterpret_cast<RawEntry>(static_cast<std::uintptr_t>(0x004486F4U))(
      receiver, nullptr);
}

void __fastcall default_refresh_pause_image(
    void* record, void*, std::uint32_t state) noexcept {
  refresh_action_image_43fd34(record, nullptr, state);
}

constexpr DialogPauseLayoutDependencies kDefaultDependencies = {
    &default_width,
    &default_height,
    &default_find_unit_index,
    &default_unit_mask,
};

DialogPauseLayoutDependencies dependencies = kDefaultDependencies;

void __fastcall default_refresh_image(
    void* record, void*, std::uint32_t requested_state) noexcept {
  refresh_action_image_43fd34(record, nullptr, requested_state);
}

void __cdecl default_cursor_hold(std::uint32_t iterations) noexcept {
  run_cursor_hold_iterations_42c646(iterations);
}

void __fastcall default_refresh_map(void* layout, void*) noexcept {
  refresh_map_region_453b13(layout, nullptr);
}

std::uint32_t __fastcall default_forward_audio(
    void* receiver, void*, std::uint32_t track) noexcept {
  return forward_4745fe(receiver, nullptr, track);
}

std::uint32_t __fastcall default_record_state(
    const void* record, void*) noexcept {
  return byte_is_zero_43ff54(record);
}

void __cdecl default_draw_unit_card(
    std::uint32_t unit_index, std::uint32_t mode,
    std::int32_t attack_delta, std::int32_t movement_delta,
    std::uint32_t secondary_delta, std::uint32_t first_extra,
    std::uint32_t second_extra, std::int32_t delayed) noexcept {
  draw_action_unit_card_450984(
      unit_index, mode, attack_delta, movement_delta, secondary_delta,
      first_extra, second_extra, delayed);
}

std::uint8_t __fastcall default_record_byte(
    const void* record, void*) noexcept {
  return record_byte_2d(static_cast<const std::uint8_t*>(record));
}

void __fastcall default_set_action_digit(
    void* record, void*, std::uint32_t value,
    std::int32_t refresh) noexcept {
  set_action_digit_408950(record, nullptr, value, refresh);
}

constexpr DialogPauseFinalizeDependencies kDefaultFinalizeDependencies = {
    &default_refresh_image,
    &default_cursor_hold,
    &default_refresh_map,
    &default_forward_audio,
    &default_record_state,
    &default_draw_unit_card,
    &default_record_byte,
    &default_set_action_digit,
};

DialogPauseFinalizeDependencies finalize_dependencies =
    kDefaultFinalizeDependencies;

constexpr DialogPauseBuildDependencies kDefaultBuildDependencies = {
    &default_action_record_is_clear,
    &default_find_unit_index,
    &default_record_is_below_class_limit,
    &default_initialize_layout,
    &default_run_pause_transition,
    &default_refresh_pause_image,
};

DialogPauseBuildDependencies build_dependencies = kDefaultBuildDependencies;

}  // namespace

DialogPauseLayoutDependencies& dialog_pause_layout_dependencies() noexcept {
  return dependencies;
}

void reset_dialog_pause_layout_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

DialogPauseFinalizeDependencies&
dialog_pause_finalize_dependencies() noexcept {
  return finalize_dependencies;
}

void reset_dialog_pause_finalize_dependencies() noexcept {
  finalize_dependencies = kDefaultFinalizeDependencies;
}

DialogPauseBuildDependencies& dialog_pause_build_dependencies() noexcept {
  return build_dependencies;
}

void reset_dialog_pause_build_dependencies() noexcept {
  build_dependencies = kDefaultBuildDependencies;
}

std::uint32_t __fastcall initialize_dialog_pause_layout(
    void* receiver, void*) noexcept {
  auto& hooks = dependencies;

  store_byte(receiver, 0x10U, 0xFFU);
  store_byte(receiver, 0x3CU, 0xFFU);

  const auto first_action_address = kActionRecordBase +
      load_value(receiver, 0x0CU) * kActionRecordStride;
  store_value(receiver, 0x04U, first_action_address);
  const auto second_action_address = kActionRecordBase +
      load_value(receiver, 0x38U) * kActionRecordStride;
  store_value(receiver, 0x30U, second_action_address);

  const auto first_unit = hooks.find_unit_index(
      reinterpret_cast<const std::uint16_t*>(
          static_cast<std::uintptr_t>(first_action_address)), nullptr);
  store_byte(receiver, 0x11U, first_unit);
  const auto second_unit = hooks.find_unit_index(
      reinterpret_cast<const std::uint16_t*>(
          static_cast<std::uintptr_t>(second_action_address)), nullptr);
  store_byte(receiver, 0x3DU, second_unit);

  if (first_unit == 0xFFU || second_unit == 0xFFU) return 0U;

  const auto first_unit_address = kUnitRecordBase +
      static_cast<std::uint32_t>(first_unit) * kUnitRecordStride;
  store_value(receiver, 0x08U, first_unit_address);
  const auto second_unit_address = kUnitRecordBase +
      static_cast<std::uint32_t>(second_unit) * kUnitRecordStride;
  store_value(receiver, 0x34U, second_unit_address);

  const auto* const layout = window_layout_object_4b4250();
  const auto signed_width = as_signed(hooks.width_455e44(layout, nullptr));
  const auto signed_height = as_signed(hooks.height_455e6b(layout, nullptr));
  const auto cell_columns = static_cast<std::uint8_t>(
      truncating_signed_divide(signed_width, 0x30U));
  const auto cell_rows = static_cast<std::uint8_t>(
      truncating_signed_divide(signed_height, 0x30U));
  store_byte(receiver, 0x5CU, cell_columns);
  store_byte(receiver, 0x5DU, cell_rows);

  constexpr std::uint8_t kPauseColumns = 0x0DU;
  constexpr std::uint8_t kPauseRows = 0x08U;
  store_byte(receiver, 0x62U, kPauseColumns);
  store_byte(receiver, 0x63U, kPauseRows);
  const auto pause_x = static_cast<std::uint8_t>(as_signed(
      static_cast<std::uint32_t>(cell_columns) - kPauseColumns) / 2);
  const auto pause_y = static_cast<std::uint8_t>(as_signed(
      static_cast<std::uint32_t>(cell_rows) - kPauseRows) / 2);
  store_byte(receiver, 0x5EU, pause_x);
  store_byte(receiver, 0x5FU, pause_y);
  store_byte(receiver, 0x60U, static_cast<std::uint8_t>(
      static_cast<std::uint32_t>(pause_x) + kPauseColumns));
  store_byte(receiver, 0x61U, static_cast<std::uint8_t>(
      static_cast<std::uint32_t>(pause_y) + kPauseRows));

  const auto left = wrapping_subtract(
      truncating_signed_half(signed_width), 0x138U);
  store_value(receiver, 0x68U, as_unsigned(left));
  const auto right = wrapping_add(as_unsigned(left), 0x270U);
  store_value(receiver, 0x6CU, as_unsigned(right));
  const auto top = wrapping_subtract(
      truncating_signed_half(signed_height), 0x88U);
  store_value(receiver, 0x70U, as_unsigned(top));
  const auto bottom = wrapping_add(as_unsigned(top), 0x180U);
  store_value(receiver, 0x74U, as_unsigned(bottom));

  store_value(receiver, 0x78U, as_unsigned(left));
  store_value(receiver, 0x7CU, as_unsigned(right));

  const auto inner_left = wrapping_add(as_unsigned(left), 0x18U);
  store_value(receiver, 0x14U, as_unsigned(inner_left));
  const auto inner_top = wrapping_add(as_unsigned(top), 0x18U);
  store_value(receiver, 0x18U, as_unsigned(inner_top));
  const auto inner_right = wrapping_subtract(as_unsigned(right), 0x58U);
  store_value(receiver, 0x40U, as_unsigned(inner_right));
  const auto inner_bottom = wrapping_subtract(as_unsigned(bottom), 0x68U);
  store_value(receiver, 0x44U, as_unsigned(inner_bottom));

  const auto text_right = wrapping_add(as_unsigned(inner_left), 0x60U);
  store_value(receiver, 0x1CU, as_unsigned(text_right));
  const auto text_bottom = wrapping_add(as_unsigned(inner_top), 8U);
  store_value(receiver, 0x20U, as_unsigned(text_bottom));
  const auto mirror_left = wrapping_subtract(as_unsigned(inner_right), 0x160U);
  store_value(receiver, 0x48U, as_unsigned(mirror_left));
  const auto mirror_top = wrapping_add(as_unsigned(inner_bottom), 8U);
  store_value(receiver, 0x4CU, as_unsigned(mirror_top));

  const auto centered_left = wrapping_add(
      as_unsigned(left), (as_unsigned(right) - as_unsigned(left)) >> 1U);
  const auto center_x = wrapping_subtract(as_unsigned(centered_left), 0x90U);
  store_value(receiver, 0x24U, as_unsigned(center_x));
  store_value(receiver, 0x50U, as_unsigned(
      wrapping_add(as_unsigned(center_x), 0xC0U)));
  store_value(receiver, 0x28U, 0x60U);
  store_value(receiver, 0x54U, 0x60U);

  const auto centered_top = wrapping_add(
      as_unsigned(top), (as_unsigned(bottom) - as_unsigned(top)) >> 1U);
  const auto center_y = wrapping_subtract(as_unsigned(centered_top), 0x30U);
  store_value(receiver, 0x80U, as_unsigned(center_y));

  store_value(receiver, 0x2CU, hooks.byte_mask_is_set(
      reinterpret_cast<const void*>(
          static_cast<std::uintptr_t>(first_unit_address)), nullptr, 8U));
  store_value(receiver, 0x58U, hooks.byte_mask_is_set(
      reinterpret_cast<const void*>(
          static_cast<std::uintptr_t>(second_unit_address)), nullptr, 8U));
  store_value(receiver, 0x84U, 0U);
  return 1U;
}

void __fastcall finalize_dialog_pause_layout(
    void* receiver, void*) noexcept {
  auto& hooks = finalize_dependencies;
  auto* const first_image = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(load_value(receiver, 0x08U)));
  auto* const second_image = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(load_value(receiver, 0x34U)));
  auto* const second_action = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(load_value(receiver, 0x30U)));

  hooks.refresh_image(
      first_image, nullptr, load_value(receiver, 0x2CU));
  hooks.refresh_image(
      second_image, nullptr, load_value(receiver, 0x58U));
  store_value(receiver, 0U, 0U);
  hooks.hold_cursor(0x1EU);
  hooks.refresh_map(window_layout_object_4b4250(), nullptr);
  (void)hooks.forward_audio(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(kCdAudioState)),
      nullptr, load_byte(receiver, 0x64U));

  if (hooks.is_record_byte_zero(second_image, nullptr) == 0U) return;

  const auto secondary_delta = load_value(receiver, 0x84U);
  hooks.draw_unit_card(
      load_byte(receiver, 0x3DU), load_byte(receiver, 0x11U),
      0, 0, secondary_delta, 0U, 0U, 1);
  const auto digit = static_cast<std::uint32_t>(
      hooks.record_byte(second_action, nullptr));
  hooks.set_action_digit(
      second_action, nullptr, digit + secondary_delta, 1);
}

void __fastcall build_dialog_pause_pair(
    void* receiver, void*, std::uint32_t first_action,
    std::uint32_t second_action) noexcept {
  auto& hooks = build_dependencies;
  auto first_index = first_action;
  auto second_index = second_action;

  if (hooks.action_record_is_clear(first_index) != 0U) {
    first_index = second_action;
    second_index = first_action;
  } else if (hooks.action_record_is_clear(second_index) == 0U) {
    const auto first_action_address = kActionRecordBase +
        first_index * kActionRecordStride;
    const auto unit_index = hooks.find_unit_index(
        reinterpret_cast<const std::uint16_t*>(
            static_cast<std::uintptr_t>(first_action_address)),
        nullptr);
    const auto unit_address = kUnitRecordBase +
        static_cast<std::uint32_t>(unit_index) * kUnitRecordStride;
    if (hooks.record_is_below_class_limit(
            reinterpret_cast<const void*>(
                static_cast<std::uintptr_t>(unit_address)),
            nullptr) != 0U) {
      first_index = second_action;
      second_index = first_action;
    }
  }

  store_value(receiver, 0x0CU, first_index);
  store_value(receiver, 0x38U, second_index);
  const auto initialized = hooks.initialize_layout(receiver, nullptr);
  store_value(receiver, 0x00U, initialized);
  if (initialized == 0U) return;

  hooks.run_transition(receiver, nullptr);
  store_byte(receiver, 0x12U, 1U);
  store_byte(receiver, 0x3EU, 3U);
  hooks.refresh_image(
      reinterpret_cast<void*>(
          static_cast<std::uintptr_t>(load_value(receiver, 0x08U))),
      nullptr, 1U);
  hooks.refresh_image(
      reinterpret_cast<void*>(
          static_cast<std::uintptr_t>(load_value(receiver, 0x34U))),
      nullptr, 0U);
}

}  // namespace caocao::native
