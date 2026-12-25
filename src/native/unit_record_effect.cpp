#include <caocao/native/unit_record_effect.hpp>

#include <caocao/native/action_data_loading.hpp>
#include <caocao/native/action_growth_row.hpp>
#include <caocao/native/action_record_average_level.hpp>
#include <caocao/native/action_value_display.hpp>
#include <caocao/native/draw_state_wrappers.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/progress_resource_loading.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kActionRecordLimit = 0x200U;
constexpr std::uint32_t kProgressThreshold = 0x32U;

bool __cdecl default_configuration_is_clear(std::uint32_t index) noexcept {
  return action_record_configuration_is_clear(index);
}

void* __fastcall default_read_coordinate(
    void* action_record, void* unused_edx, std::uint8_t* output,
    std::uint32_t selector) noexcept {
  (void)unused_edx;
  const auto* const record = static_cast<const std::uint8_t*>(action_record);
  const auto offset = static_cast<std::size_t>(selector & 0xFFU) * 3U + 0x2EU;
  output[0] = record[offset];
  output[1] = record[offset + 1U];
  output[2] = record[offset + 2U];
  return output;
}

void __fastcall default_clear_direction(
    void* action_record, void* unused_edx, std::uint32_t selector) noexcept {
  (void)unused_edx;
  store_indexed_triplet_default_store(
      action_record, selector, 0xFFU, 0xFFU, 0xFFU);
}

void __fastcall default_update_gauge(
    void* gauge_state, void* unused_edx,
    std::uint32_t packed_coordinate) noexcept {
  (void)insert_triplet(gauge_state, unused_edx, packed_coordinate);
}

void __fastcall default_set_configuration(
    void* action_record, void* unused_edx, std::uint32_t value) noexcept {
  (void)unused_edx;
  store_u8_default_store_state(action_record, value);
}

std::uint32_t __cdecl default_read_amount() noexcept {
  return average_action_record_level();
}

std::uint32_t __cdecl default_add_clamped(
    std::uint32_t value, std::uint32_t amount,
    std::uint32_t limit) noexcept {
  return signed_saturating_sum(value, amount, limit);
}

std::uint32_t __cdecl default_subtract_clamped(
    std::uint32_t value, std::uint32_t amount) noexcept {
  return unsigned_saturating_subtract(value, amount);
}

void* __fastcall default_select_image(
    void* image_context, void* unused_edx) noexcept {
  (void)unused_edx;
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      container_initial_probe(image_context)));
}

void __cdecl default_format_text(
    void* format, std::uint32_t zero, void* output) noexcept {
  (void)load_progress_resource(
      static_cast<const char*>(format), static_cast<std::int32_t>(zero), output);
}

void __cdecl default_append_identifier(
    void* output, std::uint32_t index, std::uint32_t zero) noexcept {
  auto* const output_bytes = static_cast<std::uint8_t*>(output);
  (void)decode_unit_record(
      differential_action_record(index), static_cast<std::uint16_t>(index),
      output_bytes + static_cast<std::size_t>(index) * 0x20U,
      static_cast<std::int32_t>(zero));
}

std::uint8_t __fastcall default_read_class(
    void* action_record, void* unused_edx) noexcept {
  (void)unused_edx;
  return record_byte_2b(static_cast<const std::uint8_t*>(action_record));
}

void __fastcall default_reset_status(
    void* action_record, void* unused_edx, std::uint32_t value) noexcept {
  (void)unused_edx;
  store_u8_invoke_slot_9(action_record, value);
}

void __fastcall default_store_amount(
    void* action_record, void* unused_edx, std::uint32_t value) noexcept {
  (void)add_action_progress(
      action_record, unused_edx, static_cast<std::uint8_t>(value), 0);
}

void __fastcall default_store_class(
    void* action_record, void* unused_edx, std::uint32_t value) noexcept {
  (void)unused_edx;
  store_u8_invoke_slot_8(action_record, value);
}

