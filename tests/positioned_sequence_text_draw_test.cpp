#include <positioned_sequence_text_draw_fixture.hpp>

#include <array>

namespace support = positioned_sequence_text_draw_test_support;

namespace {

int test_transition_and_wrap() {
  support::reset();
  std::array<std::uint8_t, 0x6c> receiver{};
  support::set_u32(receiver.data(), 0x68U, 1U);
  support::set_u32(receiver.data(), 0x60U, 3U);
  support::set_u32(receiver.data(), 0x64U, 0x1a0U);
  const std::array<std::uint8_t, 3> text{0x41U, 0x42U, 0U};
  caocao::native::draw_positioned_sequence_text(
      receiver.data(), nullptr,
      reinterpret_cast<const std::uint16_t*>(text.data()), 1, 1, 0);
  if (support::get_u32(receiver.data(), 0x68U) != 0U) return 1;
  if (support::get_u32(receiver.data(), 0x60U) != 9U) return 2;
  if (support::get_u32(receiver.data(), 0x64U) != 0x188U) return 3;
  if (support::context().copies != 5U) return 4;
  if (support::context().reversed_copy_directions != 0U) return 5;
  if (support::context().correct_copy_directions != 5U) return 6;
  if (support::context().tints != 5U) return 7;
  if (support::context().captures != 2U) return 8;
  return 0;
}

int test_hover_delay() {
  support::reset(0x0800U, 2U);
  std::array<std::uint8_t, 0x6c> receiver{};
  support::set_u32(receiver.data(), 0x64U, 0x170U);
  const std::array<std::uint16_t, 1> text{0U};
  caocao::native::draw_positioned_sequence_text(
      receiver.data(), nullptr, text.data(), 1, 0, 1);
  if (support::context().hovers != 1U) return 9;
  if (support::context().holds != 0U) return 10;
  return 0;
}

int test_mode_delays() {
  constexpr int expected[3] = {5, 10, 20};
  for (std::uint8_t index = 0; index < 3U; ++index) {
    support::reset(0U, index);
    std::array<std::uint8_t, 0x6c> receiver{};
    support::set_u32(receiver.data(), 0x64U, 0x170U);
    const std::array<std::uint16_t, 1> text{0U};
    caocao::native::draw_positioned_sequence_text(
        receiver.data(), nullptr, text.data(), 1, 0, 1);
    if (support::context().held_iterations != expected[index]) return 11;
  }
  return 0;
}

}  // namespace

int main() {
  int result = test_transition_and_wrap();
  if (result == 0) result = test_hover_delay();
  if (result == 0) result = test_mode_delays();
  caocao::native::reset_positioned_sequence_text_draw_dependencies();
  return result;
}
