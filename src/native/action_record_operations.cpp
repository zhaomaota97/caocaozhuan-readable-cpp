#include <caocao/native/action_record_operations.hpp>

#include <caocao/native/action_records.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kActionClassTableBase = 0x004ABFA0U;
constexpr std::uint32_t kActionClassTableStride = 0x1BU;
std::uint8_t __fastcall default_record_class_byte(
    const void* record, void*) noexcept {
  return first_byte(
      reinterpret_cast<const std::uint8_t*>(kActionClassTableBase) +
      static_cast<std::uint32_t>(
          static_cast<const std::uint8_t*>(record)[0x2BU]) *
          kActionClassTableStride);
}

std::uint32_t __fastcall default_record_score(
    const void* record, void*, std::uint32_t class_code) noexcept {
  return action_record_score_default_record_score(record, nullptr, class_code);
}

std::uint32_t __fastcall default_score_limit(
    const void* record, void*) noexcept {
  return action_score_limit_250(record, nullptr);
}

std::uint32_t __fastcall default_score_limit_500(
    const void* record, void*) noexcept {
  return action_score_limit_500(record, nullptr);
}

std::uint32_t __fastcall default_test_mask(
    const void* object, void*, std::uint32_t mask) noexcept {
  return test_record_bits_1e(
      static_cast<const std::uint8_t*>(object), mask);
}

std::uint32_t __cdecl default_saturating_subtract(
    std::uint32_t first, std::uint32_t second) noexcept {
  return byte_saturating_subtract(first, second);
}

constexpr ActionRecordOperationDependencies kDefaultDependencies = {
    &default_record_class_byte,
    &saturating_byte_sum,
    &default_record_score,
    &default_score_limit,
    &action_record_score_default_stat_49f,
    &default_test_mask,
    &default_saturating_subtract,
    &default_score_limit_500,
};

ActionRecordOperationDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionRecordOperationDependencies&
action_record_operation_dependencies() noexcept {
  return dependencies;
}

void reset_action_record_operation_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint8_t __fastcall action_record_score_default_stat_49f(
    const void* record, void*) noexcept {
  auto& hooks = action_record_operation_dependencies();
  const auto class_byte = hooks.record_class_byte(record, nullptr);
  const auto score = hooks.class_score_limit(record, nullptr, 7U);
  return static_cast<std::uint8_t>(hooks.saturating_sum(
      class_byte, score, 0xFFU));
}

void __fastcall action_record_apply_score_cap_500(
    std::uint32_t* object, void*, std::uint32_t limit) noexcept {
  auto& hooks = action_record_operation_dependencies();
  const auto* const record = differential_action_record(object[0]);
  const auto score = hooks.score_limit_500(record, nullptr);
  object[4] = score < limit ? score : limit;
}

void __fastcall action_record_apply_score_cap(
    std::uint32_t* object, void*, std::uint32_t limit) noexcept {
  auto& hooks = action_record_operation_dependencies();
  const auto* const record = differential_action_record(object[0]);
  const auto score = hooks.score_limit(record, nullptr);
  object[5] = score < limit ? score : limit;
}

std::uint8_t __fastcall action_record_adjusted_score(
    const std::uint32_t* object) noexcept {
  auto& hooks = action_record_operation_dependencies();
  const auto record = reinterpret_cast<const void*>(
      0x004A1B68U + static_cast<std::uintptr_t>(object[0]) * 0x48U);
  auto score = hooks.record_class_score(record, nullptr);
  if (hooks.test_mask(object, nullptr, 2U) != 0U) return 0;

  const auto* const bytes = reinterpret_cast<const std::uint8_t*>(object);
  if (bytes[0x1DU] < 4U) {
    if (bytes[0x1DU] < 3U) {
      score = static_cast<std::uint8_t>(
          hooks.saturating_subtract(score, 1U));
    }
  } else {
    score = static_cast<std::uint8_t>(
        hooks.saturating_sum(score, 2U, 0xFFU));
  }
  return score;
}

}  // namespace caocao::native
