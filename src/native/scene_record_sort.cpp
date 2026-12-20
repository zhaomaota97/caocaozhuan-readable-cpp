#include <caocao/native/scene_record_sort.hpp>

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

void store_i32(void* object, std::size_t offset, std::int32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

}  // namespace

void __fastcall sort_scene_records_4017af(
    void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  const auto count = static_cast<std::int32_t>(load_u8(object, 0x2a4U));
  for (std::int32_t outer = 1; outer < count; ++outer) {
    for (std::int32_t inner = outer; inner > 0; --inner) {
      const auto current = 0x314U + static_cast<std::size_t>(inner) * 8U;
      const auto next = current + 8U;
      const auto next_second = load_i32(object, next + 4U);
      const auto current_second = load_i32(object, current + 4U);
      bool precedes = next_second < current_second;
      if (next_second == current_second) {
        precedes = load_i32(object, next) < load_i32(object, current);
      }
      if (!precedes) break;

      const auto first = load_i32(object, current);
      const auto second = load_i32(object, current + 4U);
      store_i32(object, current, load_i32(object, next));
      store_i32(object, current + 4U, load_i32(object, next + 4U));
      store_i32(object, next, first);
      store_i32(object, next + 4U, second);
    }
  }
}

}  // namespace caocao::native
