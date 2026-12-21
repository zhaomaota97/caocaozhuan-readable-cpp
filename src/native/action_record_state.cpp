#include <caocao/native/action_record_state.hpp>

#include <caocao/native/game_record.hpp>
#include <caocao/native/record_validation.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kActionRecordBase = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;
constexpr std::int32_t kClassMarker = 0x2BU;

std::uint8_t __fastcall default_record_class(
    const void* record, void*) noexcept {
  return record_byte_2b(static_cast<const std::uint8_t*>(record));
}

std::uint32_t __fastcall default_marker_present(
    void* record, void*, std::int32_t marker) noexcept {
  return record_has_marker_407a09(record, nullptr, marker);
}

std::uint8_t __fastcall default_marker_value(
    void* record, void*, std::int32_t marker) noexcept {
  return record_marker_value_407af2(record, nullptr, marker);
}

std::uint8_t __fastcall default_record_state(
    const void* record, void*) noexcept {
  return configuration_byte_2a(static_cast<const std::uint8_t*>(record));
}

void __fastcall default_store_state(
    void* record, void*, std::uint32_t value) noexcept {
  store_u8_40dfb0(record, value);
}

void* selected_action_record(const std::uint32_t* unit_record) noexcept {
  const auto index = *unit_record;
  return reinterpret_cast<void*>(
      kActionRecordBase + index * kActionRecordStride);
}

constexpr ActionRecordStateDependencies kDefaultDependencies = {
    &default_record_class,
    &default_marker_present,
    &default_marker_value,
    &default_record_state,
    &default_store_state,
    &action_record_special_class_407818,
};

ActionRecordStateDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionRecordStateDependencies& action_record_state_dependencies() noexcept {
  return dependencies;
}

void reset_action_record_state_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint8_t __fastcall action_record_special_class_407818(
    const void* record, void*) noexcept {
  auto& hooks = action_record_state_dependencies();
  const auto action_class = hooks.record_class(record, nullptr);
  if (action_class >= 0x10U && action_class <= 0x11U) return 1;
  if (action_class == 0x2BU) return 4;

  auto* const mutable_record = const_cast<void*>(record);
  if (hooks.marker_present(
          mutable_record, nullptr, kClassMarker) == 0U) {
    return 0;
  }
  return hooks.marker_value(
      mutable_record, nullptr, kClassMarker);
}

std::uint8_t __fastcall action_record_special_class_discarded_43f917(
    const std::uint32_t* unit_record) noexcept {
  auto& hooks = action_record_state_dependencies();
  return hooks.special_class(selected_action_record(unit_record), nullptr);
}

std::uint8_t __fastcall action_record_state_or_invalidate_43f935(
    const std::uint32_t* unit_record) noexcept {
  auto& hooks = action_record_state_dependencies();
  auto* const record = selected_action_record(unit_record);
  const auto state = hooks.record_state(record, nullptr);
  if (state == 0U || state == 0xFFU) return state;
  hooks.store_state(record, nullptr, 0xFFU);
  return 0xFFU;
}

void __fastcall action_set_direction_state_43f98e(
    void* object, void*, std::uint8_t index,
    std::int32_t enabled) noexcept {
  if (index > 5U) return;

  auto* const state = static_cast<std::uint8_t*>(object) + 0x18U + index;
  const auto current = *state;
  const auto mask = enabled != 0 ? 3U : 0U;
  if (current <= 3U) {
    *state = static_cast<std::uint8_t>(
        current == 3U ? (enabled != 0 ? 6U : 0U) : mask);
  } else {
    *state = static_cast<std::uint8_t>(mask + 3U);
  }
}

}  // namespace caocao::native
