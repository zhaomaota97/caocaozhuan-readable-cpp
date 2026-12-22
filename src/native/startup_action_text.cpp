#include <caocao/native/startup_action_text.hpp>

#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/startup_splash.hpp>
#include <caocao/native/text_scanning.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kWordSentinel = 0x00008000U;
constexpr std::uint32_t kDwordSentinel = 0x80000000U;

std::uint32_t __fastcall default_select_value(
    void* command_stream, void* unused_edx,
    std::uint32_t selector) noexcept {
  return select_packed_value_4183f7(
      command_stream, unused_edx, selector);
}

std::uint8_t* default_copy_text(
    const void* unused_object, std::uint8_t* output,
    const std::uint8_t* source) noexcept {
  return copy_text_until_line_marker_4179a5(
      unused_object, output, source);
}

std::uint8_t __cdecl default_subtract_byte(
    std::uint32_t first, std::uint32_t second) noexcept {
  return byte_saturating_subtract_47fad0(first, second);
}

void __fastcall default_store_configuration_byte(
    void* record, void*, std::uint32_t value) noexcept {
  set_configuration_byte_06(
      static_cast<std::uint8_t*>(record), value);
}

void __cdecl default_show_splash(
    std::uint32_t selector, const char* text) noexcept {
  show_startup_splash_40b940(selector, text);
}

StartupActionDependencies dependencies = {
    &default_select_value,
    &default_copy_text,
    &default_subtract_byte,
    &default_store_configuration_byte,
    &default_show_splash,
};

}  // namespace

StartupActionDependencies& startup_action_dependencies() noexcept {
  return dependencies;
}

void reset_startup_action_dependencies() noexcept {
  dependencies = {
      &default_select_value,
      &default_copy_text,
      &default_subtract_byte,
      &default_store_configuration_byte,
      &default_show_splash,
  };
}

std::uint32_t __cdecl show_selected_startup_action_text(
    void* command_stream) noexcept {
  auto& hooks = startup_action_dependencies();
  const auto selector = hooks.select_value(
      command_stream, nullptr, 4U);
  if (static_cast<std::uint16_t>(selector) == kWordSentinel) return 5U;

  const auto source = hooks.select_value(
      command_stream, nullptr, 5U);
  if (source == kDwordSentinel) return 5U;

  std::array<std::uint8_t, 0x400> storage{};
  hooks.copy_text(
      nullptr, storage.data(),
      reinterpret_cast<const std::uint8_t*>(
          static_cast<std::uintptr_t>(source)));
  const auto configured = hooks.subtract_byte(
      static_cast<std::uint8_t>(selector), 1U);
  hooks.store_configuration_byte(
      global_state_4b0770(), nullptr, configured);
  hooks.show_splash(
      static_cast<std::uint8_t>(selector),
      reinterpret_cast<const char*>(storage.data()));
  return 1U;
}

}  // namespace caocao::native
