#include <caocao/native/startup_allocation_layout.hpp>

#include <caocao/native/memory_copy.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::size_t kCursorOffset = 0x294U;
constexpr std::size_t kDescriptorSize = 0x14U;
constexpr std::size_t kSmallBlockSize = 0x300U;

std::uint8_t load_u8(const void* object, std::size_t offset) noexcept {
  return static_cast<const std::uint8_t*>(object)[offset];
}

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void store_u32(void* object, std::size_t offset, std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

std::uint32_t multiply_u32(std::uint32_t left,
                           std::uint32_t right) noexcept {
  return static_cast<std::uint32_t>(
      static_cast<std::uint64_t>(left) * static_cast<std::uint64_t>(right));
}

std::uint32_t append_pointer_table(void* object, std::uint32_t allocation,
                                   std::uint8_t count, std::size_t table_offset,
                                   std::uint32_t step) noexcept {
  for (std::uint8_t index = 0; index < count; ++index) {
    store_u32(object, table_offset + static_cast<std::size_t>(index) * 4U,
              allocation);
    allocation += step;
  }
  return allocation;
}

}  // namespace

std::uint32_t initialize_allocation_layout(
    void* object, const void* allocation) noexcept {
  if (load_u32(object, kCursorOffset) != 0U) return 0U;

  (void)move_bytes_notice_record_text_dependencies(object, allocation, kDescriptorSize);
  store_u32(object, kCursorOffset, static_cast<std::uint32_t>(kDescriptorSize));
  std::uint32_t next = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(allocation) + kDescriptorSize);

  next = append_pointer_table(object, next, load_u8(object, 0U), 0x014U,
                              kDescriptorSize);
  store_u32(object, kCursorOffset, load_u32(object, kCursorOffset) +
      static_cast<std::uint32_t>(load_u8(object, 0U)) * kDescriptorSize);

  const std::uint32_t stride = multiply_u32(
      load_u32(object, 0x08U), load_u32(object, 0x0cU));
  next = append_pointer_table(object, next, load_u8(object, 1U), 0x0b4U,
                              stride);
  store_u32(object, kCursorOffset, load_u32(object, kCursorOffset) +
      multiply_u32(load_u8(object, 1U), stride));
  next = append_pointer_table(object, next, load_u8(object, 2U), 0x154U,
                              stride);
  store_u32(object, kCursorOffset, load_u32(object, kCursorOffset) +
      multiply_u32(load_u8(object, 2U), stride));
  next = append_pointer_table(object, next, load_u8(object, 3U), 0x1f4U,
                              kSmallBlockSize);
  store_u32(object, kCursorOffset, load_u32(object, kCursorOffset) +
      multiply_u32(load_u8(object, 3U), kSmallBlockSize));

  return load_u32(object, kCursorOffset);
}

}  // namespace caocao::native
