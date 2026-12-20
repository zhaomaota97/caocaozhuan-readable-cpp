#include <caocao/native/scene_record_collisions.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

std::uint8_t load_u8(const void* object, std::size_t offset) noexcept {
  return static_cast<const std::uint8_t*>(object)[offset];
}

std::int32_t load_i32(const void* object, std::size_t offset) noexcept {
  std::int32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void store_u32(void* object, std::size_t offset, std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

std::int32_t wrapping_add(std::int32_t left, std::int32_t right) noexcept {
  return static_cast<std::int32_t>(static_cast<std::uint32_t>(left) +
                                   static_cast<std::uint32_t>(right));
}

}  // namespace

void __fastcall mark_scene_record_collisions_4018bd(
    void* object, void*) noexcept {
  const auto width = load_i32(object, 8);
  const auto height = load_i32(object, 0xc);
  const auto count = load_u8(object, 0x2a4);

  for (std::size_t current = 0; current < count; ++current) {
    store_u32(object, 0xa5cU + current * 4U, 0U);
    const auto current_x = load_i32(object, 0x31cU + current * 8U);
    const auto current_y = load_i32(object, 0x320U + current * 8U);
    for (std::size_t previous = current + 1U; previous-- > 0U;) {
      const auto previous_x = load_i32(object, 0x31cU + previous * 8U);
      const auto previous_y = load_i32(object, 0x320U + previous * 8U);
      if (current_y < wrapping_add(previous_y, height) &&
          current_x < wrapping_add(previous_x, width) &&
          previous_x < wrapping_add(current_x, width)) {
        store_u32(object, 0xa5cU + current * 4U, 1U);
        break;
      }
    }
  }
}

}  // namespace caocao::native
