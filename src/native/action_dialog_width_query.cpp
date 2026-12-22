#include <caocao/native/action_dialog_width_query.hpp>

#include <cstddef>
#include <cstdint>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::size_t kWindowOffset = 0x10U;
constexpr std::uint32_t kMeasureMessage = 0x1011U;
constexpr std::intptr_t kPrimaryText = 0x00486C48;
constexpr std::intptr_t kAlternateText = 0x00486BAD;
constexpr std::int32_t kMinimumMeasuredWidth = 0x33;
constexpr std::int32_t kPrimaryPadding = 0x36;
constexpr std::int32_t kAlternatePadding = 10;

std::intptr_t __stdcall system_send_message(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::intptr_t lparam) noexcept {
  return ::SendMessageA(static_cast<HWND>(window), message, wparam, lparam);
}

constexpr ActionDialogWidthQueryDependencies kDefaultDependencies = {
    &system_send_message,
};

ActionDialogWidthQueryDependencies dependencies = kDefaultDependencies;

template <typename T>
T load_value(const void* object, std::size_t offset) noexcept {
  T value{};
  const auto* const bytes = static_cast<const std::uint8_t*>(object);
  for (std::size_t index = 0; index < sizeof(T); ++index) {
    reinterpret_cast<std::uint8_t*>(&value)[index] = bytes[offset + index];
  }
  return value;
}

std::int32_t add_wrapping(std::int32_t left, std::int32_t right) noexcept {
  return static_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) + static_cast<std::uint32_t>(right));
}

}  // namespace

ActionDialogWidthQueryDependencies&
action_dialog_width_query_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_width_query_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::int32_t __fastcall query_action_dialog_width_46c4b9(
    void* receiver, void*, std::int32_t mode) noexcept {
  auto& hooks = dependencies;
  const auto window = load_value<void*>(receiver, kWindowOffset);
  if (mode != 0) {
    return add_wrapping(static_cast<std::int32_t>(hooks.send_message(
        window, kMeasureMessage, 0, kAlternateText)), kAlternatePadding);
  }
  const auto first = static_cast<std::int32_t>(hooks.send_message(
      window, kMeasureMessage, 0, kPrimaryText));
  std::int32_t measured = kMinimumMeasuredWidth;
  const auto shifted = add_wrapping(first, 5);
  if (shifted >= kMinimumMeasuredWidth) {
    const auto second = static_cast<std::int32_t>(hooks.send_message(
        window, kMeasureMessage, 0, kPrimaryText));
    measured = add_wrapping(second, 5);
  }
  return add_wrapping(measured, kPrimaryPadding);
}

}  // namespace caocao::native
