#include <caocao/native/action_status_dispatch.hpp>

#include <caocao/native/game_globals.hpp>
#include <caocao/native/text_scanning.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <array>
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

std::uint8_t* default_copy_text(
    std::uint8_t* output, const std::uint8_t* source) noexcept {
  return copy_text_until_line_marker_4179a5(
      nullptr, output, source);
}

void __cdecl default_display_status_text(
    const std::uint16_t* text, std::uint32_t first,
    std::uint32_t second) noexcept {
  using RawEntry = void(__cdecl*)(
      const std::uint16_t*, std::int32_t, std::uint32_t);
  reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x00459777U))(text, first, second);
}

constexpr ActionStatusDispatchDependencies kDefaultDependencies = {
    &default_read_selector,
    &default_mode_is_three,
    &default_copy_text,
    &default_display_status_text,
};

ActionStatusDispatchDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionStatusDispatchDependencies&
action_status_dispatch_dependencies() noexcept {
  return dependencies;
}

void reset_action_status_dispatch_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl dispatch_action_status_text(
    void* command_stream) noexcept {
  auto& hooks = action_status_dispatch_dependencies();
  const auto first = hooks.read_selector(command_stream, nullptr, 2U);
  if (static_cast<std::uint16_t>(first) == 0x8000U) return 5U;

  const auto second = hooks.read_selector(command_stream, nullptr, 2U);
  if (static_cast<std::uint16_t>(second) == 0x8000U) return 5U;

  const auto source = hooks.read_selector(command_stream, nullptr, 5U);
  if (source == 0x80000000U) return 5U;

  if (!hooks.mode_is_three() ||
      static_cast<std::uint16_t>(second) == 0xFFFFU) {
    return 1U;
  }

  std::array<std::uint8_t, 0x404> text{};
  hooks.copy_text(
      text.data(), reinterpret_cast<const std::uint8_t*>(
          static_cast<std::uintptr_t>(source)));
  hooks.display_status_text(
      reinterpret_cast<const std::uint16_t*>(text.data()),
      static_cast<std::uint16_t>(first),
      static_cast<std::uint16_t>(second));
  return 1U;
}

}  // namespace caocao::native
