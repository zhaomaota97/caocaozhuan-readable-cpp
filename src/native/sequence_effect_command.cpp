#include <caocao/native/sequence_effect_command.hpp>

#include <caocao/native/trivial_calls.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kEffectReceiver = 0x004B3C80U;

std::uint32_t __fastcall default_read_selector(
    void* command_stream, void* unused_edx,
    std::uint32_t selector) noexcept {
  return select_packed_value_4183f7(
      command_stream, unused_edx, selector);
}

void __fastcall default_apply_command(
    void* receiver, void*, std::uint32_t side,
    std::uint32_t action, std::uint32_t value) noexcept {
  using RawEntry = void(__thiscall*)(void*, int, std::uint8_t, int);
  reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x00448394U))(
      receiver, static_cast<int>(side), static_cast<std::uint8_t>(action),
      static_cast<int>(value));
}

void __fastcall default_apply_clear_command(
    void* receiver, void*, std::uint32_t side,
    std::uint32_t action, std::uint32_t value) noexcept {
  using RawEntry = void(__thiscall*)(void*, int, char, int);
  reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x0044847BU))(
      receiver, static_cast<int>(side), static_cast<char>(action),
      static_cast<int>(value));
}

constexpr SequenceEffectCommandDependencies kDefaultDependencies = {
    &default_read_selector,
    &default_apply_command,
    &default_apply_clear_command,
};

SequenceEffectCommandDependencies dependencies = kDefaultDependencies;

template <typename Apply>
std::uint32_t dispatch_effect_command(
    void* command_stream, std::uint32_t action_selector,
    Apply&& apply) noexcept {
  auto& hooks = sequence_effect_command_dependencies();
  const auto side = hooks.read_selector(command_stream, nullptr, 0x26U);
  if (static_cast<std::uint16_t>(side) == 0x8000U) return 5U;

  const auto action =
      hooks.read_selector(command_stream, nullptr, action_selector);
  if (static_cast<std::uint16_t>(action) == 0x8000U) return 5U;

  const auto value = hooks.read_selector(command_stream, nullptr, 0x26U);
  if (static_cast<std::uint16_t>(value) == 0x8000U) return 5U;

  apply(reinterpret_cast<void*>(kEffectReceiver), nullptr,
        static_cast<std::uint16_t>(side),
        static_cast<std::uint8_t>(action),
        static_cast<std::uint16_t>(value));
  return 1U;
}

}  // namespace

SequenceEffectCommandDependencies&
sequence_effect_command_dependencies() noexcept {
  return dependencies;
}

void reset_sequence_effect_command_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl dispatch_sequence_effect_command(
    void* command_stream) noexcept {
  return dispatch_effect_command(
      command_stream, 0x4DU,
      sequence_effect_command_dependencies().apply_command);
}

std::uint32_t __cdecl dispatch_sequence_effect_clear_command(
    void* command_stream) noexcept {
  return dispatch_effect_command(
      command_stream, 0x4EU,
      sequence_effect_command_dependencies().apply_clear_command);
}

}  // namespace caocao::native
