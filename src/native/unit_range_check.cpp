#include <caocao/native/unit_range_check.hpp>

#include <caocao/native/action_tile_walk.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kUnitRecords = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;

std::uint8_t __fastcall default_status(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u8_default_unit_status(record);
}

std::uint8_t default_global_flags() noexcept {
  return global_byte_default_global_flags();
}

std::uint8_t default_result() noexcept {
  return global_byte_default_result();
}

const std::uint8_t* __fastcall default_coordinates(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return reinterpret_cast<const std::uint8_t*>(pointer_offset_default_coordinates(record));
}

std::uint8_t __fastcall default_expand(
    const void* record, void* unused_edx, const std::uint8_t* coordinates,
    std::uint32_t mode, std::uint8_t flags,
    std::uint8_t blocked) noexcept {
  return action_expand_range_shape(
      record, unused_edx, coordinates, mode, flags, blocked);
}

constexpr UnitRangeCheckDependencies kDefaultDependencies = {
    &default_status,
    &default_global_flags,
    &default_result,
    &default_coordinates,
    &default_expand,
};

UnitRangeCheckDependencies dependencies = kDefaultDependencies;

std::uint16_t load_u16(const std::uint8_t* bytes) noexcept {
  return static_cast<std::uint16_t>(bytes[0]) |
      (static_cast<std::uint16_t>(bytes[1]) << 8U);
}

}  // namespace

UnitRangeCheckDependencies& unit_range_check_dependencies() noexcept {
  return dependencies;
}

void reset_unit_range_check_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint8_t __cdecl validate_unit_range_destination(
    std::uint32_t unit_index, std::uint8_t mode,
    std::uint8_t flags) noexcept {
  const auto* const record = reinterpret_cast<const void*>(
      kUnitRecords + (unit_index & 0xFFU) * kUnitRecordStride);
  const auto status = dependencies.status_unit_range_check_dependencies(record, nullptr) & 0xFFU;
  if (status == 7U ||
      (dependencies.global_flags() & 0x04U) != 0U) {
    const auto* const source = dependencies.coordinates_render_campaign_transition_second_page(
        record, nullptr);
    const auto packed = load_u16(source);
    std::array<std::uint8_t, 2> coordinates = {
        static_cast<std::uint8_t>(packed),
        static_cast<std::uint8_t>(packed >> 8U)};
    const auto expanded = dependencies.expand_range(
        record, nullptr, coordinates.data(), mode, flags, 0U);
    if ((expanded & 0xFFU) == 0xFFU) return 0U;
    return 1U;
  }
  return dependencies.default_result();
}

}  // namespace caocao::native
