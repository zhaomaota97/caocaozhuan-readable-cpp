#include <caocao/native/unit_record_commands.hpp>

#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/loyalty_gauge_animation.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kUnitRecord = 0x004B0770U;

void* unit_record() noexcept {
  return reinterpret_cast<void*>(kUnitRecord);
}

std::uint32_t __fastcall default_read_selector(
    void* command_stream, void* unused_edx,
    std::uint32_t selector) noexcept {
  return select_packed_value(command_stream, unused_edx, selector);
}

bool __cdecl default_mode_is_current() noexcept {
  return configuration_byte_is_three();
}

void __cdecl default_apply_effect(
    std::uint32_t first, std::int32_t second,
    std::uint32_t third) noexcept {
  using RawEntry = void(__cdecl*)(
      std::uint32_t, std::int32_t, std::uint32_t);
  reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x0040C28CU))(first, second, third);
}

void __fastcall default_store_clamped_value(
    void* record, void*, std::uint32_t value) noexcept {
  store_clamped_u32(record, value);
}

void __fastcall default_add_to_clamped_value(
    void* record, void*, std::uint32_t value) noexcept {
  add_to_clamped_value(record, value);
}

void __fastcall default_subtract_from_clamped_value(
    void* record, void*, std::uint32_t value) noexcept {
  subtract_from_clamped_value(record, value);
}

void __fastcall default_set_configuration_byte_06(
    void* record, void*, std::uint32_t value) noexcept {
  set_configuration_byte_06(
      static_cast<std::uint8_t*>(record), value);
}

void __fastcall default_set_configuration_byte_12(
    void* record, void*, std::uint32_t value) noexcept {
  set_configuration_byte_12(
      static_cast<std::uint8_t*>(record), value);
}

void __fastcall default_add_loyalty(
    void* record, void*, std::uint32_t value) noexcept {
  animate_loyalty_gauge(
      record, nullptr, static_cast<std::uint8_t>(value));
}

void __fastcall default_subtract_loyalty(
    void* record, void*, std::uint32_t value) noexcept {
  animate_loyalty_gauge_decrease(
      record, nullptr, static_cast<std::uint8_t>(value));
}

constexpr UnitRecordCommandDependencies kDefaultDependencies = {
    &default_read_selector,
    &default_mode_is_current,
    &default_apply_effect,
    &default_store_clamped_value,
    &default_add_to_clamped_value,
    &default_subtract_from_clamped_value,
    &default_set_configuration_byte_06,
    &default_set_configuration_byte_12,
    &default_add_loyalty,
    &default_subtract_loyalty,
};

UnitRecordCommandDependencies dependencies = kDefaultDependencies;

std::uint32_t read_selector(
    UnitRecordCommandDependencies& hooks, void* command_stream,
    std::uint32_t selector) noexcept {
  return hooks.read_selector(command_stream, nullptr, selector);
}

}  // namespace

UnitRecordCommandDependencies&
unit_record_command_dependencies() noexcept {
  return dependencies;
}

void reset_unit_record_command_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl apply_unit_effect_command(
    void* command_stream) noexcept {
  auto& hooks = unit_record_command_dependencies();
  const auto first_raw = read_selector(hooks, command_stream, 2U);
  if (static_cast<std::uint16_t>(first_raw) == 0x8000U) return 5U;

  const auto second_raw = read_selector(hooks, command_stream, 0x0EU);
  if (static_cast<std::uint16_t>(second_raw) == 0x8000U) return 5U;

  const auto third_raw = read_selector(hooks, command_stream, 0x3EU);
  if (static_cast<std::uint16_t>(third_raw) == 0x8000U) return 5U;

  const auto first = static_cast<std::uint16_t>(first_raw);
  if (first == 0xFFFFU) return 1U;

  const auto second = static_cast<std::uint16_t>(second_raw) == 0xFFFFU
      ? 0xFFU : static_cast<std::uint16_t>(second_raw);
  const auto third = static_cast<std::uint16_t>(third_raw) == 0xFFFFU
      ? 0U : static_cast<std::uint16_t>(third_raw);

  if (!hooks.mode_is_current()) {
    hooks.apply_effect(
        first, static_cast<std::int32_t>(second), third);
  }
  return 1U;
}

std::uint32_t __cdecl apply_unit_value_command(
    void* command_stream) noexcept {
  auto& hooks = unit_record_command_dependencies();
  const auto operation_raw = read_selector(hooks, command_stream, 0x28U);
  if (static_cast<std::uint16_t>(operation_raw) == 0x8000U) return 5U;

  const auto subtype_raw = read_selector(hooks, command_stream, 0x34U);
  if (static_cast<std::uint16_t>(subtype_raw) == 0x8000U) return 5U;

  const auto value = read_selector(hooks, command_stream, 4U);
  if (value == 0x80000000U) return 5U;

  const auto operation = static_cast<std::uint16_t>(operation_raw);
  const auto subtype = static_cast<std::uint16_t>(subtype_raw);
  auto* const record = unit_record();

  if (operation == 0U) {
    if (subtype == 0U) {
      hooks.store_clamped_value(record, nullptr, value);
    } else if (subtype == 1U) {
      hooks.add_to_clamped_value(record, nullptr, value);
    } else if (subtype == 2U) {
      hooks.subtract_from_clamped_value(record, nullptr, value);
    } else {
      return 5U;
    }
  } else if (operation == 1U) {
    hooks.set_configuration_byte_06(
        record, nullptr, static_cast<std::uint8_t>(value));
  } else if (operation == 2U) {
    const auto byte_value = static_cast<std::uint8_t>(value);
    if (subtype == 0U) {
      if (byte_value < 0x65U) {
        hooks.set_configuration_byte_12(record, nullptr, byte_value);
      }
    } else if (subtype == 1U) {
      hooks.add_loyalty(record, nullptr, byte_value);
    } else if (subtype == 2U) {
      hooks.subtract_loyalty(record, nullptr, byte_value);
    }
  }
  return 1U;
}

}  // namespace caocao::native
