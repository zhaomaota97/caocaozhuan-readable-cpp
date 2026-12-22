#include <caocao/native/unit_move_animation.hpp>

#include <caocao/native/action_record_variant.hpp>
#include <caocao/native/exact_helpers.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

std::uint32_t __fastcall default_identity(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_add_available_actions(record);
}

std::uint8_t __fastcall default_class(
    const void* record, void* unused_edx) noexcept {
  return action_record_class(record, unused_edx);
}

constexpr UnitMoveAnimationDependencies kDefaultDependencies = {
    &default_identity,
    &default_class,
};

UnitMoveAnimationDependencies dependencies = kDefaultDependencies;

}  // namespace

UnitMoveAnimationDependencies& unit_move_animation_dependencies() noexcept {
  return dependencies;
}

void reset_unit_move_animation_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl requires_animated_unit_move(
    const void* unit_record) noexcept {
  auto& hooks = unit_move_animation_dependencies();
  const auto identity = hooks.unit_identity(unit_record, nullptr);
  const auto unit_class = hooks.unit_class(unit_record, nullptr);
  if (identity >= 0xa2U && identity <= 0xa9U) return 1U;
  return unit_class == 0x31U || unit_class == 0x32U ? 1U : 0U;
}

}  // namespace caocao::native
