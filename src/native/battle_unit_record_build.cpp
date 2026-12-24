#include <caocao/native/battle_unit_record_build.hpp>

#include <caocao/native/action_data_loading.hpp>
#include <caocao/native/action_growth_selection.hpp>
#include <caocao/native/action_record_operations.hpp>
#include <caocao/native/action_records.hpp>
#include <caocao/native/action_unit_selection_commit.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/progress_resource_loading.hpp>
#include <caocao/native/unit_action_growth.hpp>
#include <caocao/native/unit_action_record_initialization.hpp>

#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kResourceState = 0x004AE4C8U;
constexpr std::uintptr_t kResourceName = 0x0048BB60U;
constexpr std::uintptr_t kSourceStore = 0x00492F90U;
constexpr std::uintptr_t kActionRecordBase = 0x004A1B68U;
constexpr std::uintptr_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uintptr_t kSelectionReceiver = 0x004B5DF0U;
constexpr std::uint32_t kSourceCount = 0x73U;
constexpr std::uint32_t kSourceStride = 0x40U;
constexpr std::uint32_t kSourceNestedOffset = 0x2044U;
constexpr std::uint32_t kActionRecordStride = 0x48U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kNoIdentity = 0xFFFFU;

std::uint32_t read_u32(const void* object, std::uint32_t offset) noexcept {
  std::uint32_t value{};
  std::memcpy(&value,
              static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::uint16_t read_u16(const void* object, std::uint32_t offset) noexcept {
  std::uint16_t value{};
  std::memcpy(&value,
              static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::uint8_t read_u8(const void* object, std::uint32_t offset) noexcept {
  return static_cast<const std::uint8_t*>(object)[offset];
}

void* pointer_at(std::uintptr_t address) noexcept {
  return reinterpret_cast<void*>(address);
}

std::uint32_t __fastcall default_resource_extent(
    void* object, void*) noexcept {
  return container_initial_probe(object);
}

std::uint32_t __cdecl default_load_resource(
    const char* path, std::int32_t index, void* output) noexcept {
  return load_progress_resource(path, index, output);
}

void* __cdecl default_lookup_source(std::uint32_t index) noexcept {
  return pointer_at(kSourceStore + kSourceNestedOffset +
                    index * kSourceStride);
}

void __fastcall default_initialize_record(
    void* record, void* unused_edx, std::uint32_t identity,
    std::uint32_t packed_flags, std::uint32_t x,
    std::uint32_t y) noexcept {
  initialize_unit_action_record(
      record, unused_edx, identity, packed_flags, x, y);
}

bool __cdecl default_configuration_is_clear(
    std::uint32_t identity) noexcept {
  return action_record_configuration_is_clear(identity);
}

void __cdecl default_load_action(
    void* source_rows, std::int32_t index, std::int32_t variant) noexcept {
  load_action_record(source_rows, index, variant);
}

void __fastcall default_update_growth(
    void* record, void* unused_edx, std::uint32_t mode,
    std::uint32_t growth_count) noexcept {
  update_unit_action_growth(
      record, unused_edx, mode, growth_count);
}

std::uint32_t __fastcall default_apply_growth(
    void* controller, void* unused_edx, std::uint32_t selector,
    std::uint32_t index, std::uint32_t requested) noexcept {
  return apply_action_growth_request(
      controller, unused_edx, selector, index, requested);
}

std::uint32_t __fastcall default_score_limit_500(
    const void* record, void* unused_edx) noexcept {
  return action_score_limit_500(record, unused_edx);
}

std::uint32_t __fastcall default_score_limit_250(
    const void* record, void* unused_edx) noexcept {
  return action_score_limit_250(record, unused_edx);
}

void __fastcall default_apply_score_cap_500(
    std::uint32_t* record, void* unused_edx,
    std::uint32_t limit) noexcept {
  action_record_apply_score_cap_500(record, unused_edx, limit);
}

void __fastcall default_apply_score_cap_250(
    std::uint32_t* record, void* unused_edx,
    std::uint32_t limit) noexcept {
  action_record_apply_score_cap(record, unused_edx, limit);
}

std::uint32_t __fastcall default_commit_selection(
    void* receiver, void* unused_edx, std::uint32_t identity,
    std::uint32_t selector, std::uint32_t configuration_identity,
    std::uint32_t x, std::uint32_t y) noexcept {
  return commit_action_unit_selection(
      receiver, unused_edx, identity, selector,
      configuration_identity, x, y);
}

constexpr BattleUnitRecordBuildDependencies kDefaultDependencies = {
    &default_resource_extent,
    &default_load_resource,
    &default_lookup_source,
    &default_initialize_record,
    &default_configuration_is_clear,
    &default_load_action,
    &default_update_growth,
    &default_apply_growth,
    &default_score_limit_500,
    &default_score_limit_250,
    &default_apply_score_cap_500,
    &default_apply_score_cap_250,
    &default_commit_selection,
};

BattleUnitRecordBuildDependencies dependencies = kDefaultDependencies;

void* unit_record_slot(std::uint8_t slot) noexcept {
  return pointer_at(kUnitRecordBase +
                    static_cast<std::uint32_t>(slot) *
                        kUnitRecordStride);
}

void* action_record(std::uint32_t identity) noexcept {
  return pointer_at(kActionRecordBase +
                    identity * kActionRecordStride);
}

void initialize_source_record(
    const BattleUnitRecordBuildDependencies& hooks, void* destination,
    const void* source, std::uint32_t identity,
    std::uint32_t packed_flags) noexcept {
  hooks.initialize_record(
      destination, nullptr, identity, packed_flags,
      read_u8(source, 0x04U), read_u8(source, 0x05U));
}

void apply_complete_unit_configuration(
    const BattleUnitRecordBuildDependencies& hooks, void* destination,
    const void* source, std::uint32_t identity) noexcept {
  hooks.update_growth(
      destination, nullptr, read_u8(source, 0x10U),
      read_u8(source, 0x11U));
  (void)hooks.apply_growth(
      destination, nullptr, 0U, read_u32(source, 0x14U),
      read_u8(source, 0x20U));
  (void)hooks.apply_growth(
      destination, nullptr, 1U, read_u32(source, 0x18U),
      read_u8(source, 0x21U));
  (void)hooks.apply_growth(
      destination, nullptr, 2U, read_u32(source, 0x1CU), 0xFFU);
  const auto score_500 = hooks.score_limit_500(
      action_record(identity), nullptr);
  hooks.apply_score_cap_500(
      static_cast<std::uint32_t*>(destination), nullptr, score_500);
  const auto score_250 = hooks.score_limit_250(
      action_record(identity), nullptr);
  hooks.apply_score_cap_250(
      static_cast<std::uint32_t*>(destination), nullptr, score_250);
}

void commit_source(
    const BattleUnitRecordBuildDependencies& hooks,
    const void* source, std::uint32_t identity) noexcept {
  (void)hooks.commit_selection(
      pointer_at(kSelectionReceiver), nullptr, identity,
      read_u8(source, 0x0CU), read_u16(source, 0x0EU),
      read_u8(source, 0x0EU), read_u8(source, 0x0FU));
}

}  // namespace

BattleUnitRecordBuildDependencies&
battle_unit_record_build_dependencies() noexcept {
  return dependencies;
}

void reset_battle_unit_record_build_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall build_battle_unit_records(void*, void*) noexcept {
  auto& hooks = dependencies;
  const auto extent = hooks.resource_extent(
      pointer_at(kResourceState), nullptr);
  (void)hooks.load_resource(
      reinterpret_cast<const char*>(kResourceName), 0,
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(extent)));

  std::uint8_t ordinary_slot = 0U;
  std::uint8_t friendly_slot = 0x0FU;
  std::uint8_t other_slot = 0x23U;
  for (std::uint32_t source_index = 0;
       source_index < kSourceCount; ++source_index) {
    const auto* const source = static_cast<const std::uint8_t*>(
        hooks.lookup_source(source_index));
    const auto identity = read_u32(source, 0x00U);
    if (identity == kNoIdentity) continue;

    const auto flags = read_u32(source, 0x08U);
    if ((flags & 3U) == 0U) {
      initialize_source_record(
          hooks, unit_record_slot(ordinary_slot), source,
          identity, flags);
      ++ordinary_slot;
      continue;
    }

    if ((flags & 1U) == 0U && (flags & 2U) != 0U) {
      auto* const destination = unit_record_slot(friendly_slot);
      if (hooks.configuration_is_clear(identity)) {
        initialize_source_record(
            hooks, destination, source, identity, flags);
      } else {
        (void)hooks.resource_extent(pointer_at(kResourceState), nullptr);
        hooks.load_action(
            pointer_at(static_cast<std::uintptr_t>(extent)),
            static_cast<std::int32_t>(identity), 0);
        initialize_source_record(
            hooks, destination, source, identity, flags);
        apply_complete_unit_configuration(
            hooks, destination, source, identity);
      }
      commit_source(hooks, source, identity);
      ++friendly_slot;
      continue;
    }

    auto* const destination = unit_record_slot(other_slot);
    (void)hooks.resource_extent(pointer_at(kResourceState), nullptr);
    hooks.load_action(
        pointer_at(static_cast<std::uintptr_t>(extent)),
        static_cast<std::int32_t>(identity), 0);
    initialize_source_record(
        hooks, destination, source, identity, flags);
    apply_complete_unit_configuration(
        hooks, destination, source, identity);
    commit_source(hooks, source, identity);
    ++other_slot;
  }
}

}  // namespace caocao::native
