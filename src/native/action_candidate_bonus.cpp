#include <caocao/native/action_candidate_bonus.hpp>

#include <caocao/native/action_eligibility.hpp>
#include <caocao/native/action_records.hpp>
#include <caocao/native/combat_score.hpp>
#include <caocao/native/exact_helpers.hpp>

#include <bit>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kActionRecordBase = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;
constexpr std::uint8_t kCandidateTerminator = 0xFFU;

const void* unit_record(std::uint8_t index) noexcept {
  return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(
      kUnitRecordBase + static_cast<std::uint32_t>(index) *
                            kUnitRecordStride));
}

const void* action_record(std::uint32_t index) noexcept {
  return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(
      kActionRecordBase + index * kActionRecordStride));
}

std::uint32_t __cdecl default_eligibility(
    std::uint8_t unit, std::uint8_t target,
    std::uint8_t action) noexcept {
  return can_execute_action(unit, target, action);
}

std::uint32_t __fastcall default_unit_action_index(
    const void* record, void*) noexcept {
  return field_u32_add_available_actions(record);
}

std::uint32_t __fastcall default_combat_score(
    const void* source_record, void*, const void* target_record,
    std::int32_t probability_enabled,
    std::int32_t reduce_score) noexcept {
  return combat_score(
      source_record, nullptr, target_record,
      probability_enabled, reduce_score);
}

std::uint32_t __fastcall default_unit_capacity(
    const void* record, void*) noexcept {
  return field_u32_default_attack_value(record);
}

std::uint32_t __fastcall default_action_limit(
    const void* record, void*) noexcept {
  return action_score_limit_500(record, nullptr);
}

std::uint8_t __fastcall default_source_target_index(
    const void* record, void*) noexcept {
  return field_u8_default_source_target_index(record);
}

std::uint8_t __fastcall default_field_18(
    const void* record, void*) noexcept {
  return field_u8_default_field_18(record);
}

std::uint8_t __fastcall default_field_19(
    const void* record, void*) noexcept {
  return field_u8_default_field_19(record);
}

std::uint8_t __fastcall default_field_1e(
    const void* record, void*) noexcept {
  return field_u8_default_field_1e(record);
}

constexpr ActionCandidateBonusDependencies kDefaultDependencies = {
    &default_eligibility,
    &default_unit_action_index,
    &default_combat_score,
    &default_unit_capacity,
    &default_action_limit,
    &default_source_target_index,
    &default_field_18,
    &default_field_19,
    &default_field_1e,
};

ActionCandidateBonusDependencies dependencies = kDefaultDependencies;

const void* candidate_action_record(
    ActionCandidateBonusDependencies& hooks,
    std::uint8_t candidate) noexcept {
  return action_record(hooks.unit_action_index(
      unit_record(candidate), nullptr));
}

void apply_mode_zero(
    ActionCandidateBonusDependencies& hooks,
    std::uint8_t candidate, std::uint8_t source_unit_index,
    std::uint8_t action, std::int32_t& bonus) noexcept {
  if (action != kCandidateTerminator) {
    if (hooks.is_eligible(
            source_unit_index, candidate, action) == 0U) {
      return;
    }
    bonus += 3;
    if (candidate == hooks.source_target_index(
                         unit_record(source_unit_index), nullptr)) {
      bonus += 3;
    }
    return;
  }

  const auto* const target_record =
      candidate_action_record(hooks, candidate);
  const auto score = hooks.combat_score(
      unit_record(source_unit_index), nullptr, target_record, 0, 0);
  const auto capacity = hooks.unit_capacity(
      unit_record(candidate), nullptr);
  if (score >= capacity) {
    bonus += 10;
    return;
  }

  const auto limit = hooks.action_limit(target_record, nullptr);
  if ((score * 10U) / limit != 0U) bonus += 4;
}

void apply_mode_one(
    ActionCandidateBonusDependencies& hooks,
    std::uint8_t candidate, std::uint8_t source_unit_index,
    std::uint8_t action, std::int32_t& bonus) noexcept {
  if (hooks.is_eligible(source_unit_index, candidate, action) == 0U) {
    return;
  }
  const auto capacity = hooks.unit_capacity(
      unit_record(candidate), nullptr);
  const auto limit = hooks.action_limit(
      candidate_action_record(hooks, candidate), nullptr);
  if ((capacity * 100U) / limit < 60U) bonus += 5;
}

bool candidate_is_eligible(
    ActionCandidateBonusDependencies& hooks,
    std::uint8_t candidate, std::uint8_t source_unit_index,
    std::uint8_t action) noexcept {
  return hooks.is_eligible(source_unit_index, candidate, action) != 0U;
}

}  // namespace

ActionCandidateBonusDependencies&
action_candidate_bonus_dependencies() noexcept {
  return dependencies;
}

void reset_action_candidate_bonus_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::int32_t __cdecl action_candidate_bonus(
    const std::uint8_t* candidates, std::int32_t base_score,
    std::uint8_t mode, std::uint8_t source_unit_index,
    std::uint8_t action) noexcept {
  auto& hooks = action_candidate_bonus_dependencies();
  std::int32_t bonus = 0;

  if (*candidates == kCandidateTerminator) {
    base_score = base_score > 4 ? base_score - 4 : 0;
  } else {
    for (; *candidates != kCandidateTerminator; ++candidates) {
      const auto candidate = *candidates;
      switch (mode) {
        case 0:
          apply_mode_zero(
              hooks, candidate, source_unit_index, action, bonus);
          break;
        case 1:
          apply_mode_one(
              hooks, candidate, source_unit_index, action, bonus);
          break;
        case 2:
          if (candidate_is_eligible(
                  hooks, candidate, source_unit_index, action) &&
              hooks.candidate_field_18(
                  unit_record(candidate), nullptr) < 4U) {
            bonus += 3;
          }
          break;
        case 3:
        case 4:
          if (candidate_is_eligible(
                  hooks, candidate, source_unit_index, action) &&
              hooks.candidate_field_19(
                  unit_record(candidate), nullptr) < 4U) {
            bonus += 3;
          }
          break;
        case 5:
          if (candidate_is_eligible(
                  hooks, candidate, source_unit_index, action) &&
              hooks.candidate_field_1e(
                  unit_record(candidate), nullptr) != 0U) {
            bonus += 3;
          }
          break;
        default:
          break;
      }
    }
  }

  const auto wrapped_sum = static_cast<std::uint32_t>(base_score) +
                           static_cast<std::uint32_t>(bonus);
  const auto signed_sum = std::bit_cast<std::int32_t>(wrapped_sum);
  return signed_sum > 0 ? signed_sum : 0;
}

}  // namespace caocao::native
