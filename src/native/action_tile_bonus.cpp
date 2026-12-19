#include <caocao/native/action_tile_bonus.hpp>

#include <caocao/native/action_chance.hpp>
#include <caocao/native/tile_lookup.hpp>

namespace caocao::native {
namespace {

std::uint8_t __cdecl default_tile_code(
    const std::uint8_t* coordinates) noexcept {
  return action_code_at_tile_435991(coordinates);
}

constexpr ActionTileBonusDependencies kDefaultDependencies = {
    &default_tile_code,
    &unit_chance_stat_43f84d,
};

ActionTileBonusDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionTileBonusDependencies& action_tile_bonus_dependencies() noexcept {
  return dependencies;
}

void reset_action_tile_bonus_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::int32_t __fastcall action_tile_bonus_43a4bf(
    const void* object, void*,
    const std::uint8_t* coordinates) noexcept {
  auto& hooks = action_tile_bonus_dependencies();
  const auto tile_code = hooks.tile_code(coordinates);
  if (tile_code >= 0x12U && tile_code <= 0x16U) return 8;

  const auto first = hooks.chance_stat(object, nullptr) & 0xFFU;
  if (first <= 10U) return 0;
  const auto second = hooks.chance_stat(object, nullptr) & 0xFFU;
  return static_cast<std::int32_t>(second - 10U);
}

}  // namespace caocao::native
