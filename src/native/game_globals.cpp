#include <caocao/native/game_globals.hpp>

namespace caocao::native {

namespace {

std::uint32_t global_4bc014 = 0;
std::uint32_t global_4bcb88 = 0;
std::uint32_t global_48ecd4 = 0;
std::uint32_t global_4bcc48 = 0;

}  // namespace

std::uint32_t write_global_4bc014(std::uint32_t value) noexcept {
  global_4bc014 = value;
  return value;
}

std::uint32_t clear_global_4bcb88() noexcept {
  global_4bcb88 = 0;
  return 0;
}

std::uint32_t write_global_48ecd4(std::uint32_t value) noexcept {
  global_48ecd4 = value;
  return value;
}

std::uint32_t exchange_global_4bcc48(std::uint32_t value) noexcept {
  const std::uint32_t previous = global_4bcc48;
  global_4bcc48 = value;
  return previous;
}

std::uint32_t next_random_47fae7() noexcept {
  global_48ecd4 = global_48ecd4 * 0x41c64e6dU + 0x3039U;
  return (global_48ecd4 & 0x7fff0000U) >> 16U;
}

GlobalStateSnapshot global_state_snapshot() noexcept {
  return {global_4bc014, global_4bcb88, global_48ecd4, global_4bcc48};
}

}  // namespace caocao::native
