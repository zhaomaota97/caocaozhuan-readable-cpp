#include <caocao/native/action_unit_group_assignment.hpp>

#include <caocao/native/action_image_refresh.hpp>
#include <caocao/native/action_mode_choice.hpp>
#include <caocao/native/action_commit_sequence.hpp>
#include <caocao/native/action_record_state.hpp>
#include <caocao/native/action_search.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/small_forwarder_variants.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kNativeFailure = 0xFFFFFFFFU;

std::uint8_t* __cdecl default_roster(std::uint32_t identity) noexcept {
  return differential_action_record_4a1b68(identity);
}

std::uint8_t* __cdecl default_find_unit(std::uint32_t identity) noexcept {
  return find_configured_unit_by_identity_456079(identity);
}

std::uint8_t* __cdecl default_unit_record(std::uint32_t index) noexcept {
  return differential_unit_record_4b2c50(index);
}

std::uint8_t __fastcall default_read_roster_group(
    const void* record, void*) noexcept {
  return configuration_byte_2a(static_cast<const std::uint8_t*>(record));
}

void __fastcall default_write_roster_group(
    void* record, void*, std::uint32_t value) noexcept {
  store_u8_40dfb0(record, value);
}

std::uint8_t __fastcall default_configuration(
    const void* record, void*) noexcept {
  return configuration_byte_0c(static_cast<const std::uint8_t*>(record));
}

std::uint8_t __fastcall default_identity_group(
    const void* record, void*) noexcept {
  return record_byte_04_is_below_23(
             static_cast<const std::uint8_t*>(record))
             ? 1U
             : 0U;
}

void __fastcall default_reset_unit(
    void* record, void*, std::uint32_t first,
    std::uint32_t second) noexcept {
  reset_action_state_441744(record, nullptr, first, second);
}

std::uint32_t __fastcall default_refresh_source_form(
    void* record, void*) noexcept {
  return forward_442ae4(record, nullptr);
}

void* __fastcall default_copy_unit_record(
    void* destination, void*, const void* source) noexcept {
  (void)source;
  return destination;
}

std::uint8_t __fastcall default_read_unit_byte(
    const void* record, void*) noexcept {
  return field_u8_41c2b0(record);
}

void __cdecl default_initialize_unit_record(
    void* record, std::uint8_t value) noexcept {
  initialize_unit_record_42613(record, value);
}

void __fastcall default_store_unit_byte(
    void* record, void*, std::uint32_t value) noexcept {
  store_u8_443120(record, value);
}

std::uint32_t __cdecl default_available_state() noexcept {
  return action_record_state_or_invalidate_43f935(
      reinterpret_cast<const std::uint32_t*>(
          static_cast<std::uintptr_t>(0x004B313CU)));
}

void __fastcall default_choose_unit_mode(
    void* record, void*, std::uint32_t mode) noexcept {
  choose_action_mode_43fbd0(record, nullptr, mode);
}

std::uint32_t __fastcall default_refresh_unit_image(
    void* record, void*) noexcept {
  prepare_action_movement_image_43fe2c(record, nullptr);
  return 0U;
}

std::uint32_t __fastcall default_refresh_unit_map(
    void* record, void*) noexcept {
  return refresh_forwarded_record_442abb(record, nullptr);
}

void __fastcall default_store_unit_status(
    void* record, void*, std::uint32_t value) noexcept {
  store_byte_if_at_most_seven_442669(record, value);
}

std::uint32_t __fastcall default_initialize_map(
    void*, void*) noexcept {
  initialize_map_render_44a88a(
      fixed_condition_state_4b3d08(), nullptr);
  return 0U;
}

constexpr ActionUnitGroupAssignmentDependencies kDefaultDependencies = {
    &default_roster,
    &default_find_unit,
    &default_unit_record,
    &default_read_roster_group,
    &default_write_roster_group,
    &default_configuration,
    &default_identity_group,
    &default_reset_unit,
    &default_refresh_source_form,
    &default_copy_unit_record,
    &default_read_unit_byte,
    &default_initialize_unit_record,
    &default_store_unit_byte,
    &default_available_state,
    &default_choose_unit_mode,
    &default_refresh_unit_image,
    &default_refresh_unit_map,
    &default_store_unit_status,
    &default_initialize_map,
};

ActionUnitGroupAssignmentDependencies dependencies = kDefaultDependencies;

bool lookup_failed(const std::uint8_t* record) noexcept {
  return reinterpret_cast<std::uintptr_t>(record) == kNativeFailure;
}

}  // namespace

ActionUnitGroupAssignmentDependencies&
action_unit_group_assignment_dependencies() noexcept {
  return dependencies;
}

void reset_action_unit_group_assignment_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall assign_action_unit_group(
    void*, void*, std::uint32_t identity, std::uint32_t group) noexcept {
  auto& hooks = dependencies;
  auto* const unit = hooks.find_unit(identity);
  auto* const roster = hooks.roster(identity);
  std::uint32_t* free_record = nullptr;
  const auto byte_group = static_cast<std::uint8_t>(group);

  if (hooks.read_roster_group(roster, nullptr) == byte_group) {
    return 1U;
  }
  if (lookup_failed(unit)) return kNativeFailure;

  if (hooks.configuration(unit, nullptr) == 3U) {
    hooks.write_roster_group(roster, nullptr, byte_group);
    return 1U;
  }

  const auto unit_group = hooks.identity_group(unit, nullptr);
  if (unit_group != 0U && byte_group == 0U) {
    free_record = reinterpret_cast<std::uint32_t*>(unit);
  } else {
    const std::uint32_t first = unit_group != 0U ? 0x23U : 0U;
    const std::uint32_t limit = unit_group != 0U ? 0x73U : 0x23U;
    for (std::uint32_t index = first; index < limit; ++index) {
      auto* const candidate = hooks.unit_record(index);
      if (hooks.configuration(candidate, nullptr) == 0U) {
        free_record = reinterpret_cast<std::uint32_t*>(candidate);
        break;
      }
    }
  }

  if (free_record == nullptr) {
    hooks.reset_unit(unit, nullptr, 0U, 0U);
    hooks.write_roster_group(roster, nullptr, byte_group);
    return kNativeFailure;
  }

  hooks.write_roster_group(roster, nullptr, byte_group);
  if (hooks.configuration(unit, nullptr) == 2U) {
    (void)hooks.refresh_source_form(unit, nullptr);
  }
  if (free_record != reinterpret_cast<std::uint32_t*>(unit)) {
    (void)hooks.copy_unit_record(free_record, nullptr, unit);
    const auto value = hooks.read_unit_byte(unit, nullptr);
    hooks.initialize_unit_record(unit, value);
    hooks.store_unit_byte(unit, nullptr, 0U);
  }

  if (hooks.identity_group(free_record, nullptr) == 0U) {
    const auto state = hooks.available_state();
    hooks.choose_unit_mode(
        free_record, nullptr,
        state == static_cast<std::uint32_t>(byte_group) ? 2U : 3U);
  } else {
    hooks.choose_unit_mode(
        free_record, nullptr, byte_group == 0U ? 0U : 1U);
  }

  (void)hooks.refresh_unit_image(free_record, nullptr);
  if (hooks.configuration(free_record, nullptr) == 2U) {
    (void)hooks.refresh_unit_map(free_record, nullptr);
    if (byte_group == 0U) {
      hooks.store_unit_status(free_record, nullptr, 7U);
    }
    (void)hooks.initialize_map(nullptr, nullptr);
  }
  return 1U;
}

}  // namespace caocao::native
