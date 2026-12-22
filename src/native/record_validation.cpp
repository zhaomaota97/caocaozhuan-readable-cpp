#include <caocao/native/record_validation.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>

namespace caocao::native {
namespace {

constexpr std::uint32_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kSmallRecordBase = 0x004A1140U;
constexpr std::uint32_t kSmallRecordStride = 0x19U;
constexpr std::uint32_t kActionRecordBase = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;
constexpr std::uint32_t kConditionObject = 0x004B3D08U;
constexpr std::uint32_t kMarkerValueBase = 0x004AF4C0U;
constexpr std::uint32_t kMarkerValueStride = 0x46U;

// The executable stores these narrow strings in the GBK code page.
constexpr char kBadWeather[] =
    "\xD4\xDA\xB6\xF1\xC1\xD3\xCC\xEC\xC6\xF8\xCA\xB1\xCE\xDE\xB7\xA8"
    "\xCA\xB9\xD3\xC3\xA1\xA3";
constexpr char kInsufficientHp[] =
    "\xA3\xC8\xA3\xD0\xB2\xBB\xD7\xE3\xA1\xA3";
constexpr char kRequires[] =
    "\xCA\xB9\xD3\xC3%s\xD0\xE8\xD2\xAA%s\xA1\xA3";
constexpr char kOnlyBadWeather[] =
    "\xD6\xBB\xC4\xDC\xD4\xDA\xB6\xF1\xC1\xD3\xCC\xEC\xC6\xF8\xCA\xB1"
    "\xCA\xB9\xD3\xC3\xA1\xA3";
constexpr char kOnlySunny[] =
    "\xD6\xBB\xC4\xDC\xD4\xDA\xC7\xE7\xCC\xEC\xCA\xB1\xCA\xB9\xD3\xC3"
    "\xA1\xA3";
constexpr char kOnlyCloudy[] =
    "\xD6\xBB\xC4\xDC\xD4\xDA\xD2\xF5\xCC\xEC\xCA\xB1\xCA\xB9\xD3\xC3"
    "\xA1\xA3";

const void* address_pointer(std::uint32_t address) noexcept {
  return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(address));
}

const void* small_record_pointer(std::uint8_t index) noexcept {
  return address_pointer(
      kSmallRecordBase + static_cast<std::uint32_t>(index) *
                             kSmallRecordStride);
}

std::uint32_t __fastcall default_object_field_00(
    const void* object, void*) noexcept {
  return field_u32_add_available_actions(object);
}

std::uint32_t __fastcall default_object_field_10(
    const void* object, void*) noexcept {
  return field_u32_default_attack_value(object);
}

std::uint8_t __fastcall default_direction_entry(
    const void* object, void*) noexcept {
  return direction_table_entry(object);
}

std::uint8_t __fastcall default_triple_byte(
    const void* record, void*, std::uint32_t index) noexcept {
  return record_triple_2f(static_cast<const std::uint8_t*>(record), index);
}

std::uint8_t __fastcall default_entry_byte_11(
    const void* object, void*) noexcept {
  return record_byte_11(static_cast<const std::uint8_t*>(object));
}

std::uint8_t __fastcall default_entry_byte_14(
    const void* object, void*) noexcept {
  return record_byte_14(static_cast<const std::uint8_t*>(object));
}

std::uint8_t __fastcall default_entry_byte_15(
    const void* object, void*) noexcept {
  return field_u8_default_item_value(object);
}

std::uint8_t __fastcall default_entry_byte_16(
    const void* object, void*) noexcept {
  return field_u8_default_entry_field_16(object);
}

std::uint8_t __fastcall default_early_state(
    const void* object, void*) noexcept {
  return nested_early_state_flag(object) ? 1U : 0U;
}

std::uintptr_t __fastcall default_identity(
    const void* object, void*) noexcept {
  return pointer_self(object);
}

std::uint32_t __cdecl default_message(
    std::int32_t, const char*, ...) noexcept {
  return 0;
}

const RecordValidationDependencies kDefaultDependencies{
    &default_object_field_00,
    &default_object_field_10,
    &default_direction_entry,
    &record_has_marker,
    &record_marker_value,
    &default_triple_byte,
    &default_entry_byte_11,
    &default_entry_byte_14,
    &default_entry_byte_15,
    &default_entry_byte_16,
    &default_early_state,
    &default_identity,
    &default_message,
};

RecordValidationDependencies dependencies = kDefaultDependencies;

}  // namespace

RecordValidationDependencies& record_validation_dependencies() noexcept {
  return dependencies;
}

