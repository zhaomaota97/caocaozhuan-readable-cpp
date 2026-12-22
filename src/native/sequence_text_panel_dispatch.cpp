#include <caocao/native/sequence_text_panel_dispatch.hpp>

#include <caocao/native/dialog_pause_reveal.hpp>
#include <caocao/native/dialog_pause_text_panel.hpp>
#include <caocao/native/text_scanning.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kFixedPauseReceiver = 0x004B3C80U;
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

void __fastcall default_reveal_panel(
    void* receiver, void* unused_edx, std::uint32_t side,
    const std::uint16_t* text, std::uint32_t action) noexcept {
  reveal_dialog_pause_panel(
      receiver, unused_edx, side, text, action);
}

void __fastcall default_draw_panel(
    void* receiver, void* unused_edx, std::uint32_t side,
    const std::uint16_t* text, std::uint32_t action) noexcept {
  draw_dialog_pause_text_panel(
      receiver, unused_edx, side, text, action);
}

SequenceTextPanelDependencies dependencies = {
    &default_select_value,
    &default_copy_text,
    &default_reveal_panel,
    &default_draw_panel,
};

const void* source_from_word(std::uint32_t source) noexcept {
  return reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(source));
}

const std::uint16_t* selected_text(
    SequenceTextPanelDependencies& hooks,
    std::array<std::uint8_t, 0x400>& storage,
    std::uint32_t source) noexcept {
  (void)hooks.copy_text(
      nullptr, storage.data(),
      static_cast<const std::uint8_t*>(source_from_word(source)));
  return reinterpret_cast<const std::uint16_t*>(storage.data());
}

}  // namespace

SequenceTextPanelDependencies&
sequence_text_panel_dependencies() noexcept {
  return dependencies;
}

void reset_sequence_text_panel_dependencies() noexcept {
  dependencies = {
      &default_select_value,
      &default_copy_text,
      &default_reveal_panel,
      &default_draw_panel,
  };
}

std::uint32_t __cdecl reveal_selected_sequence_text(
    void* command_stream) noexcept {
  auto& hooks = sequence_text_panel_dependencies();
  const auto side = hooks.select_value(command_stream, nullptr, 0x26U);
  if (static_cast<std::uint16_t>(side) == kWordSentinel) return 5U;

  const auto source = hooks.select_value(command_stream, nullptr, 5U);
  if (source == kDwordSentinel) return 5U;

  const auto action = hooks.select_value(command_stream, nullptr, 0x4CU);
  if (static_cast<std::uint16_t>(action) == kWordSentinel) return 5U;

  std::array<std::uint8_t, 0x400> storage{};
  hooks.reveal_panel(
      reinterpret_cast<void*>(kFixedPauseReceiver), nullptr,
      static_cast<std::uint16_t>(side), selected_text(hooks, storage, source),
      static_cast<std::uint8_t>(action));
  return 1U;
}

std::uint32_t __cdecl draw_selected_sequence_text(
    void* command_stream) noexcept {
  auto& hooks = sequence_text_panel_dependencies();
  const auto side = hooks.select_value(command_stream, nullptr, 0x26U);
  if (static_cast<std::uint16_t>(side) == kWordSentinel) return 5U;

  const auto source = hooks.select_value(command_stream, nullptr, 5U);
  if (source == kDwordSentinel) return 5U;

  const auto mode = hooks.select_value(command_stream, nullptr, 0x26U);
  if (static_cast<std::uint16_t>(mode) == kWordSentinel) return 5U;

  std::array<std::uint8_t, 0x400> storage{};
  hooks.draw_panel(
      reinterpret_cast<void*>(kFixedPauseReceiver), nullptr,
      static_cast<std::uint16_t>(side), selected_text(hooks, storage, source),
      static_cast<std::uint16_t>(mode));
  return 1U;
}

}  // namespace caocao::native
