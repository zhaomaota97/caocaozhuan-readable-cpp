#include <caocao/native/game_globals.hpp>

namespace caocao::native {

namespace {

std::uint32_t global_4bc014 = 0;
std::uint32_t global_4bcb88 = 0;
std::uint32_t global_48ecd4 = 0;
std::uint32_t global_4bcc48 = 0;
std::uint32_t global_4abf98 = 0x4abf98U;
std::uint32_t global_4af4bc = 0x4af4bcU;
std::uint16_t global_498074 = 0x8074U;
std::uint32_t global_4ae4c0 = 1U;
std::uint16_t global_497ae0 = 0U;
std::uint32_t global_492e20 = 0x00492e20U;
std::uint32_t global_492e08 = 0x00492e08U;
std::uint32_t global_4ae4bc = 0x004ae4bcU;
std::uint32_t global_4b69b0 = 0x004b69b0U;
std::uint32_t global_4b69b4 = 0x000069b4U;
std::uint16_t global_4b0772 = 0x0772U;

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

void clear_initialization_globals_4297a8() noexcept {
  global_4abf98 = 0;
  global_4af4bc = 0;
  global_498074 = 0;
}

void clear_global_492e20() noexcept {
  global_492e20 = 0;
}

void clear_global_492e08() noexcept {
  global_492e08 = 0;
}

void clear_global_4ae4bc() noexcept {
  global_4ae4bc = 0;
}

void discard_global_word_4b0772() noexcept {
  (void)global_4b0772;
}

void initialize_global_pair_4b69b0() noexcept {
  global_4b69b0 = 0xffffffffU;
  global_4b69b4 = 0;
}

std::uint32_t consume_global_4ae4c0() noexcept {
  const bool was_set = global_4ae4c0 != 0;
  global_4ae4c0 = 0;
  return was_set ? 1U : 0U;
}

std::uint32_t global_497ae0_is_not_ffff() noexcept {
  return global_497ae0 != 0xffffU ? 1U : 0U;
}

void set_differential_global_value(std::uint32_t address,
                                   std::uint32_t value) noexcept {
  switch (address) {
    case 0x004ae4c0U: global_4ae4c0 = value; break;
    case 0x00497ae0U: global_497ae0 = static_cast<std::uint16_t>(value); break;
    default: break;
  }
}

GlobalStateSnapshot global_state_snapshot() noexcept {
  return {global_4bc014, global_4bcb88, global_48ecd4, global_4bcc48,
          global_4abf98, global_4af4bc, global_498074, global_4ae4c0,
          global_497ae0, global_492e20, global_492e08, global_4ae4bc,
          global_4b69b0, global_4b69b4, global_4b0772};
}

}  // namespace caocao::native
