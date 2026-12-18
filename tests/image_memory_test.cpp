#include <caocao/native/image_memory.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>

namespace {

void expect(bool condition) {
  if (!condition) std::exit(1);
}

}  // namespace

int main() {
  using namespace caocao::native;

  std::array<std::uint8_t, 13> image{};
  image.fill(0x7e);
  fill_image_47f5f9(13, 1, image.data(), 7);
  for (const auto value : image) expect(value == 0);

  image.fill(0x7e);
  fill_image_47f5f9(13, 1, image.data(), 0);
  for (const auto value : image) expect(value == 0x10);

  image.fill(0x7e);
  fill_rows_47f61d(3, 3, 5, 0xa5, image.data());
  const std::array<std::uint8_t, 13> expected_rows{
      0xa5, 0xa5, 0xa5, 0x7e, 0x7e,
      0xa5, 0xa5, 0xa5, 0x7e, 0x7e,
      0xa5, 0xa5, 0xa5};
  for (std::size_t index = 0; index < image.size(); ++index) {
    expect(image[index] == expected_rows[index]);
  }

  std::array<std::uint8_t, 24> source{};
  for (std::size_t index = 0; index < source.size(); ++index) {
    source[index] = static_cast<std::uint8_t>(index + 1);
  }
  std::array<std::uint8_t, 20> destination{};
  copy_rows_47f649(4, 3, 6, 8, source.data(), destination.data());
  for (std::size_t row = 0; row < 3; ++row) {
    for (std::size_t column = 0; column < 4; ++column) {
      expect(destination[row * 6 + column] ==
             source[row * 8 + column]);
    }
  }

  destination.fill(0);
  copy_rows_swapped_stride_47f794(
      4, 3, 8, 6, source.data(), destination.data());
  for (std::size_t row = 0; row < 3; ++row) {
    for (std::size_t column = 0; column < 4; ++column) {
      expect(destination[row * 6 + column] ==
             source[row * 8 + column]);
    }
  }
  return 0;
}
