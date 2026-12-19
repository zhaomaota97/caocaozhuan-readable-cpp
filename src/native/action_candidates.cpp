#include <caocao/native/action_candidates.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>

namespace caocao::native {
namespace {

constexpr std::uint32_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;

const std::uint8_t* default_unit_coordinates(std::uint32_t unit) noexcept {
  const auto* const record = reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(
          kUnitRecordBase +
          (unit & 0xFFU) * kUnitRecordStride));
  return reinterpret_cast<const std::uint8_t*>(
      pointer_offset_403360(record));
}

std::uint8_t* __fastcall default_expand_from_position(
    const void* object, void*, std::uint16_t position,
    std::uint8_t flag, std::uint8_t* output, std::uint8_t mode,
    std::uint8_t first_limit, std::uint8_t second_limit) noexcept {
  return reinterpret_cast<ActionCandidateCursorEntry>(
      static_cast<std::uintptr_t>(0x00435D06U))(
          object, nullptr, position, flag, output, mode,
          first_limit, second_limit);
}

std::uint8_t* __fastcall default_expand_neighbors(
    const void* object, void*, std::uint8_t unit,
    std::uint8_t flag, std::uint8_t* output, std::uint8_t mode,
    std::uint8_t first_limit, std::uint8_t second_limit) noexcept {
  return action_expand_candidates_43652e(
      object, nullptr, unit, flag, output, mode,
      first_limit, second_limit);
}

constexpr ActionCandidateDependencies kDefaultDependencies = {
    &default_expand_neighbors,
    &default_expand_from_position,
    &default_unit_coordinates,
};

ActionCandidateDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionCandidateDependencies& action_candidate_dependencies() noexcept {
  return dependencies;
}

void reset_action_candidate_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint8_t* __fastcall action_expand_candidates_43652e(
    const void* object, void*, std::uint32_t unit,
    std::uint8_t flag, std::uint8_t* output, std::uint8_t mode,
    std::uint8_t first_limit, std::uint8_t second_limit) noexcept {
  auto& hooks = action_candidate_dependencies();
  std::uint8_t coordinates[2];
  (void)pointer_self_45f710(coordinates);
  copy_record_prefix(coordinates, hooks.unit_coordinates(unit));
  const auto position = static_cast<std::uint16_t>(
      static_cast<std::uint16_t>(coordinates[0]) |
      (static_cast<std::uint16_t>(coordinates[1]) << 8U));
  return hooks.expand_from_position(
      object, nullptr, position, flag, output, mode,
      first_limit, second_limit);
}

std::uint8_t* __fastcall action_seed_candidates_435aad(
    const void* object, void*, std::uint8_t unit,
    std::uint8_t branch, std::uint8_t flag, std::uint8_t* output,
    std::uint8_t first_limit, std::uint8_t second_limit) noexcept {
  auto& hooks = action_candidate_dependencies();
  if (branch == 0U) {
    output[0] = unit;
    output[1] = 0xFFU;
    return output;
  }
  if (branch == 1U) {
    return hooks.expand_neighbors(
        object, nullptr, unit, flag, output, 0,
        first_limit, second_limit);
  }
  return hooks.expand_neighbors(
      object, nullptr, unit, flag, output, 1, 0xFFU, 0xFFU);
}

}  // namespace caocao::native
