#include <caocao/native/campaign_transition_initialization.hpp>

#include <caocao/native/action_record_operations.hpp>
#include <caocao/native/action_search.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/map_camera.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kUnitRecordBase4b2c50 = 0x004B2C50U;
constexpr std::uintptr_t kRecordIdentifier4a4790 = 0x004A4790U;
constexpr std::uintptr_t kActionIdentifier4a1b68 = 0x004A1B68U;
constexpr std::uintptr_t kPrimaryIdentifier4a2468 = 0x004A2468U;
constexpr std::uintptr_t kScanRecordBase4a1140 = 0x004A1140U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kScanRecordStride = 0x19U;

std::uint16_t coordinate_storage_4b2c18 = 0U;
std::uint32_t object_storage_4b2c0c = 0U;
std::uint32_t object_storage_4b2c04 = 0U;
std::uint32_t record_storage_4b2c14 = 0U;
std::uint8_t flag_storage_4b2c10 = 0U;
std::uint32_t flag_storage_4b2c08 = 0U;

std::uint8_t __fastcall default_lookup(
    const std::uint16_t* identifier, void*) noexcept {
  return find_unit_by_record_identity_477adc(identifier, nullptr);
}

const std::uint8_t* __fastcall default_coordinates(
    const void* record, void*) noexcept {
  return reinterpret_cast<const std::uint8_t*>(
      pointer_offset_403360(record));
}

void* __fastcall default_copy_coordinates(
    void* destination, void*, const std::uint8_t* source) noexcept {
  return copy_record_prefix(static_cast<std::uint8_t*>(destination), source);
}

std::uint32_t __cdecl default_query_resource(
    std::uint32_t identifier) noexcept {
  using Entry = std::uint32_t (__cdecl*)(std::uint32_t);
  return reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0041A284U))(
      identifier);
}

std::uint8_t __fastcall default_record_byte(
    const void* record, void*) noexcept {
  return static_cast<const std::uint8_t*>(record)[0x18U];
}

constexpr CampaignTransitionInitializationDependencies kDefaultDependencies = {
    &default_lookup,
    &default_coordinates,
    &default_copy_coordinates,
    &default_query_resource,
    &default_record_byte,
    &coordinate_storage_4b2c18,
    &object_storage_4b2c0c,
    &object_storage_4b2c04,
    &record_storage_4b2c14,
    &flag_storage_4b2c10,
    &flag_storage_4b2c08,
};

CampaignTransitionInitializationDependencies dependencies =
    kDefaultDependencies;

std::uint32_t unit_record_address(std::uint8_t index) noexcept {
  return static_cast<std::uint32_t>(kUnitRecordBase4b2c50) +
      static_cast<std::uint32_t>(index) * kUnitRecordStride;
}

const void* fixed_pointer(std::uintptr_t address) noexcept {
  return reinterpret_cast<const void*>(address);
}

}  // namespace

CampaignTransitionInitializationDependencies&
campaign_transition_initialization_dependencies() noexcept {
  return dependencies;
}

void reset_campaign_transition_initialization_dependencies() noexcept {
  coordinate_storage_4b2c18 = 0U;
  object_storage_4b2c0c = 0U;
  object_storage_4b2c04 = 0U;
  record_storage_4b2c14 = 0U;
  flag_storage_4b2c10 = 0U;
  flag_storage_4b2c08 = 0U;
  dependencies = kDefaultDependencies;
}

void __cdecl initialize_campaign_transition_434f84() noexcept {
  auto& hooks = campaign_transition_initialization_dependencies();

  const auto record_index = hooks.find_unit_477adc(
      static_cast<const std::uint16_t*>(fixed_pointer(kRecordIdentifier4a4790)),
      nullptr);
  *hooks.record_4b2c14 = unit_record_address(record_index);

  const auto action_index = hooks.find_unit_477adc(
      static_cast<const std::uint16_t*>(fixed_pointer(kActionIdentifier4a1b68)),
      nullptr);
  *hooks.object_4b2c0c = unit_record_address(action_index);

  const auto primary_index = hooks.find_unit_477adc(
      static_cast<const std::uint16_t*>(fixed_pointer(kPrimaryIdentifier4a2468)),
      nullptr);
  *hooks.object_4b2c04 = unit_record_address(primary_index);

  const auto* const record = reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(*hooks.record_4b2c14));
  (void)hooks.copy_coordinates_4065a0(
      hooks.coordinate_4b2c18, nullptr,
      hooks.coordinates_403360(record, nullptr));

  *hooks.flag_4b2c10 = 0U;
  *hooks.flag_4b2c08 = 1U;
  for (std::uint8_t identifier = 0U; identifier < 3U; ++identifier) {
    if (hooks.query_resource_41a284(identifier) != 0U) {
      ++*hooks.flag_4b2c10;
    }
  }

  for (std::uint8_t index = 0U; index <= 0x67U; ++index) {
    const auto* const scan_record = fixed_pointer(
        kScanRecordBase4a1140 +
        static_cast<std::uint32_t>(index) * kScanRecordStride);
    if (hooks.record_byte_18_409600(scan_record, nullptr) != 0U &&
        hooks.query_resource_41a284(
            static_cast<std::uint32_t>(index) + 3U) == 0U) {
      *hooks.flag_4b2c08 = 0U;
      return;
    }
  }
}

}  // namespace caocao::native
