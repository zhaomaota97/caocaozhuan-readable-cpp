#include <caocao/native/campaign_transition_initialization.hpp>

#include <caocao/native/action_record_operations.hpp>
#include <caocao/native/action_search.hpp>
#include <caocao/native/campaign_transition_state.hpp>
#include <caocao/native/configuration_block_access.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/map_camera.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uintptr_t kRecordIdentifier = 0x004A4790U;
constexpr std::uintptr_t kActionIdentifier = 0x004A1B68U;
constexpr std::uintptr_t kPrimaryIdentifier = 0x004A2468U;
constexpr std::uintptr_t kScanRecordBase = 0x004A1140U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kScanRecordStride = 0x19U;

std::uint8_t __fastcall default_lookup(
    const std::uint16_t* identifier, void*) noexcept {
  return find_unit_index_by_action_identity(identifier, nullptr);
}

const std::uint8_t* __fastcall default_coordinates(
    const void* record, void*) noexcept {
  return reinterpret_cast<const std::uint8_t*>(
      pointer_offset_default_coordinates(record));
}

void* __fastcall default_copy_coordinates(
    void* destination, void*, const std::uint8_t* source) noexcept {
  return copy_record_prefix(static_cast<std::uint8_t*>(destination), source);
}

std::uint32_t __cdecl default_query_resource(
    std::uint32_t identifier) noexcept {
  return read_configuration_block(identifier);
}

std::uint8_t __fastcall default_record_byte(
    const void* record, void*) noexcept {
  return static_cast<const std::uint8_t*>(record)[0x18U];
}

const CampaignTransitionInitializationDependencies kDefaultDependencies = {
    &default_lookup,
    &default_coordinates,
    &default_copy_coordinates,
    &default_query_resource,
    &default_record_byte,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
};

CampaignTransitionInitializationDependencies dependencies =
    kDefaultDependencies;

void bind_state(CampaignTransitionInitializationDependencies& hooks) noexcept {
  if (hooks.coordinate_render_campaign_transition_fourth_page == nullptr) {
    hooks.coordinate_render_campaign_transition_fourth_page =
        &campaign_transition_coordinate();
  }
  if (hooks.object_campaign_transition_first_page_dependencies == nullptr) {
    hooks.object_campaign_transition_first_page_dependencies =
        &campaign_transition_object_main_slot_1();
  }
  if (hooks.object_render_campaign_transition_second_page == nullptr) {
    hooks.object_render_campaign_transition_second_page =
        &campaign_transition_object_main_slot_2();
  }
  if (hooks.record == nullptr) hooks.record = &campaign_transition_record();
  if (hooks.flag_run_campaign_transition_followup == nullptr) {
    hooks.flag_run_campaign_transition_followup =
        &campaign_transition_flag();
  }
  if (hooks.flag_initialize_campaign_transition == nullptr) {
    hooks.flag_initialize_campaign_transition =
        &campaign_transition_value();
  }
}

std::uint32_t unit_record_address(std::uint8_t index) noexcept {
  return static_cast<std::uint32_t>(kUnitRecordBase) +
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
  reset_campaign_transition_state();
  dependencies = kDefaultDependencies;
}

void __cdecl initialize_campaign_transition() noexcept {
  auto& hooks = campaign_transition_initialization_dependencies();
  bind_state(hooks);

  const auto record_index = hooks.find_unit(
      static_cast<const std::uint16_t*>(fixed_pointer(kRecordIdentifier)),
      nullptr);
  *hooks.record = unit_record_address(record_index);

  const auto action_index = hooks.find_unit(
      static_cast<const std::uint16_t*>(fixed_pointer(kActionIdentifier)),
      nullptr);
  *hooks.object_campaign_transition_first_page_dependencies = unit_record_address(action_index);

  const auto primary_index = hooks.find_unit(
      static_cast<const std::uint16_t*>(fixed_pointer(kPrimaryIdentifier)),
      nullptr);
  *hooks.object_render_campaign_transition_second_page = unit_record_address(primary_index);

  const auto* const record = reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(*hooks.record));
  (void)hooks.copy_coordinates(
      hooks.coordinate_render_campaign_transition_fourth_page, nullptr,
      hooks.coordinates_render_campaign_transition_second_page(record, nullptr));

  *hooks.flag_run_campaign_transition_followup = 0U;
  *hooks.flag_initialize_campaign_transition = 1U;
  for (std::uint8_t identifier = 0U; identifier < 3U; ++identifier) {
    if (hooks.query_resource(identifier) != 0U) {
      ++*hooks.flag_run_campaign_transition_followup;
    }
  }

  for (std::uint8_t index = 0U; index <= 0x67U; ++index) {
    const auto* const scan_record = fixed_pointer(
        kScanRecordBase +
        static_cast<std::uint32_t>(index) * kScanRecordStride);
    if (hooks.record_byte_18(scan_record, nullptr) != 0U &&
        hooks.query_resource(
            static_cast<std::uint32_t>(index) + 3U) == 0U) {
      *hooks.flag_initialize_campaign_transition = 0U;
      return;
    }
  }
}

}  // namespace caocao::native