void reset_record_validation_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall record_has_marker(
    void* record, void*, std::int32_t marker) noexcept {
  auto& hooks = record_validation_dependencies();
  const auto marker_byte = static_cast<std::uint8_t>(marker);
  for (std::uint8_t index = 0; index < 2; ++index) {
    const auto encoded = hooks.triple_byte(record, nullptr, index);
    if (encoded == 0xFFU) continue;
    const auto* entry = small_record_pointer(encoded);
    if (hooks.early_state(entry, nullptr) == 0U) continue;
    if (hooks.entry_byte_14(entry, nullptr) == marker_byte) return 1;
  }

  const auto encoded = hooks.triple_byte(record, nullptr, 2);
  if (encoded != 0xFFU &&
      hooks.entry_byte_11(small_record_pointer(encoded), nullptr) ==
          marker_byte) {
    return 1;
  }
  return 0;
}

std::uint8_t __fastcall record_marker_value(
    void* record, void*, std::int32_t marker) noexcept {
  auto& hooks = record_validation_dependencies();
  const auto marker_byte = static_cast<std::uint8_t>(marker);
  std::uint8_t result = 0;
  for (std::uint8_t index = 0; index < 2; ++index) {
    const auto encoded = hooks.triple_byte(record, nullptr, index);
    if (encoded == 0xFFU) continue;
    const auto* entry = small_record_pointer(encoded);
    if (hooks.early_state(entry, nullptr) == 0U) continue;
    if (hooks.entry_byte_14(entry, nullptr) == marker_byte) {
      result = hooks.entry_byte_16(entry, nullptr);
    }
  }

  const auto encoded = hooks.triple_byte(record, nullptr, 2);
  if (encoded != 0xFFU) {
    const auto* entry = small_record_pointer(encoded);
    if (hooks.entry_byte_11(entry, nullptr) == marker_byte) {
      result = hooks.entry_byte_15(entry, nullptr);
    }
  }
  return result;
}

std::uint32_t __cdecl validate_record_action(
    std::uint8_t action, std::uint32_t unit,
    std::int32_t show_message) noexcept {
  auto& hooks = record_validation_dependencies();
  const auto unit_index = static_cast<std::uint32_t>(unit & 0xFFU);
  const auto* unit_record = address_pointer(
      kUnitRecordBase + unit_index * kUnitRecordStride);
  const auto action_index = hooks.object_field_00(unit_record, nullptr);
  auto* action_record = const_cast<void*>(address_pointer(
      kActionRecordBase + action_index * kActionRecordStride));

  if (action <= 4U) {
    if (hooks.direction_entry(address_pointer(kConditionObject), nullptr) >=
        2U) {
      if (show_message != 0) {
        (void)hooks.message(2, kBadWeather);
      }
      return 0;
    }
    return 1;
  }

  if (action == 0x3EU) {
    if (hooks.object_field_10(unit_record, nullptr) < 3U) {
      if (show_message != 0) {
        (void)hooks.message(2, kInsufficientHp);
      }
      return 0;
    }
    return 1;
  }

  if (action < 0x40U || action > 0x43U) return 1;

  if (hooks.marker_present(action_record, nullptr, 0x32) == 0U ||
      hooks.marker_value(action_record, nullptr, 0x32) != action) {
    std::uint8_t index = 0;
    while (index < 0x68U) {
      const auto* entry = small_record_pointer(index);
      if (hooks.entry_byte_11(entry, nullptr) == 0x32U &&
          hooks.entry_byte_15(entry, nullptr) == action) {
        break;
      }
      ++index;
    }
    if (show_message != 0) {
      const auto entry_value = hooks.identity(
          small_record_pointer(index), nullptr);
      const auto type_value = hooks.identity(
          address_pointer(kMarkerValueBase +
              static_cast<std::uint32_t>(action) * kMarkerValueStride),
          nullptr);
      (void)hooks.message(
          2, kRequires,
          reinterpret_cast<const char*>(type_value),
          reinterpret_cast<const char*>(entry_value));
    }
    return 0;
  }

  if (action == 0x43U) return 1;
  const auto weather =
      hooks.direction_entry(address_pointer(kConditionObject), nullptr);
  if (action == 0x40U && weather < 2U) {
    if (show_message != 0) (void)hooks.message(2, kOnlyBadWeather);
    return 0;
  }
  if (action == 0x41U && weather != 0U) {
    if (show_message != 0) (void)hooks.message(2, kOnlySunny);
    return 0;
  }
  if (action == 0x42U && weather != 1U) {
    if (show_message != 0) (void)hooks.message(2, kOnlyCloudy);
    return 0;
  }
  return 1;
}

}  // namespace caocao::native
