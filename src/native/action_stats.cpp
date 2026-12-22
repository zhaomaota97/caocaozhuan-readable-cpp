#include <caocao/native/action_stats.hpp>

#include <caocao/native/action_records.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kActionRecordBase = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;
constexpr std::uint32_t kUnitStatLimit = 400U;

const void* address_pointer(std::uint32_t address) noexcept {
  return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(address));
}

const void* __cdecl default_unit_action_record(
    std::uint32_t action_index) noexcept {
  return address_pointer(
      kActionRecordBase + action_index * kActionRecordStride);
}

constexpr ActionStatDependencies kDefaultDependencies = {
    &default_unit_action_record,
};

ActionStatDependencies dependencies = kDefaultDependencies;

std::uint8_t __cdecl default_condition_byte(
    const void* entry, void*) noexcept {
  return field_u8_default_unit_status(entry);
}

std::uint32_t __cdecl default_attack_stat(
    const void* unit_record, void*) noexcept {
  return unit_stat_default_unit_stat_2(unit_record, nullptr);
}

std::uint32_t __cdecl default_quality_stat(
    const void* unit_record, void*) noexcept {
  return unit_stat_default_unit_stat_4(unit_record, nullptr);
}

std::uint32_t __cdecl default_score_500(
    const void* record, void*) noexcept {
  return action_score_limit_500(record, nullptr);
}

std::uint32_t __cdecl default_score_250(
    const void* record, void*) noexcept {
  return action_score_limit_250(record, nullptr);
}

constexpr ActionValueDependencies kDefaultActionValueDependencies = {
    &default_attack_stat,
    &default_quality_stat,
    &default_score_500,
    &default_score_250,
    &default_condition_byte,
    &random_modulo,
};

ActionValueDependencies action_value_dependencies_state =
    kDefaultActionValueDependencies;

std::uint32_t load_u32(const void* object) noexcept {
  const auto* const bytes = static_cast<const std::uint8_t*>(object);
  return static_cast<std::uint32_t>(bytes[0]) |
      (static_cast<std::uint32_t>(bytes[1]) << 8) |
      (static_cast<std::uint32_t>(bytes[2]) << 16) |
      (static_cast<std::uint32_t>(bytes[3]) << 24);
}

std::uint32_t load_u32_at(const void* object,
                          std::uint32_t offset) noexcept {
  return load_u32(static_cast<const std::uint8_t*>(object) + offset);
}

std::uint32_t add_class_score(
    const void* record, std::uint32_t class_code,
    std::uint32_t field_offset, std::uint32_t limit) noexcept {
  const auto score = action_record_dependencies().record_score(
      record, nullptr, class_code) & 0xFFU;
  const auto base = static_cast<const std::uint8_t*>(record)[field_offset];
  return signed_saturating_sum(base, score, limit);
}

std::uint32_t adjusted_unit_stat(
    const void* unit_record, std::uint32_t class_code,
    std::uint32_t quality_offset) noexcept {
  const auto action_index = load_u32(unit_record);
  const auto* const record =
      action_stat_dependencies().unit_action_record(action_index);
  std::uint32_t raw = 0;
  switch (class_code) {
    case 0: raw = action_stat_default_action_score_slot_1(record, nullptr); break;
    case 1: raw = action_stat_default_action_score_slot_2(record, nullptr); break;
    case 2: raw = action_stat_default_action_score_slot_3(record, nullptr); break;
    case 3: raw = action_stat_default_action_score_slot_4(record, nullptr); break;
    default: raw = action_stat_default_action_score_slot_5(record, nullptr); break;
  }
  const auto quality =
      static_cast<const std::uint8_t*>(unit_record)[quality_offset];
  const auto adjusted = adjusted_value(raw, quality);
  return adjusted < kUnitStatLimit ? adjusted : kUnitStatLimit;
}

}  // namespace

ActionStatDependencies& action_stat_dependencies() noexcept {
  return dependencies;
}

void reset_action_stat_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

ActionValueDependencies& action_value_dependencies() noexcept {
  return action_value_dependencies_state;
}

void reset_action_value_dependencies() noexcept {
  action_value_dependencies_state = kDefaultActionValueDependencies;
}

std::uint32_t __fastcall action_stat_default_action_score_slot_1(
    const void* record, void*) noexcept {
  return add_class_score(record, 0U, 0x15U, 400U);
}

