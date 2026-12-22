#include <caocao/native/action_validation.hpp>

#include <caocao/native/action_range.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/tile_lookup.hpp>

namespace caocao::native {
namespace {

constexpr std::uint32_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kActionRecordBase = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;

// The native executable stores these narrow diagnostic strings as GBK.
constexpr char kInvalidState[] =
    "\xB2\xBB\xC4\xDC\xD4\xDA\xD5\xE2\xC0\xEF\xCA\xB9\xD3\xC3\xA1\xA3";
constexpr char kInvalidFriendlyTarget[] =
    "\xB2\xBB\xC4\xDC\xB6\xD4\xCE\xD2\xB7\xBD\xB2\xBF\xB6\xD3\xCA\xB9"
    "\xD3\xC3\xA1\xA3";

using RawProjectedField = std::uint32_t(__fastcall*)(
    const void*, void*) noexcept;
using RawMessage = std::uint32_t(__cdecl*)(
    std::int32_t, const char*) noexcept;

const void* address_pointer(std::uint32_t address) noexcept {
  return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(address));
}

uintptr_t pointer_value(const void* pointer) noexcept {
  return reinterpret_cast<std::uintptr_t>(pointer);
}

std::uint8_t __fastcall default_unit_state(
    const void* object, void*) noexcept {
  return field_u8_default_unit_status(object);
}

std::uint32_t __fastcall default_unit_action_index(
    const void* object, void*) noexcept {
  return field_u32_add_available_actions(object);
}

std::uintptr_t __fastcall default_target_small_record(
    const void* object, void*) noexcept {
  return pointer_offset_default_coordinates(object);
}

std::uint8_t default_target_action_code(const void* record) noexcept {
  return action_code_at_tile(
      static_cast<const std::uint8_t*>(record));
}

std::uint32_t default_first_action_group(std::uint32_t value) noexcept {
  return first_range_is_enabled(value);
}

std::uint32_t default_editable_key_group(std::uint32_t value) noexcept {
  return editable_key(value);
}

std::uint32_t default_second_action_group(std::uint32_t value) noexcept {
  return second_range_is_enabled(value);
}

std::uint32_t default_selection_key_group(std::uint32_t value) noexcept {
  return selection_key(value);
}

std::uint32_t default_message(
    std::int32_t level, const char* format) noexcept {
  return reinterpret_cast<RawMessage>(
      static_cast<std::uintptr_t>(0x0042F699U))(level, format);
}

std::uint32_t default_target_range(
    std::uint8_t action, std::uint32_t target) noexcept {
  return action_target_range(action, target);
}

std::uint32_t __fastcall default_unit_field_action_validation_slot_1(
    const void* object, void*) noexcept {
  return field_u32_default_attack_value(object);
}

std::uint32_t __fastcall default_unit_field_action_validation_slot_2(
    const void* object, void*) noexcept {
  return field_u32_default_movement_value(object);
}

std::uint32_t __fastcall default_projected_field_5(
    const void* object, void*) noexcept {
  return reinterpret_cast<RawProjectedField>(
      static_cast<std::uintptr_t>(0x0040721BU))(object, nullptr);
}

std::uint32_t __fastcall default_projected_field_6(
    const void* object, void*) noexcept {
  return reinterpret_cast<RawProjectedField>(
      static_cast<std::uintptr_t>(0x0040724AU))(object, nullptr);
}

std::uint32_t __fastcall default_target_mask_is_set(
    const void* object, void*, std::uint32_t mask) noexcept {
  return byte_mask_is_set(object, mask);
}

std::uint32_t __fastcall default_target_record_mask(
    const void* object, void*, std::uint32_t mask) noexcept {
  return test_record_bits_1e(
      static_cast<const std::uint8_t*>(object), mask);
}

std::uint8_t __fastcall default_target_byte_1e(
    const void* object, void*) noexcept {
  return field_u8_default_field_1e(object);
}

std::uint32_t __fastcall default_target_byte_05_is_zero(
    const void* object, void*) noexcept {
  return byte_is_zero(object);
}

constexpr ActionValidationDependencies kDefaultDependencies = {
    &default_unit_state,
    &default_unit_action_index,
    &default_target_small_record,
    &default_target_action_code,
    &default_first_action_group,
    &default_editable_key_group,
    &default_second_action_group,
    &default_selection_key_group,
    &default_message,
    &default_target_range,
    &default_unit_field_action_validation_slot_1,
    &default_unit_field_action_validation_slot_2,
    &default_projected_field_5,
    &default_projected_field_6,
    &default_target_record_mask,
    &default_target_mask_is_set,
    &default_target_byte_1e,
    &default_target_byte_05_is_zero,
};

ActionValidationDependencies dependencies = kDefaultDependencies;

const void* unit_record(std::uint8_t unit) noexcept {
  return address_pointer(
      kUnitRecordBase + static_cast<std::uint32_t>(unit) * kUnitRecordStride);
}

}  // namespace

ActionValidationDependencies& action_validation_dependencies() noexcept {
  return dependencies;
}

