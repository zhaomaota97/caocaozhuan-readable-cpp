#include <caocao/native/action_unit_record.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>

#include <array>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kActionRecordBase = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;
constexpr std::uint32_t kActionGate = 0x004B3D08U;
constexpr std::uint32_t kActionQueue = 0x00492F90U;

using RawSuppressed = std::uint8_t (__fastcall*)(void*, void*) noexcept;
using RawQueue = void (__fastcall*)(
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t) noexcept;
using RawDrain = void (__fastcall*)(void*, void*) noexcept;

void* address_pointer(std::uint32_t address) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(address));
}

std::uint32_t load_u32(const void* object) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, object, sizeof(value));
  return value;
}

void store_u32(void* object, std::uint32_t value) noexcept {
  std::memcpy(object, &value, sizeof(value));
}

const std::uint8_t* __cdecl default_unit_record(
    std::uint8_t unit_index) noexcept {
  return static_cast<const std::uint8_t*>(address_pointer(
      kUnitRecordBase +
      static_cast<std::uint32_t>(unit_index) * kUnitRecordStride));
}

std::uint8_t __fastcall default_suppressed(void*, void*) noexcept {
  return reinterpret_cast<RawSuppressed>(
      static_cast<std::uintptr_t>(0x0044F9A0U))(
          address_pointer(kActionGate), nullptr);
}

std::uint8_t __fastcall default_unit_state(
    const void* record, void*) noexcept {
  return static_cast<const std::uint8_t*>(record)[0x0C];
}

std::uint32_t __fastcall default_unit_identity(
    const void* record, void*) noexcept {
  return field_u32_add_available_actions(record);
}

const std::uint8_t* __fastcall default_unit_coordinates(
    const void* record, void*) noexcept {
  return static_cast<const std::uint8_t*>(record) + 6;
}

std::uint8_t* __fastcall default_copy_coordinates(
    std::uint8_t* destination, void*,
    const std::uint8_t* source) noexcept {
  return copy_record_prefix(destination, source);
}

void __fastcall default_queue_notification(
    void* queue, void*, std::uint32_t identity, std::uint32_t x,
    std::uint32_t y) noexcept {
  reinterpret_cast<RawQueue>(
      static_cast<std::uintptr_t>(0x0045B910U))(
          queue, nullptr, identity, x, y);
}

void __fastcall default_drain_notifications(void* receiver, void*) noexcept {
  reinterpret_cast<RawDrain>(
      static_cast<std::uintptr_t>(0x0044C601U))(receiver, nullptr);
}

std::uint8_t __fastcall default_record_is_below_23(
    void* record, void*) noexcept {
  return record_byte_04_is_below_23(
      static_cast<const std::uint8_t*>(record)) ? 1U : 0U;
}

std::uint8_t __fastcall default_action_record_state(
    const std::uint8_t* record, void*) noexcept {
  return configuration_byte_2a(record);
}

constexpr ActionUnitRecordDependencies kDefaultDependencies = {
    &pointer_self,
    &default_unit_record,
    &default_suppressed,
    &default_unit_state,
    &default_unit_identity,
    &default_unit_coordinates,
    &default_copy_coordinates,
    &default_queue_notification,
    &default_drain_notifications,
    &default_record_is_below_23,
    &default_action_record_state,
};

ActionUnitRecordDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionUnitRecordDependencies& action_unit_record_dependencies() noexcept {
  return dependencies;
}

void reset_action_unit_record_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall queue_unit_action_notification(
    void*, void*, std::uint32_t unit_index) noexcept {
  auto& hooks = action_unit_record_dependencies();
  std::array<std::uint8_t, 2> coordinates{};

  (void)hooks.initialize_pair(coordinates.data());
  if (hooks.suppressed(address_pointer(kActionGate), nullptr) != 0U) {
    return;
  }
  const auto* const record =
      hooks.unit_record(static_cast<std::uint8_t>(unit_index));
  if (hooks.unit_state(record, nullptr) != 2U) return;

  const auto identity = hooks.unit_identity(record, nullptr);
  const auto* const source = hooks.unit_coordinates(record, nullptr);
  (void)hooks.copy_coordinates(coordinates.data(), nullptr, source);
  hooks.queue_notification(
      address_pointer(kActionQueue), nullptr, identity,
      coordinates[0], coordinates[1]);
  hooks.drain_notifications(address_pointer(kActionGate), nullptr);
}

void* __fastcall copy_action_unit_record(
    void* destination, void*, const void* source) noexcept {
  auto& hooks = action_unit_record_dependencies();
  auto* const out = static_cast<std::uint8_t*>(destination);
  const auto* const in = static_cast<const std::uint8_t*>(source);

  store_u32(out, load_u32(in));
  (void)hooks.copy_coordinates(out + 6, nullptr, in + 6);
  out[8] = in[8];
  (void)hooks.copy_coordinates(out + 9, nullptr, in + 9);
  out[0x0C] = in[0x0C];
  out[0x0D] = in[0x0D];

  std::uint8_t state = 3U;
  if (hooks.record_is_below_23(out, nullptr) != 0U) {
    const auto action_index = load_u32(out);
    const auto action_address = kActionRecordBase +
        action_index * kActionRecordStride;
    const auto* const action_record =
        static_cast<const std::uint8_t*>(
            address_pointer(action_address));
    if (hooks.action_record_state(
            action_record, nullptr) == 0U) {
      state = 7U;
    }
  }
  out[0x0E] = state;

  out[0x0B] = in[0x0B];
  out[0x0F] = in[0x0F];
  store_u32(out + 0x10, load_u32(in + 0x10));
  store_u32(out + 0x14, load_u32(in + 0x14));
  out[0x18] = in[0x18];
  out[0x19] = in[0x19];
  out[0x1A] = in[0x1A];
  out[0x1B] = in[0x1B];
  out[0x1C] = in[0x1C];
  out[0x1D] = in[0x1D];
  out[0x1E] = in[0x1E];
  store_u32(out + 0x20, load_u32(in + 0x20));
  out[5] = in[5];
  return out;
}

}  // namespace caocao::native
