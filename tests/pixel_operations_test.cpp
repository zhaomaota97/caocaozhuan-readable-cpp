#include <caocao/native/pixel_operations.hpp>

#include <caocao/native/game_globals.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>

namespace {

void expect_equal(std::uint32_t actual, std::uint32_t expected) {
  if (actual != expected) std::exit(1);
}

}  // namespace

int main() {
  using namespace caocao::native;

  const std::array<std::uint8_t, 6> source{0xf0, 0x0f, 0xaa,
                                           0x55, 0x10, 0x20};
  std::array<std::uint8_t, 8> destination{0xff, 0xff, 0xff, 0xff,
                                          0xff, 0xff, 0xcc, 0xcc};

  and_pixels_47f677(2, 2, 3, 2, source.data(), destination.data());
  expect_equal(destination[0], 0xf0);
  expect_equal(destination[1], 0x0f);
  expect_equal(destination[3], 0xaa);
  expect_equal(destination[4], 0x55);
  expect_equal(destination[6], 0xcc);

  destination = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xcc, 0xcc};
  or_pixels_47f6b7(2, 2, 3, 2, source.data(), destination.data());
  expect_equal(destination[0], 0xf0);
  expect_equal(destination[1], 0x0f);
  expect_equal(destination[3], 0xaa);
  expect_equal(destination[4], 0x55);

  destination = {0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xcc, 0xcc};
  xor_pixels_47f6f7(2, 2, 3, 2, source.data(), destination.data(), 0);
  expect_equal(destination[0], 0xff);
  expect_equal(destination[1], 0x00);
  expect_equal(destination[3], 0xa5);
  expect_equal(destination[4], 0x5a);

  destination = {0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xcc, 0xcc};
  xor_pixels_47f6f7(2, 2, 3, 2, source.data(), destination.data(), 7);
  expect_equal(destination[0], 0x0f);
  expect_equal(destination[1], 0xf0);
  expect_equal(destination[3], 0x55);
  expect_equal(destination[4], 0xaa);

  destination = {0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0xcc};
  copy_nonzero_pixels_47f740(2, 2, 3, 2, source.data(),
                             destination.data(), 7);
  expect_equal(destination[0], 0xf0);
  expect_equal(destination[1], 0x0f);
  expect_equal(destination[3], 0xaa);
  expect_equal(destination[4], 0x55);

  const std::array<std::uint8_t, 2> bits{0xa0, 0x50};
  destination.fill(0xcc);
  expand_bits_pair_47f7c2(4, 2, 4, 0x11, 0x22,
                          bits.data(), destination.data());
  expect_equal(destination[0], 0x11);
  expect_equal(destination[1], 0x22);
  expect_equal(destination[4], 0x22);
  expect_equal(destination[5], 0x11);

  destination.fill(0xcc);
  expand_bits_single_47f83b(4, 2, 4, 0x33, 0,
                            bits.data(), destination.data());
  expect_equal(destination[0], 0x33);
  expect_equal(destination[1], 0xcc);
  expect_equal(destination[4], 0xcc);
  expect_equal(destination[5], 0x33);

  const std::array<std::uint8_t, 6> nibbles{0xa1, 0x2b, 0xc3,
                                            0x4d, 0xe0, 0x0f};
  destination.fill(0);
  pack_nibbles_47f8ac(3, 2, nibbles.data(), destination.data());
  expect_equal(destination[0], 0x1b);
  expect_equal(destination[1], 0x30);
  expect_equal(destination[2], 0xd0);
  expect_equal(destination[3], 0xf0);

  const std::array<std::uint8_t, 10> pattern_source{
      0x05, 0x10, 0x1b, 0x26, 0x31, 0x3c, 0x47, 0x52, 0x5d, 0x68};
  destination.fill(0x47);
  pack_nibbles_47f8ac(5, 2, pattern_source.data(), destination.data());
  expect_equal(destination[0], 0x50);
  expect_equal(destination[1], 0xb6);
  expect_equal(destination[2], 0x10);
  expect_equal(destination[3], 0xc7);
  expect_equal(destination[4], 0x2d);
  expect_equal(destination[5], 0x80);
  expect_equal(destination[6], 0x47);
  expect_equal(destination[7], 0x47);

  const std::array<std::uint8_t, 1> high_width_source{0xa7};
  destination.fill(0x11);
  pack_nibbles_47f8ac(0x80000005U, 1, high_width_source.data(),
                      destination.data());
  expect_equal(destination[0], 0x70);
  expect_equal(destination[1], 0x11);

  std::array<std::uint8_t, 32> palette_bytes{};
  palette_bytes.fill(0x7f);
  set_differential_global_value(0x004bcc3cU, 0U);
  stretch_palette_bytes_480788(palette_bytes.data(), 0);
  expect_equal(palette_bytes[0], 0x7f);
  set_differential_global_value(0x004bcc3cU, 1U);
  stretch_palette_bytes_480788(palette_bytes.data(), 0);
  expect_equal(palette_bytes[0], 0xff);
  expect_equal(palette_bytes[1], 0xff);
  palette_bytes.fill(0x81);
  stretch_palette_bytes_480788(palette_bytes.data(), 7);
  expect_equal(palette_bytes[0], 0x83);
  expect_equal(palette_bytes[15], 0x83);
  expect_equal(palette_bytes[16], 0x81);
  set_differential_global_value(0x004bcc3cU, 0U);

  std::array<std::uint8_t, 40> expanded{};
  expanded[0] = 0x01;
  expanded[1] = 0x80;
  expanded[2] = 0x40;
  expanded[3] = 0x80;
  expand_bitmap_scanlines_40f941(expanded.data(), 2);
  expect_equal(expanded[0], 0x03);
  expect_equal(expanded[1], 0x80);
  expect_equal(expanded[2], 0xc1);
  expect_equal(expanded[3], 0x80);

  set_differential_global_value(0x004bd044U, 0U);
  set_differential_global_value(0x004ba3e0U, 4U);
  set_differential_global_value(0x004b9c70U, 0x11223344U);
  set_differential_global_value(0x004b93b8U, 0x55667788U);
  expand_palette_bitmask_47d723(0x8001U);
  auto renderer = renderer_global_state_snapshot();
  expect_equal(renderer.palette_bitmask_4b78e8[0], 0x44);
  expect_equal(renderer.palette_bitmask_4b78e8[1], 0x00);
  expect_equal(renderer.palette_bitmask_4b78e8[14], 0x00);
  expect_equal(renderer.palette_bitmask_4b78e8[15], 0x44);

  set_differential_global_value(0x004ba3e0U, 5U);
  expand_palette_bitmask_47d723(0x0001U);
  renderer = renderer_global_state_snapshot();
  expect_equal(renderer.palette_bitmask_4b78e8[0], 0x44);
  expect_equal(renderer.palette_bitmask_4b78e8[15], 0x88);
  return 0;
}
