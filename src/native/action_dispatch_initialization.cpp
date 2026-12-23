#include <caocao/native/action_dispatch_initialization.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kUnitTableBase = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uintptr_t kActionRecordTableBase = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;
constexpr std::uintptr_t kActionTypeTableBase = 0x004AF4C0U;
constexpr std::uint32_t kActionTypeStride = 0x46U;
constexpr std::uintptr_t kDispatchLinkGlobal = 0x004B5DF0U;

std::uint8_t* __cdecl default_unit_record(std::uint32_t unit_index) noexcept {
  return reinterpret_cast<std::uint8_t*>(
      kUnitTableBase + static_cast<std::uint8_t>(unit_index) *
                           kUnitRecordStride);
}

std::uint32_t __fastcall default_record_index(
    const void* unit, void*) noexcept {
  return field_u32_default_mode(unit);
}

std::uint32_t __fastcall default_class_selector_is_zero(
    const void* unit, void*) noexcept {
  return byte_is_zero(unit);
}

std::uint8_t __fastcall default_unit_status(
    const void* unit, void*) noexcept {
  return field_u8_default_unit_status(unit);
}

std::uint8_t __fastcall default_class_byte(
    const void* action_type, void*) noexcept {
  return configuration_byte_0c(
      static_cast<const std::uint8_t*>(action_type));
}

std::uint8_t __fastcall default_class_branch(
    const void* action_type, void*) noexcept {
  return field_u8_default_branch(action_type);
}

void __fastcall default_fill(
    std::uint8_t* destination, void*, std::uint32_t count,
    std::uint32_t value) noexcept {
  fill_u32(destination, count, value);
}

void __fastcall default_link_global(
    void* destination, void*, std::uint32_t value) noexcept {
  store_u32_default_store_origin_x(destination, value);
}

constexpr ActionDispatchInitializationDependencies kDefaultDependencies = {
    &default_unit_record,
    &default_record_index,
    &default_class_selector_is_zero,
    &default_unit_status,
    &default_class_byte,
    &default_class_branch,
    &default_fill,
    &default_link_global,
};

ActionDispatchInitializationDependencies dependencies =
    kDefaultDependencies;

void store_u8(void* object, std::size_t offset, std::uint8_t value) noexcept {
  static_cast<std::uint8_t*>(object)[offset] = value;
}

void store_u32(void* object, std::size_t offset, std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

void store_pointer(void* object, std::size_t offset, const void* value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

}  // namespace

ActionDispatchInitializationDependencies&
action_dispatch_initialization_dependencies() noexcept {
  return dependencies;
}

void reset_action_dispatch_initialization_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall initialize_action_dispatch_state(
    void* receiver, void*, std::uint8_t action,
    std::uint8_t unit_index) noexcept {
  auto& hooks = action_dispatch_initialization_dependencies();

  store_u32(receiver, 0x4ACU, 0U);
  store_u8(receiver, 0x00U, action);
  store_u8(receiver, 0x01U, unit_index);
  store_u8(receiver, 0x0CU, 0xFFU);

  auto* const unit = hooks.unit_record(unit_index);
  store_pointer(receiver, 0x08U, unit);
  const auto record_index = hooks.record_index(unit, nullptr);
  store_pointer(
      receiver, 0x04U,
      reinterpret_cast<const void*>(kActionRecordTableBase +
                                    record_index * kActionRecordStride));

  const auto class_selector_is_zero =
      hooks.class_selector_is_zero(unit, nullptr) != 0U;
  store_u32(receiver, 0x4A8U,
            class_selector_is_zero || hooks.unit_status(unit, nullptr) == 7U
                ? 1U
                : 0U);

  auto* const action_type = reinterpret_cast<const void*>(
      kActionTypeTableBase + static_cast<std::uint8_t>(action) *
                                 kActionTypeStride);
  store_u8(receiver, 0x2C9U, hooks.class_byte(action_type, nullptr));
  store_u8(receiver, 0x2CAU, hooks.class_branch(action_type, nullptr));
  store_u32(receiver, 0x2D0U, 0U);
  store_u32(receiver, 0x2D4U, 0U);

  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  hooks.fill(bytes + 0x2D8U, nullptr, 0x74U, 0U);
  hooks.fill(bytes + 0x0DU, nullptr, 0x74U, 0xFFU);
  hooks.fill(bytes + 0x84U, nullptr, 0x74U, 0U);
  hooks.fill(bytes + 0x255U, nullptr, 0x74U, 0U);

  hooks.link_global(
      reinterpret_cast<void*>(kDispatchLinkGlobal), nullptr,
      hooks.record_index(unit, nullptr));
}

}  // namespace caocao::native