void reset_action_validation_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl validate_action_target(
    std::uint8_t action, std::uint8_t unit, std::uint8_t target,
    std::int32_t show_message) noexcept {
  auto& hooks = action_validation_dependencies();
  std::uint32_t result = 1;
  const auto* const acting_record = unit_record(unit);
  const auto* const target_record = unit_record(target);
  const bool allow_state_checks =
      hooks.unit_state(acting_record, nullptr) != 7U;
  const auto action_index = hooks.unit_action_index(acting_record, nullptr);
  const auto* const action_record = address_pointer(
      kActionRecordBase + action_index * kActionRecordStride);

  switch (action) {
    case 0x00:
    case 0x01:
    case 0x02:
    case 0x03:
    case 0x04: {
      const auto* const entry =
          reinterpret_cast<const void*>(hooks.target_small_record(
              target_record, nullptr));
      if (hooks.first_action_group(hooks.target_action_code(entry)) == 0U) {
        if (show_message != 0) (void)hooks.message(2, kInvalidState);
        result = 0;
      }
      break;
    }
    case 0x05:
    case 0x06:
    case 0x07:
    case 0x08:
    case 0x09: {
      const auto* const entry =
          reinterpret_cast<const void*>(hooks.target_small_record(
              target_record, nullptr));
      if (hooks.editable_key_group(hooks.target_action_code(entry)) == 0U) {
        if (show_message != 0) (void)hooks.message(2, kInvalidState);
        result = 0;
      }
      break;
    }
    case 0x0A:
    case 0x0B:
    case 0x0C:
    case 0x0D:
    case 0x0E: {
      const auto* const entry =
          reinterpret_cast<const void*>(hooks.target_small_record(
              target_record, nullptr));
      if (hooks.second_action_group(hooks.target_action_code(entry)) == 0U) {
        if (show_message != 0) (void)hooks.message(2, kInvalidState);
        result = 0;
      }
      break;
    }
    case 0x0F:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13: {
      const auto* const entry =
          reinterpret_cast<const void*>(hooks.target_small_record(
              target_record, nullptr));
      if (hooks.selection_key_group(hooks.target_action_code(entry)) == 0U) {
        if (show_message != 0) (void)hooks.message(2, kInvalidState);
        result = 0;
      }
      break;
    }
    case 0x14:
      if (allow_state_checks) {
        const auto unit_value =
            hooks.unit_field_action_validation_dependencies_slot_1(acting_record, nullptr);
        const auto projected_value =
            hooks.projected_field_5(action_record, nullptr);
        if (unit_value == projected_value) result = 0;
      }
      break;
    case 0x16:
      if (allow_state_checks) {
        const auto unit_value =
            hooks.unit_field_action_validation_dependencies_slot_2(acting_record, nullptr);
        const auto projected_value =
            hooks.projected_field_6(action_record, nullptr);
        if (unit_value == projected_value) result = 0;
      }
      break;
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1A:
    case 0x1B:
    case 0x1C:
    case 0x1D:
    case 0x1E:
      if (allow_state_checks &&
          hooks.target_range(action, target) == 2U) {
        result = 0;
      }
      break;
    case 0x1F:
    case 0x20:
      if (allow_state_checks &&
          hooks.target_record_mask(target_record, nullptr, 0x08U) != 0U) {
        result = 0;
      }
      break;
    case 0x21:
    case 0x22:
      if (allow_state_checks &&
          hooks.target_record_mask(target_record, nullptr, 0x10U) != 0U) {
        result = 0;
      }
      break;
    case 0x23:
    case 0x24:
      if (allow_state_checks &&
          hooks.target_record_mask(target_record, nullptr, 0x02U) != 0U) {
        result = 0;
      }
      break;
    case 0x25:
      if (allow_state_checks &&
          hooks.target_record_mask(target_record, nullptr, 0x04U) != 0U) {
        result = 0;
      }
      break;
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2A:
    case 0x2B: {
      if (allow_state_checks) {
        const auto target_value =
            hooks.unit_field_action_validation_dependencies_slot_1(target_record, nullptr);
        const auto target_index =
            hooks.unit_action_index(target_record, nullptr);
        const auto* const target_action_record = address_pointer(
            kActionRecordBase + target_index * kActionRecordStride);
        if (target_value ==
            hooks.projected_field_5(target_action_record, nullptr)) {
          result = 0;
        }
      }
      break;
    }
    case 0x2C:
    case 0x2D: {
      if (allow_state_checks) {
        const auto target_value =
            hooks.unit_field_action_validation_dependencies_slot_2(target_record, nullptr);
        const auto target_index =
            hooks.unit_action_index(target_record, nullptr);
        const auto* const target_action_record = address_pointer(
            kActionRecordBase + target_index * kActionRecordStride);
        if (target_value ==
            hooks.projected_field_6(target_action_record, nullptr)) {
          result = 0;
        }
      }
      break;
    }
    case 0x2E:
    case 0x2F:
      if (allow_state_checks &&
          hooks.target_byte_1e(target_record, nullptr) == 0U) {
        result = 0;
      }
      break;
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x36:
    case 0x37:
    case 0x38:
      if (allow_state_checks && hooks.target_range(action, target) > 3U) {
        result = 0;
      }
      break;
    case 0x39:
      if (unit == target) {
        if (show_message != 0) {
          (void)hooks.message(2, kInvalidFriendlyTarget);
        }
        result = 0;
      } else if (allow_state_checks &&
                 hooks.target_mask_is_set(target_record, nullptr, 4U) == 0U &&
                 hooks.target_mask_is_set(target_record, nullptr, 2U) == 0U) {
        result = 0;
      } else if (allow_state_checks &&
                 hooks.target_byte_05_is_zero(target_record, nullptr) != 0U) {
        result = 0;
      }
      break;
    case 0x3D:
      if (allow_state_checks && hooks.target_range(0x35U, target) > 3U) {
        result = 0;
      }
      break;
    default:
      break;
  }
  return result;
}

}  // namespace caocao::native
