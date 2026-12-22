#include <caocao/native/positioned_sequence_text.hpp>

#include <caocao/native/text_scanning.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kTextReceiver = 0x004B2B98U;

std::uint32_t __fastcall default_read_selector(
    void* command_stream, void* unused_edx,
    std::uint32_t selector) noexcept {
  return select_packed_value_4183f7(
      command_stream, unused_edx, selector);
}

std::uint8_t* default_copy_text(
    std::uint8_t* output, const std::uint8_t* source) noexcept {
  return copy_text_until_line_marker_4179a5(nullptr, output, source);
}

void __fastcall default_draw_text(
    void* receiver, void*, const std::uint16_t* text,
    std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  using RawEntry = void(__thiscall*)(
      void*, std::uint16_t*, int, int, int);
  reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x004327EFU))(
      receiver, const_cast<std::uint16_t*>(text), static_cast<int>(first),
      static_cast<int>(second), static_cast<int>(third));
}

constexpr PositionedSequenceTextDependencies kDefaultDependencies = {
    &default_read_selector,
    &default_copy_text,
    &default_draw_text,
};

PositionedSequenceTextDependencies dependencies = kDefaultDependencies;

}  // namespace

PositionedSequenceTextDependencies&
positioned_sequence_text_dependencies() noexcept {
  return dependencies;
}

void reset_positioned_sequence_text_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl dispatch_positioned_sequence_text(
    void* command_stream) noexcept {
  auto& hooks = positioned_sequence_text_dependencies();
  const auto source = hooks.read_selector(command_stream, nullptr, 5U);
  if (source == 0x80000000U) return 5U;

  const auto first = hooks.read_selector(command_stream, nullptr, 0x26U);
  if (static_cast<std::uint16_t>(first) == 0x8000U) return 5U;

  const auto second = hooks.read_selector(command_stream, nullptr, 0x26U);
  if (static_cast<std::uint16_t>(second) == 0x8000U) return 5U;

  const auto third = hooks.read_selector(command_stream, nullptr, 0x26U);
  if (static_cast<std::uint16_t>(third) == 0x8000U) return 5U;

  const auto normalize = [](std::uint32_t value) {
    const auto word = static_cast<std::uint16_t>(value);
    return word == 0xFFFFU ? 0U : static_cast<std::uint32_t>(word);
  };

  std::array<std::uint8_t, 0x404> text{};
  hooks.copy_text(
      text.data(), reinterpret_cast<const std::uint8_t*>(
          static_cast<std::uintptr_t>(source)));
  hooks.draw_text(
      reinterpret_cast<void*>(kTextReceiver), nullptr,
      reinterpret_cast<const std::uint16_t*>(text.data()),
      normalize(first), normalize(second), normalize(third));
  return 1U;
}

}  // namespace caocao::native
