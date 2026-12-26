#include <caocao/native/action_range.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/scalar_fields.hpp>

namespace caocao::native {
namespace {

constexpr std::uint32_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kActionRecordBase = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;

const void* address_pointer(std::uint32_t address) noexcept {
  return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(address));
}

std::uint32_t __fastcall default_action_record_class(
    const void* object, void*) noexcept {
  return class_from_state(object);
}

std::uint32_t __fastcall default_branch_from_unit(
    const void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  const auto index = *static_cast<const std::uint32_t*>(object);
  const auto* const action_record = address_pointer(
      kActionRecordBase + index * kActionRecordStride);
  return action_range_dependencies().action_record_class(
      action_record, nullptr);
}

std::uint8_t __fastcall default_byte_18(const void* object, void*) noexcept {
  return field_u8_default_field_18(object);
}

std::uint8_t __fastcall default_byte_19(const void* object, void*) noexcept {
  return field_u8_default_field_19(object);
}

std::uint8_t __fastcall default_byte_1a(const void* object, void*) noexcept {
  return field_u8_default_byte_1a(object);
}

std::uint8_t __fastcall default_byte_1b(const void* object, void*) noexcept {
  return field_u8_default_byte_1b(object);
}

std::uint8_t __fastcall default_byte_1c(const void* object, void*) noexcept {
  return field_u8_default_byte_1c(object);
}

std::uint8_t __fastcall default_byte_1d(const void* object, void*) noexcept {
  return field_u8_default_byte_1d(object);
}

constexpr ActionRangeDependencies kDefaultDependencies = {
    &default_action_record_class,
    &default_branch_from_unit,
    &default_byte_18,
    &default_byte_19,
    &default_byte_1a,
    &default_byte_1b,
    &default_byte_1c,
    &default_byte_1d,
};

ActionRangeDependencies dependencies = kDefaultDependencies;

const void* unit_record(std::uint32_t unit) noexcept {
  return address_pointer(
      kUnitRecordBase + (unit & 0xFFU) * kUnitRecordStride);
}

}  // namespace

ActionRangeDependencies& action_range_dependencies() noexcept {
  return dependencies;
}

void reset_action_range_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall action_class_default_action_class(
    const void* record, void*) noexcept {
  auto& hooks = action_range_dependencies();
  const auto* const bytes = static_cast<const std::uint8_t*>(record);
  const auto index =
      static_cast<std::uint32_t>(bytes[0]) |
      (static_cast<std::uint32_t>(bytes[1]) << 8) |
      (static_cast<std::uint32_t>(bytes[2]) << 16) |
      (static_cast<std::uint32_t>(bytes[3]) << 24);
  const auto* action_record = address_pointer(
      kActionRecordBase + index * kActionRecordStride);
  return hooks.action_record_class(action_record, nullptr);
}

std::uint32_t __fastcall range_branch(
    const void* record, void*) noexcept {
  const auto action_class = static_cast<std::uint8_t>(
      action_range_dependencies().branch_from_unit(record, nullptr));
  switch (action_class) {
    case 0x08U:
    case 0x09U:
    case 0x0AU:
    case 0x0BU:
    case 0x12U:
    case 0x13U:
    case 0x14U:
      return 1;
    default:
      return 0;
  }
}

std::uint8_t __cdecl action_target_range(
    std::uint8_t action, std::uint32_t target) noexcept {
  auto& hooks = action_range_dependencies();
  const auto* const record = unit_record(target);
  switch (action) {
    case 0x17:
    case 0x18:
    case 0x31:
    case 0x32:
      return hooks.byte_1b(record, nullptr);
    case 0x19:
    case 0x1A:
    case 0x33:
    case 0x34:
      return hooks.byte_1c(record, nullptr);
    case 0x1B:
    case 0x1C:
    case 0x35:
    case 0x36:
      return hooks.branch_from_unit(record, nullptr) != 0U
                 ? hooks.byte_1a(record, nullptr)
                 : hooks.byte_18(record, nullptr);
    case 0x1D:
    case 0x1E:
    case 0x37:
    case 0x38:
      return hooks.byte_19(record, nullptr);
    case 0x30:
      return hooks.byte_1d(record, nullptr);
    default:
      return 3;
  }
}

}  // namespace caocao::native