void __fastcall default_set_growth_availability(
    void* action_record, void* unused_edx, std::uint32_t selector,
    std::uint32_t enabled) noexcept {
  prepare_action_growth_row(
      action_record, unused_edx, selector, static_cast<std::int32_t>(enabled));
}

constexpr UnitRecordEffectDependencies kDefaultDependencies = {
    &default_configuration_is_clear,
    &default_read_coordinate,
    &default_clear_direction,
    &default_update_gauge,
    &default_set_configuration,
    &default_read_amount,
    &default_add_clamped,
    &default_subtract_clamped,
    &default_select_image,
    &default_format_text,
    &default_append_identifier,
    &default_read_class,
    &default_reset_status,
    &default_store_amount,
    &default_store_class,
    &default_set_growth_availability,
};

UnitRecordEffectDependencies dependencies = kDefaultDependencies;

std::uint32_t pack_coordinate(
    const std::array<std::uint8_t, 3>& bytes) noexcept {
  return static_cast<std::uint32_t>(bytes[0]) |
      (static_cast<std::uint32_t>(bytes[1]) << 8U) |
      (static_cast<std::uint32_t>(bytes[2]) << 16U);
}

}  // namespace

UnitRecordEffectDependencies& unit_record_effect_dependencies() noexcept {
  return dependencies;
}

void reset_unit_record_effect_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl apply_unit_record_effect(
    std::uint32_t action_index, std::int32_t operation,
    std::uint32_t value) noexcept {
  if (action_index >= kActionRecordLimit) return;

  auto& hooks = dependencies;
  auto* const action_record = differential_action_record(action_index);
  const auto record_bits = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(action_record));
  if (operation == 0xFFFF || operation == 0xFF) {
    if (hooks.configuration_is_clear(action_index)) {
      std::array<std::array<std::uint8_t, 3>, 3> coordinates{};
      for (std::uint32_t selector = 0U; selector < 3U; ++selector) {
        (void)hooks.read_coordinate(
            action_record, nullptr, coordinates[selector].data(), selector);
      }
      for (std::uint32_t selector = 0U; selector < 3U; ++selector) {
        hooks.clear_direction(
            action_record, nullptr,
            (record_bits & 0xFFFFFF00U) | (selector & 0xFFU));
      }
      for (const auto& coordinate : coordinates) {
        hooks.update_gauge(
            reinterpret_cast<void*>(0x004B0770U), nullptr,
            pack_coordinate(coordinate));
      }
    }
    hooks.set_configuration(action_record, nullptr, 0xFFU);
    return;
  }

  if (operation != 0 || hooks.configuration_is_clear(action_index)) return;

  auto amount = hooks.read_amount() & 0xFFU;
  amount = value <= kProgressThreshold
      ? hooks.add_clamped(amount, value, kProgressThreshold)
      : hooks.subtract_clamped(amount, value - kProgressThreshold);
  if (amount < 1U) amount = 1U;

  auto* const image = hooks.select_image(
      reinterpret_cast<void*>(0x004AE4C8U), nullptr);
  hooks.format_text(
      reinterpret_cast<void*>(0x0048BB60U), 0U, image);
  auto* const identified_image = hooks.select_image(
      reinterpret_cast<void*>(0x004AE4C8U), nullptr);
  hooks.append_identifier(identified_image, action_index, 0U);

  auto action_class = hooks.read_class(action_record, nullptr);
  if (action_class <= 0x26U) {
    const auto adjustment = amount >= 0x1EU
        ? std::uint8_t{2U}
        : static_cast<std::uint8_t>(amount >= 0x0FU ? 1U : 0U);
    action_class = static_cast<std::uint8_t>(action_class + adjustment);
  }

  hooks.reset_status(action_record, nullptr, 0U);
  hooks.store_amount(action_record, nullptr, amount);
  hooks.store_class(action_record, nullptr, action_class);
  hooks.set_growth_availability(action_record, nullptr, 0U, 1U);
  hooks.set_growth_availability(action_record, nullptr, 1U, 1U);
  hooks.set_configuration(action_record, nullptr, 0U);
}

}  // namespace caocao::native
