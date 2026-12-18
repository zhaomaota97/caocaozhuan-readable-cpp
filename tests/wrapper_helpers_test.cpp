#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <cstring>

namespace {

std::uint32_t load_u32(const std::array<std::uint8_t, 0x4000>& object,
                       std::size_t offset) {
  std::uint32_t value = 0;
  std::memcpy(&value, object.data() + offset, sizeof(value));
  return value;
}

void expect_equal(std::uint32_t actual, std::uint32_t expected) {
  if (actual != expected) std::abort();
}

void expect_byte(const std::array<std::uint8_t, 0x4000>& object,
                 std::size_t offset, std::uint8_t expected) {
  if (object[offset] != expected) std::abort();
}

}  // namespace

int main() {
  using namespace caocao::native;

  std::array<std::uint8_t, 0x4000> object{};

  object.fill(0xcc);
  if (clear_six_stride_and_return_4731ec(object.data()) != object.data()) {
    std::abort();
  }
  expect_equal(load_u32(object, 0x00), 0);
  expect_equal(load_u32(object, 0x18), 0);
  expect_equal(load_u32(object, 0x30), 0);
  expect_equal(load_u32(object, 0x48), 0);
  expect_equal(load_u32(object, 0x60), 0);
  expect_byte(object, 0x78, 0);
  expect_byte(object, 0x79, 0xcc);

  set_differential_fixed_six_stride_value(0x004b6930U, 0x11223344U);
  clear_fixed_six_stride_473160();
  for (const std::uint8_t byte : fixed_six_stride_state_snapshot()) {
    if (byte != 0) std::abort();
  }

  set_differential_fixed_six_stride_value(0x004b6990U, 0x55667788U);
  (void)clear_fixed_six_stride_47316a();
  for (const std::uint8_t byte : fixed_six_stride_state_snapshot()) {
    if (byte != 0) std::abort();
  }

  object.fill(0xcc);
  if (identity_and_return_44f940(object.data()) != object.data()) {
    std::abort();
  }
  expect_byte(object, 0, 0xcc);
  expect_byte(object, 0x3fff, 0xcc);

  object.fill(0xcc);
  if (clear_first_u32_and_return_4032b0(object.data()) != object.data()) {
    std::abort();
  }
  expect_equal(load_u32(object, 0), 0);
  expect_equal(load_u32(object, 4), 0xccccccccU);

  object.fill(0xcc);
  if (identity_offset_four_and_return_418ac0(object.data()) != object.data()) {
    std::abort();
  }
  expect_byte(object, 0, 0xcc);
  expect_byte(object, 4, 0xcc);

  object.fill(0xcc);
  if (identity_offset_2cb_and_return_425a90(object.data()) != object.data()) {
    std::abort();
  }
  expect_byte(object, 0x2cb, 0xcc);

  object.fill(0xcc);
  if (identity_offset_425_and_return_406580(object.data()) != object.data()) {
    std::abort();
  }
  expect_byte(object, 0x425, 0xcc);

  object.fill(0xcc);
  fixed_identity_4927f0_4036e0();
  fixed_identity_4927f0_4036ea();
  fixed_identity_497af8_41feb0();
  fixed_identity_497af8_41feba();
  expect_byte(object, 0, 0xcc);
  expect_byte(object, 0x3fff, 0xcc);

  object.fill(0xcc);
  if (set_word_ffff_and_clear_byte_42b4b0(object.data()) != object.data()) {
    std::abort();
  }
  expect_byte(object, 0, 0xff);
  expect_byte(object, 1, 0xff);
  expect_byte(object, 2, 0xcc);
  expect_byte(object, 8, 0);
  expect_byte(object, 9, 0xcc);

  object.fill(0xcc);
  query_word_bit_44f860(object.data(), 0x1234);
  query_word_bit_44f7d0(object.data(), 0x5678);
  expect_byte(object, 0x3d04, 0xcc);
  expect_byte(object, 0x3d08, 0xcc);

  expect_equal(small_record_entry_40beb8(0), 0x004a1140U);
  expect_equal(small_record_entry_40beb8(0x67), 0x004a1140U + 0x67U * 0x19U);
  expect_equal(small_record_entry_40beb8(0x68), 0);
  expect_equal(small_record_entry_40beb8(0x167), 0);
  return 0;
}
