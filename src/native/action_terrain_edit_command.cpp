#include <caocao/native/action_terrain_edit_command.hpp>

#include <caocao/native/status_marker.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kDwordSentinel = 0x80000000U;
constexpr std::uint32_t kWordSentinel = 0x8000U;
constexpr std::uint32_t kUnresolvedValue = 0xffffU;
constexpr std::uintptr_t kFixedTerrainReceiver = 0x004b5df0U;

std::uint32_t __fastcall default_select_value(
    void* command, void* unused_edx, std::uint32_t selector) noexcept {
  return select_packed_value(command, unused_edx, selector);
}

void __fastcall default_add_terrain(
    void*, void*, std::uint32_t first, std::uint32_t second,
    std::uint32_t marker, std::uint32_t flag,
    std::uint32_t set_origin, std::uint32_t skip_effect_side_effects) noexcept {
  place_status_marker(
      static_cast<std::uint8_t>(first),
      static_cast<std::uint8_t>(second),
      static_cast<std::uint8_t>(marker),
      static_cast<std::uint8_t>(flag),
      static_cast<std::int32_t>(set_origin),
      static_cast<std::int32_t>(skip_effect_side_effects));
}

void __fastcall default_remove_terrain(
    void*, void*, std::uint32_t first, std::uint32_t second,
    std::uint32_t flag, std::uint32_t set_origin) noexcept {
  remove_status_marker(
      static_cast<std::uint8_t>(first),
      static_cast<std::uint8_t>(second),
      static_cast<std::uint8_t>(flag),
      static_cast<std::int32_t>(set_origin));
}

constexpr ActionTerrainEditCommandDependencies kDefaultDependencies = {
    &default_select_value,
    &default_add_terrain,
    &default_remove_terrain,
};

ActionTerrainEditCommandDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionTerrainEditCommandDependencies&
action_terrain_edit_command_dependencies() noexcept {
  return dependencies;
}

void reset_action_terrain_edit_command_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl dispatch_action_terrain_edit_command(
    void* command) noexcept {
  auto& hooks = dependencies;

  const auto terrain_raw = hooks.select_value(command, nullptr, 0x42U);
  if (static_cast<std::uint16_t>(terrain_raw) == kWordSentinel) return 5U;

  const auto mode_raw = hooks.select_value(command, nullptr, 0x43U);
  if (static_cast<std::uint16_t>(mode_raw) == kWordSentinel) return 5U;

  const auto third_raw = hooks.select_value(command, nullptr, 0x44U);
  if (static_cast<std::uint16_t>(third_raw) == kWordSentinel) return 5U;

  const auto first = hooks.select_value(command, nullptr, 4U);
  if (first == kDwordSentinel) return 5U;

  const auto second = hooks.select_value(command, nullptr, 4U);
  if (second == kDwordSentinel) return 5U;

  auto added = hooks.select_value(command, nullptr, 0x26U);
  if (static_cast<std::uint16_t>(added) == kWordSentinel) return 5U;

  auto removed = hooks.select_value(command, nullptr, 0x26U);
  if (static_cast<std::uint16_t>(removed) == kWordSentinel) return 5U;

  if (static_cast<std::uint16_t>(added) == kUnresolvedValue) added = 0U;
  if (static_cast<std::uint16_t>(removed) == kUnresolvedValue) removed = 0U;

  if (static_cast<std::uint16_t>(mode_raw) == 0U) {
    hooks.add_terrain(
        reinterpret_cast<void*>(kFixedTerrainReceiver), nullptr,
        first & 0xffU, second & 0xffU, third_raw & 0xffU,
        terrain_raw & 0xffU, added & 0xffffU, removed & 0xffffU);
  } else {
    hooks.remove_terrain(
        reinterpret_cast<void*>(kFixedTerrainReceiver), nullptr,
        first & 0xffU, second & 0xffU, terrain_raw & 0xffU,
        added & 0xffffU);
  }
  return 1U;
}

}  // namespace caocao::native