std::uint32_t __fastcall action_stat_default_action_score_slot_2(
    const void* record, void*) noexcept {
  return add_class_score(record, 1U, 0x16U, 400U);
}

std::uint32_t __fastcall action_stat_default_action_score_slot_3(
    const void* record, void*) noexcept {
  return add_class_score(record, 2U, 0x17U, 400U);
}

std::uint32_t __fastcall action_stat_default_action_score_slot_4(
    const void* record, void*) noexcept {
  return add_class_score(record, 3U, 0x18U, 300U);
}

std::uint32_t __fastcall action_stat_default_action_score_slot_5(
    const void* record, void*) noexcept {
  return add_class_score(record, 4U, 0x19U, 300U);
}

std::uint32_t __fastcall unit_stat_default_unit_stat_slot_1(
    const void* unit_record, void*) noexcept {
  return adjusted_unit_stat(unit_record, 0U, 0x18U);
}

std::uint32_t __fastcall unit_stat_default_unit_stat_slot_2(
    const void* unit_record, void*) noexcept {
  return adjusted_unit_stat(unit_record, 1U, 0x19U);
}

std::uint32_t __fastcall unit_stat_default_unit_stat_2(
    const void* unit_record, void*) noexcept {
  return adjusted_unit_stat(unit_record, 2U, 0x1AU);
}

std::uint32_t __fastcall unit_stat_default_unit_stat_3(
    const void* unit_record, void*) noexcept {
  return adjusted_unit_stat(unit_record, 3U, 0x1BU);
}

std::uint32_t __fastcall unit_stat_default_unit_stat_4(
    const void* unit_record, void*) noexcept {
  return adjusted_unit_stat(unit_record, 4U, 0x1CU);
}

std::uint32_t __fastcall action_value_action_panel_main_render_dependencies(
    void* unit_record, void*, std::uint8_t action_code,
    std::uint32_t unit_index, std::int32_t final_adjustment) noexcept {
  auto& hooks = action_value_dependencies();
  const void* action_record =
      differential_action_record(load_u32(unit_record));
  std::uint32_t value = 0;

  switch (action_code) {
    case 0x26U:
    case 0x42U:
      value = hooks.score_limit_500(action_record, nullptr) -
              load_u32_at(unit_record, 0x10U);
      break;
    case 0x27U:
    case 0x29U: {
      const auto target_stat = hooks.attack_stat(
          differential_unit_record(unit_index & 0xFFU), nullptr);
      value = target_stat / 10U + 0x28U;
      if (final_adjustment == 0) {
        const auto own_stat = hooks.quality_stat(unit_record, nullptr);
        const auto roll = hooks.random_modulo(200U);
        if (own_stat > roll)
          value += hooks.random_modulo(6U) + 5U;
      }
      break;
    }
    case 0x28U:
    case 0x2AU:
    case 0x2BU:
    case 0x43U: {
      const auto target_stat = hooks.attack_stat(
          differential_unit_record(unit_index & 0xFFU), nullptr);
      value = (target_stat >> 1U) + 0x46U;
      if (final_adjustment == 0) {
        const auto own_stat = hooks.quality_stat(unit_record, nullptr);
        const auto roll = hooks.random_modulo(200U);
        if (own_stat > roll)
          value += hooks.random_modulo(6U) + 5U;
      }
      break;
    }
    case 0x2CU:
    case 0x2DU: {
      const auto* const entry =
          reinterpret_cast<const void*>(static_cast<std::uintptr_t>(
              0x004AF4C0U + static_cast<std::uint32_t>(action_code) * 0x46U));
      value = hooks.condition_byte(entry, nullptr);
      break;
    }
    default:
      break;
  }

  if (action_code == 0x2CU || action_code == 0x2DU) {
    const auto offset = load_u32_at(unit_record, 0x14U);
    if (value + offset > hooks.score_limit_250(action_record, nullptr))
      value = hooks.score_limit_250(action_record, nullptr) - offset;
  } else {
    const auto offset = load_u32_at(unit_record, 0x10U);
    if (value + offset > hooks.score_limit_500(action_record, nullptr))
      value = hooks.score_limit_500(action_record, nullptr) - offset;
  }
  return value;
}

}  // namespace caocao::native
