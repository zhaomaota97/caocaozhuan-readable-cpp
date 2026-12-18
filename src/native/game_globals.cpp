#include <caocao/native/game_globals.hpp>

#include <caocao/native/input_queue.hpp>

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
std::uint8_t global_4ae4b8 = 0x5aU;
std::uint8_t global_4aab90 = 0x5aU;
std::uint8_t global_4aeb48 = 0x5aU;
std::uint8_t global_4aab78 = 0x5aU;
std::uint8_t global_4af4b8 = 0x5aU;
std::uint8_t global_4ae4d8 = 0x5aU;
std::uint8_t global_4af4a0 = 0x5aU;
std::uint8_t global_4aeb60 = 0x5aU;
std::uint8_t global_4af488 = 0x5aU;
std::uint8_t global_4a1120 = 0x5aU;
std::uint32_t global_498070 = 0;
std::uint8_t global_4b422c = 0;
std::uint8_t global_4b422d = 0;
std::uint8_t global_4ac63c = 0;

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

std::uint32_t random_modulo_47fb13(std::uint32_t limit) noexcept {
  if (limit <= 1U) return 0;
  return next_random_47fae7() % limit;
}

std::uint8_t random_less_than_47fb32(std::uint32_t threshold) noexcept {
  return random_modulo_47fb13(100) < threshold ? 1U : 0U;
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

void clear_global_byte_4ae4b8_42b302() noexcept { global_4ae4b8 = 0; }
void clear_global_byte_4aab90_42b31b() noexcept { global_4aab90 = 0; }
void clear_global_byte_4aeb48_42b334() noexcept { global_4aeb48 = 0; }
void clear_global_byte_4aab78_42b34d() noexcept { global_4aab78 = 0; }
void clear_global_byte_4af4b8_42b366() noexcept { global_4af4b8 = 0; }
void clear_global_byte_4ae4d8_42b37f() noexcept { global_4ae4d8 = 0; }
void clear_global_byte_4af4a0_42b398() noexcept { global_4af4a0 = 0; }
void clear_global_byte_4aeb60_42b3b1() noexcept { global_4aeb60 = 0; }
void clear_global_byte_4af488_42b3ca() noexcept { global_4af488 = 0; }
void clear_global_byte_4a1120_42b3e3() noexcept { global_4a1120 = 0; }

std::uint32_t consume_global_4ae4c0() noexcept {
  const bool was_set = global_4ae4c0 != 0;
  global_4ae4c0 = 0;
  return was_set ? 1U : 0U;
}

std::uint32_t match_one_and_global_word_41f480(
    void* object, std::uint32_t expected_one,
    std::uint32_t expected_word) noexcept {
  if (expected_word != global_497ae0 || expected_one != 1U) return 0U;
  auto* const field = static_cast<std::uint8_t*>(object) + 0x14;
  field[0] = 0;
  field[1] = 0;
  field[2] = 0;
  field[3] = 0;
  return 1U;
}

std::uint32_t global_497ae0_is_not_ffff() noexcept {
  return global_497ae0 != 0xffffU ? 1U : 0U;
}

void clear_global_bit_498070_42852f(std::uint32_t bit) noexcept {
  const auto word = static_cast<std::uint16_t>(bit);
  if (word < 0x20U) {
    global_498070 &= ~(1U << (word & 0x1fU));
  }
}

void write_global_byte_4ac63c_40b900(std::uint8_t value) noexcept {
  global_4ac63c = value;
}

bool global_byte_4ac63c_equals_3_40b922() noexcept {
  return global_4ac63c == 3;
}

std::uint32_t coordinate_within_global_limits_435cd1(
    const std::uint8_t* coordinate) noexcept {
  return coordinate[0] < global_4b422c && coordinate[1] < global_4b422d
             ? 1U
             : 0U;
}

void set_differential_global_value(std::uint32_t address,
                                   std::uint32_t value) noexcept {
  if (address >= 0x004ba3c0U && address < 0x004ba3e0U) {
    set_differential_input_queue_value(address, value);
    return;
  }
  switch (address) {
    case 0x0048ecd4U: global_48ecd4 = value; break;
    case 0x004ae4c0U: global_4ae4c0 = value; break;
    case 0x00497ae0U: global_497ae0 = static_cast<std::uint16_t>(value); break;
    case 0x00498070U: global_498070 = value; break;
    case 0x004b422cU:
      global_4b422c = static_cast<std::uint8_t>(value);
      global_4b422d = static_cast<std::uint8_t>(value >> 8U);
      break;
    case 0x004b422dU: global_4b422d = static_cast<std::uint8_t>(value); break;
    case 0x004ac63cU: global_4ac63c = static_cast<std::uint8_t>(value); break;
    case 0x004bc01cU:
    case 0x004bc020U:
    case 0x004bc024U:
      set_differential_input_queue_value(address, value);
      break;
    default: break;
  }
}

GlobalStateSnapshot global_state_snapshot() noexcept {
  return {global_4bc014, global_4bcb88, global_48ecd4, global_4bcc48,
          global_4abf98, global_4af4bc, global_498074, global_4ae4c0,
          global_497ae0, global_492e20, global_492e08, global_4ae4bc,
          global_4b69b0, global_4b69b4, global_4b0772,
          global_4ae4b8, global_4aab90, global_4aeb48, global_4aab78,
          global_4af4b8, global_4ae4d8, global_4af4a0, global_4aeb60,
          global_4af488, global_4a1120, global_498070, global_4b422c,
          global_4b422d, global_4ac63c};
}

}  // namespace caocao::native
