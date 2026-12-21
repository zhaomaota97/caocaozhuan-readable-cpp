#include <caocao/native/action_neighbor_decision.hpp>

#include <caocao/native/action_neighbor_occupancy.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kLowByteMask = 0xFFU;
constexpr std::uint32_t kHighByteMask = 0xFFFFFF00U;
constexpr std::uint8_t kEmpty = 0xFFU;

std::uint32_t __cdecl default_occupancy(
    std::uint32_t packed_unit, std::uint32_t packed_target) noexcept {
  return target_in_neighbor_occupancy_4402fc(
      packed_unit, packed_target);
}

std::uint32_t __cdecl default_compare_pair(
    const std::uint8_t* left, const std::uint8_t* right) noexcept {
  return equal_first_two_bytes_43b420(left, right);
}

std::uint32_t __fastcall default_state(
    const void* object, void*) noexcept {
  return field_u8_425ad0(object);
}

std::uint8_t* __fastcall default_copy_pair(
    void* destination, void*, const std::uint8_t* source) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(destination);
  bytes[0] = source[0];
  bytes[1] = source[1];
  return bytes;
}

void __fastcall default_set_state(
    void* object, void*, std::uint32_t state) noexcept {
  store_byte_if_at_most_seven_442669(
      object, static_cast<std::uint8_t>(state));
}

constexpr ActionNeighborDecisionDependencies kDefaultDependencies = {
    &default_occupancy,
    &default_compare_pair,
    &default_state,
    &default_copy_pair,
    &default_set_state,
};

ActionNeighborDecisionDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionNeighborDecisionDependencies&
action_neighbor_decision_dependencies() noexcept {
  return dependencies;
}

void reset_action_neighbor_decision_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall target_neighbor_decision_440252(
    void* object, void* unused_edx) noexcept {
  auto& hooks = action_neighbor_decision_dependencies();
  auto* const bytes = static_cast<std::uint8_t*>(object);
  const auto address =
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(object));
  const auto packed_target =
      (address & kHighByteMask) | bytes[8];

  if (bytes[8] != kEmpty) {
    const auto packed_unit =
        (address & kHighByteMask) | bytes[4];
    return hooks.occupancy(packed_unit, packed_target) != 0U ? 1U : 0U;
  }

  if (hooks.compare_pair(bytes + 9, bytes + 6) == 0U) return 0U;
  const auto first_state =
      static_cast<std::uint8_t>(hooks.state(object, unused_edx) & kLowByteMask);
  if (first_state != 0U) {
    const auto second_state = static_cast<std::uint8_t>(
        hooks.state(object, unused_edx) & kLowByteMask);
    if (second_state != 4U) return 1U;
  }

  (void)hooks.copy_pair(bytes + 9, unused_edx, bytes + 6);
  hooks.set_state(object, unused_edx, 3U);
  return 1U;
}

}  // namespace caocao::native
