#include <caocao/native/action_stats.hpp>

#include <caocao/native/action_records.hpp>
#include <caocao/native/exact_helpers.hpp>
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

std::uint32_t load_u32(const void* object) noexcept {
  const auto* const bytes = static_cast<const std::uint8_t*>(object);
  return static_cast<std::uint32_t>(bytes[0]) |
      (static_cast<std::uint32_t>(bytes[1]) << 8) |
      (static_cast<std::uint32_t>(bytes[2]) << 16) |
      (static_cast<std::uint32_t>(bytes[3]) << 24);
}

std::uint32_t add_class_score(
    const void* record, std::uint32_t class_code,
    std::uint32_t field_offset, std::uint32_t limit) noexcept {
  const auto score = action_record_dependencies().record_score(
      record, nullptr, class_code) & 0xFFU;
  const auto base = static_cast<const std::uint8_t*>(record)[field_offset];
  return signed_saturating_sum_47fa89(base, score, limit);
}

std::uint32_t adjusted_unit_stat(
    const void* unit_record, std::uint32_t class_code,
    std::uint32_t quality_offset) noexcept {
  const auto action_index = load_u32(unit_record);
  const auto* const record =
      action_stat_dependencies().unit_action_record(action_index);
  std::uint32_t raw = 0;
  switch (class_code) {
    case 0: raw = action_stat_407126(record, nullptr); break;
    case 1: raw = action_stat_407157(record, nullptr); break;
    case 2: raw = action_stat_407188(record, nullptr); break;
    case 3: raw = action_stat_4071b9(record, nullptr); break;
    default: raw = action_stat_4071ea(record, nullptr); break;
  }
  const auto quality =
      static_cast<const std::uint8_t*>(unit_record)[quality_offset];
  const auto adjusted = adjusted_value_43f54c(raw, quality);
  return adjusted < kUnitStatLimit ? adjusted : kUnitStatLimit;
}

}  // namespace

ActionStatDependencies& action_stat_dependencies() noexcept {
  return dependencies;
}

void reset_action_stat_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall action_stat_407126(
    const void* record, void*) noexcept {
  return add_class_score(record, 0U, 0x15U, 400U);
}

std::uint32_t __fastcall action_stat_407157(
    const void* record, void*) noexcept {
  return add_class_score(record, 1U, 0x16U, 400U);
}

std::uint32_t __fastcall action_stat_407188(
    const void* record, void*) noexcept {
  return add_class_score(record, 2U, 0x17U, 400U);
}

std::uint32_t __fastcall action_stat_4071b9(
    const void* record, void*) noexcept {
  return add_class_score(record, 3U, 0x18U, 300U);
}

std::uint32_t __fastcall action_stat_4071ea(
    const void* record, void*) noexcept {
  return add_class_score(record, 4U, 0x19U, 300U);
}

std::uint32_t __fastcall unit_stat_43f4fe(
    const void* unit_record, void*) noexcept {
  return adjusted_unit_stat(unit_record, 0U, 0x18U);
}

std::uint32_t __fastcall unit_stat_43f595(
    const void* unit_record, void*) noexcept {
  return adjusted_unit_stat(unit_record, 1U, 0x19U);
}

std::uint32_t __fastcall unit_stat_43f5e3(
    const void* unit_record, void*) noexcept {
  return adjusted_unit_stat(unit_record, 2U, 0x1AU);
}

std::uint32_t __fastcall unit_stat_43f631(
    const void* unit_record, void*) noexcept {
  return adjusted_unit_stat(unit_record, 3U, 0x1BU);
}

std::uint32_t __fastcall unit_stat_43f67f(
    const void* unit_record, void*) noexcept {
  return adjusted_unit_stat(unit_record, 4U, 0x1CU);
}

}  // namespace caocao::native
