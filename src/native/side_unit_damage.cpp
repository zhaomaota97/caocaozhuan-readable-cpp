#include <caocao/native/side_unit_damage.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/action_record_operations.hpp>
#include <caocao/native/action_records.hpp>
#include <caocao/native/action_unit_card_draw.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/map_camera_alignment.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstdint>
#include <iostream>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kUnitRecords = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kFriendlyEnd = 0x23U;
constexpr std::uint32_t kEnemyEnd = 0x73U;
constexpr std::uintptr_t kMapObject = 0x004B4250U;
constexpr std::uint32_t kActionTable = 0x004A1B68U;
constexpr std::uint32_t kActionStride = 0x48U;

std::uint32_t* unit_record(std::uint32_t index) noexcept {
  return reinterpret_cast<std::uint32_t*>(static_cast<std::uintptr_t>(
      kUnitRecords + index * kUnitRecordStride));
}

std::uint32_t read_u32(const void* object, std::uint32_t offset) noexcept {
  return *reinterpret_cast<const std::uint32_t*>(
      static_cast<const std::uint8_t*>(object) + offset);
}

std::uint32_t __fastcall default_test_record_bits(
    const void* record, void*, std::uint32_t mask) noexcept {
  return test_record_bits_1e(static_cast<const std::uint8_t*>(record), mask);
}

void* __fastcall default_initialize_scratch(void* scratch, void*) noexcept {
  return scratch;
}

std::uint32_t __fastcall default_action_identity(
    const void* record, void*) noexcept {
  return read_u32(record, 0U);
}

std::uint32_t __fastcall default_action_score(
    const void* action_record, void*) noexcept {
  return action_score_limit_500(action_record, nullptr);
}

std::uint32_t __fastcall default_current_health(
    const void* record, void*) noexcept {
  return read_u32(record, 0x10U);
}

const std::uint8_t* __fastcall default_coordinates(
    const void* record, void*) noexcept {
  return static_cast<const std::uint8_t*>(record) + 6U;
}

std::uint8_t* __fastcall default_copy_coordinates(
    void* destination, void*, const std::uint8_t* source) noexcept {
  return copy_two_bytes_to_object(destination, const_cast<std::uint8_t*>(source));
}

void __fastcall default_set_map_origin(
    void* map, void*, std::uint8_t x, std::uint8_t y) noexcept {
  set_map_origin(map, nullptr, x, y);
}

constexpr SideUnitDamageDependencies kDefaultDependencies = {
    &default_test_record_bits,
    &default_initialize_scratch,
    &default_action_identity,
    &default_action_score,
    &default_current_health,
    &default_coordinates,
    &default_copy_coordinates,
    &default_set_map_origin,
    &draw_action_unit_card,
    &action_record_apply_score_cap_500,
    &toggle_action_selection,
};

SideUnitDamageDependencies dependencies = kDefaultDependencies;

}  // namespace

SideUnitDamageDependencies& side_unit_damage_dependencies() noexcept {
  return dependencies;
}

void reset_side_unit_damage_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall apply_side_unit_damage_records(
    void*, void*, std::uint32_t side) noexcept {
  auto& hooks = dependencies;
  const auto first = side != 0U ? kFriendlyEnd : 0U;
  const auto last = side != 0U ? kEnemyEnd : kFriendlyEnd;
  std::uint8_t coordinates[2]{};
  (void)hooks.initialize_scratch(coordinates, nullptr);
  std::uint32_t damage = 0U;

  for (std::uint32_t index = first; index < last; ++index) {
    auto* const record = unit_record(index);
    if (hooks.test_record_bits(record, nullptr, 0x10U) == 0U) continue;

    const auto identity = hooks.action_identity(record, nullptr);
    const auto action_address = static_cast<std::uint32_t>(
        kActionTable + identity * kActionStride);
    const auto action_record = reinterpret_cast<const void*>(
        static_cast<std::uintptr_t>(action_address));
    damage = hooks.action_score(action_record, nullptr) / 10U;
    if (damage == 0U) damage = 1U;

    auto health = hooks.current_health(record, nullptr);
    if (health <= damage) {
      health = hooks.current_health(record, nullptr);
      damage = health - 1U;
    }

    (void)hooks.copy_coordinates(
        coordinates, nullptr, hooks.coordinates(record, nullptr));
    hooks.set_map_origin(
        reinterpret_cast<void*>(kMapObject), nullptr,
        coordinates[0], coordinates[1]);
    hooks.draw_action_unit_card(
        index, 0xFFU, static_cast<std::int32_t>(damage),
        0, 0U, 0U, 0U, 1);
    health = hooks.current_health(record, nullptr);
    hooks.cap_health(record, nullptr, health - damage);
    if (readable_runtime_trace_enabled()) {
      const auto after = hooks.current_health(record, nullptr);
      std::cerr << "side-unit-damage unit=" << index
                << " before=" << health << " delta=" << damage
                << " after=" << after << std::endl;
    }
    hooks.toggle_action_selection(
        hooks.action_identity(record, nullptr));
  }
}

}  // namespace caocao::native
