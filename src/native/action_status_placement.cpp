#include <caocao/native/action_status_placement.hpp>

#include <caocao/native/game_globals.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

std::uint32_t __fastcall default_read_selector(
    void* command_stream, void* unused_edx,
    std::uint32_t selector) noexcept {
  return select_packed_value_4183f7(
      command_stream, unused_edx, selector);
}

bool __cdecl default_mode_is_three() noexcept {
  return global_byte_4ac63c_equals_3_40b922();
}

void __cdecl default_apply_combined(
    std::uint32_t first, std::uint32_t second, std::uint32_t kind,
    std::uint32_t flag, std::uint32_t fifth,
    std::uint32_t sixth) noexcept {
  using RawEntry = void(__cdecl*)(std::uint8_t, std::uint8_t, std::uint8_t,
                                  std::uint8_t, std::int32_t,
                                  std::int32_t);
  reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x00456140U))(
      static_cast<std::uint8_t>(first), static_cast<std::uint8_t>(second),
      static_cast<std::uint8_t>(kind), static_cast<std::uint8_t>(flag),
      static_cast<std::int32_t>(fifth), static_cast<std::int32_t>(sixth));
}

void __cdecl default_apply_single(
    std::uint32_t first, std::uint32_t second, std::uint32_t flag,
    std::uint32_t fifth) noexcept {
  using RawEntry = void(__cdecl*)(std::uint8_t, std::uint8_t, std::uint8_t,
                                  std::uint8_t);
  reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x004567C1U))(
      static_cast<std::uint8_t>(first), static_cast<std::uint8_t>(second),
      static_cast<std::uint8_t>(flag), static_cast<std::uint8_t>(fifth));
}

constexpr ActionStatusPlacementDependencies kDefaultDependencies = {
    &default_read_selector,
    &default_mode_is_three,
    &default_apply_combined,
    &default_apply_single,
};

ActionStatusPlacementDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionStatusPlacementDependencies&
action_status_placement_dependencies() noexcept {
  return dependencies;
}

void reset_action_status_placement_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl dispatch_action_status_placement(
    void* command_stream) noexcept {
  auto& hooks = action_status_placement_dependencies();
  const auto first = hooks.read_selector(command_stream, nullptr, 4U);
  if (first == 0x80000000U) return 5U;

  const auto second = hooks.read_selector(command_stream, nullptr, 4U);
  if (second == 0x80000000U) return 5U;

  const auto kind = hooks.read_selector(command_stream, nullptr, 0x10U);
  if (static_cast<std::uint16_t>(kind) == 0x8000U) return 5U;

  const auto fifth_selector =
      hooks.read_selector(command_stream, nullptr, 0x26U);
  if (static_cast<std::uint16_t>(fifth_selector) == 0x8000U) return 5U;

  const auto sixth_selector =
      hooks.read_selector(command_stream, nullptr, 0x26U);
  if (static_cast<std::uint16_t>(sixth_selector) == 0x8000U) return 5U;

  const auto fifth = static_cast<std::uint16_t>(fifth_selector) == 0xFFFFU
      ? 0U : static_cast<std::uint16_t>(fifth_selector);
  const auto sixth = static_cast<std::uint16_t>(sixth_selector) == 0xFFFFU
      ? 0U : static_cast<std::uint16_t>(sixth_selector);
  const auto first_byte = static_cast<std::uint8_t>(first);
  const auto second_byte = static_cast<std::uint8_t>(second);

  if (hooks.mode_is_three()) {
    const auto kind_word = static_cast<std::uint16_t>(kind);
    if (kind_word == 0U) {
      hooks.apply_combined(
          first_byte, second_byte, 0x1AU, 0U, fifth, sixth);
    } else if (kind_word == 1U) {
      hooks.apply_single(first_byte, second_byte, 0U, fifth);
    }
  }
  return 1U;
}

}  // namespace caocao::native
