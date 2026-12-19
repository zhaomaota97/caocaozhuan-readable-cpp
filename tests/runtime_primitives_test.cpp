#include <caocao/native/runtime_primitives.hpp>

#include <array>
#include <cstddef>
#include <cstdint>

namespace {

int check(bool condition) noexcept {
  return condition ? 0 : 1;
}

}  // namespace

int main() {
  using namespace caocao::native;

  const char empty[] = {0};
  const char abc[] = {97, 98, 99, 0};
  if (check(native_strlen_4813c0(empty) == 0U) != 0) return 1;
  if (check(native_strlen_4813c0(abc) == 3U) != 0) return 2;

  const std::array<std::uint8_t, 8> left{1, 2, 3, 4, 5, 6, 7, 8};
  const std::array<std::uint8_t, 8> equal{1, 2, 3, 4, 5, 6, 7, 8};
  const std::array<std::uint8_t, 8> lower{1, 2, 2, 4, 5, 6, 7, 8};
  const std::array<std::uint8_t, 8> greater{1, 2, 4, 4, 5, 6, 7, 8};
  if (check(native_memcmp_481280(left.data(), equal.data(), 8) == 0) != 0) {
    return 3;
  }
  if (check(native_memcmp_481280(left.data(), lower.data(), 8) == 1) != 0) {
    return 4;
  }
  if (check(native_memcmp_481280(left.data(), greater.data(), 8) == -1) != 0) {
    return 5;
  }

  std::array<char, 16> destination{};
  destination.fill(static_cast<char>(0xA5));
  if (check(native_strncpy_484b60(destination.data(), abc, 8) ==
            destination.data()) != 0) {
    return 6;
  }
  if (check(destination[0] == 97 && destination[1] == 98 &&
            destination[2] == 99 && destination[3] == 0 &&
            destination[7] == 0 &&
            static_cast<unsigned char>(destination[8]) == 0xA5U) != 0) {
    return 7;
  }

  std::array<std::uint8_t, 16> filled{};
  if (check(native_memset_480b30(filled.data(), 0x15A, 5) ==
            filled.data()) != 0) {
    return 8;
  }
  for (std::size_t index = 0; index < 5; ++index) {
    if (check(filled[index] == 0x5AU) != 0) return 9;
  }
  for (std::size_t index = 5; index < filled.size(); ++index) {
    if (check(filled[index] == 0U) != 0) return 10;
  }

  return 0;
}
