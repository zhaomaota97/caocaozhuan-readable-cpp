#include <caocao/native/runtime_primitives.hpp>

#include <cstddef>

namespace caocao::native {

std::uint32_t native_strlen_4813c0(const char* text) noexcept {
  const auto* cursor = reinterpret_cast<const unsigned char*>(text);
  const auto* begin = cursor;
  while (*cursor != 0U) ++cursor;
  return static_cast<std::uint32_t>(cursor - begin);
}

std::int32_t native_memcmp_481280(
    const void* left, const void* right, std::uint32_t size) noexcept {
  const auto* left_bytes = static_cast<const std::uint8_t*>(left);
  const auto* right_bytes = static_cast<const std::uint8_t*>(right);
  for (std::uint32_t index = 0; index < size; ++index) {
    if (left_bytes[index] < right_bytes[index]) return -1;
    if (left_bytes[index] > right_bytes[index]) return 1;
  }
  return 0;
}

void* native_strncpy_484b60(
    char* destination, const char* source, std::uint32_t count) noexcept {
  char* const result = destination;
  while (count != 0U && *source != '\0') {
    *destination++ = *source++;
    --count;
  }
  while (count-- != 0U) *destination++ = '\0';
  return result;
}

void* native_memset_480b30(
    void* destination, std::int32_t value, std::uint32_t size) noexcept {
  auto* bytes = static_cast<std::uint8_t*>(destination);
  const auto byte_value = static_cast<std::uint8_t>(value);
  for (std::uint32_t index = 0; index < size; ++index) {
    bytes[index] = byte_value;
  }
  return destination;
}

}  // namespace caocao::native
