#include <caocao/native/action_chance.hpp>

#include <caocao/native/action_range.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/tile_lookup.hpp>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kClassTableBase = 0x004AE4E0U;
constexpr std::uint32_t kClassTableStride = 0x3CU;
constexpr std::uint8_t kClassCount = 0x1BU;

std::uint8_t __cdecl default_tile_action_code(
    const std::uint8_t* coordinates) noexcept {
  return action_code_at_tile(coordinates);
}

const ActionChanceDependencies kDefaultDependencies = {
    &action_class_default_action_class,
    &pointer_offset_default_coordinates,
    &default_tile_action_code,
    reinterpret_cast<const std::uint8_t*>(kClassTableBase),
};

ActionChanceDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionChanceDependencies& action_chance_dependencies() noexcept {
  return dependencies;
}

void reset_action_chance_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall unit_chance_stat(
    const void* unit_record, void*) noexcept {
  auto& hooks = action_chance_dependencies();
  const auto gate_class = static_cast<std::uint8_t>(
      hooks.unit_class(unit_record, nullptr));
  if (gate_class >= kClassCount) return 0;

  const auto* coordinates = reinterpret_cast<const std::uint8_t*>(
      hooks.coordinates(unit_record));
  const auto action_code = hooks.tile_action_code(coordinates);
  const auto table_class = static_cast<std::uint8_t>(
      hooks.unit_class(unit_record, nullptr));
  const auto* const row =
      hooks.class_table + static_cast<std::uint32_t>(table_class) *
                              kClassTableStride;
  const auto value = indexed_byte_unit_chance_stat(row, action_code);
  return value == 0xFFU ? 0U : value;
}

}  // namespace caocao::native
