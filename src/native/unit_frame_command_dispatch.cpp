#include <caocao/native/unit_frame_command_dispatch.hpp>

#include <caocao/native/trivial_calls.hpp>
#include <caocao/native/unit_frame_movement.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kUnitFrameContainer = 0x004B2B98U;
constexpr std::uint32_t kWordSentinel = 0x00008000U;

std::uint32_t __fastcall default_select_value(
    void* command_stream, void* unused_edx,
    std::uint32_t selector) noexcept {
  return select_packed_value_4183f7(
      command_stream, unused_edx, selector);
}

void __fastcall default_show_frame(
    void* object, void* unused_edx, std::uint32_t identity,
    std::uint32_t x, std::int32_t y) noexcept {
  show_unit_frame_4331be(object, unused_edx, identity, x, y);
}

void __fastcall default_move_frame(
    void* object, void* unused_edx, std::uint32_t identity,
    std::int32_t target_x, std::int32_t target_y) noexcept {
  move_unit_frame_432af4(
      object, unused_edx, identity, target_x, target_y);
}

UnitFrameCommandDependencies dependencies = {
    &default_select_value,
    &default_show_frame,
    &default_move_frame,
};

struct ParsedFrameCommand {
  std::uint16_t identity;
  std::uint16_t x;
  std::uint16_t y;
  std::uint32_t error;
};

ParsedFrameCommand parse_frame_command(
    UnitFrameCommandDependencies& hooks, void* command_stream) noexcept {
  const auto identity = hooks.select_value(command_stream, nullptr, 2U);
  if (static_cast<std::uint16_t>(identity) == kWordSentinel) {
    return {0U, 0U, 0U, 5U};
  }

  const auto x = hooks.select_value(command_stream, nullptr, 4U);
  if (static_cast<std::uint16_t>(x) == kWordSentinel) {
    return {0U, 0U, 0U, 5U};
  }

  const auto y = hooks.select_value(command_stream, nullptr, 4U);
  if (static_cast<std::uint16_t>(y) == kWordSentinel) {
    return {0U, 0U, 0U, 5U};
  }

  return {
      static_cast<std::uint16_t>(identity),
      static_cast<std::uint16_t>(x),
      static_cast<std::uint16_t>(y),
      0U,
  };
}

}  // namespace

UnitFrameCommandDependencies& unit_frame_command_dependencies() noexcept {
  return dependencies;
}

void reset_unit_frame_command_dependencies() noexcept {
  dependencies = {
      &default_select_value,
      &default_show_frame,
      &default_move_frame,
  };
}

std::uint32_t __cdecl show_selected_unit_frame(
    void* command_stream) noexcept {
  auto& hooks = unit_frame_command_dependencies();
  const auto command = parse_frame_command(hooks, command_stream);
  if (command.error != 0U) return command.error;
  if (command.identity >= 0x200U) return 0U;
  hooks.show_frame(
      reinterpret_cast<void*>(kUnitFrameContainer), nullptr,
      command.identity, command.x, static_cast<std::int32_t>(command.y));
  return 1U;
}

std::uint32_t __cdecl move_selected_unit_frame(
    void* command_stream) noexcept {
  auto& hooks = unit_frame_command_dependencies();
  const auto command = parse_frame_command(hooks, command_stream);
  if (command.error != 0U) return command.error;
  if (command.identity >= 0x200U) return 0U;
  hooks.move_frame(
      reinterpret_cast<void*>(kUnitFrameContainer), nullptr,
      command.identity, static_cast<std::int32_t>(command.x),
      static_cast<std::int32_t>(command.y));
  return 1U;
}

}  // namespace caocao::native
