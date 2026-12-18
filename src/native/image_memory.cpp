#include <caocao/native/image_memory.hpp>

#include <caocao/native/memory_copy.hpp>

#include <cstring>

namespace caocao::native {

namespace {

void copy_strided_rows(std::uint32_t row_size, std::int32_t row_count,
                       std::int32_t destination_stride,
                       std::int32_t source_stride, const void* source,
                       void* destination) noexcept {
  if (row_count <= 0) return;
  auto* source_bytes = static_cast<const std::uint8_t*>(source);
  auto* destination_bytes = static_cast<std::uint8_t*>(destination);
  do {
    move_bytes_4807f0(destination_bytes, source_bytes, row_size);
    destination_bytes += destination_stride;
    source_bytes += source_stride;
  } while (--row_count != 0);
}

}  // namespace

void fill_image_47f5f9(std::int32_t width, std::int32_t height,
                       void* destination, std::int32_t mode) noexcept {
  const auto size = static_cast<std::uint32_t>(width) *
                    static_cast<std::uint32_t>(height);
  std::memset(destination, mode == 7 ? 0 : 0x10, size);
}

void fill_rows_47f61d(std::size_t row_size, std::int32_t row_count,
                      std::int32_t destination_stride,
                      std::uint8_t value, void* destination) noexcept {
  if (row_count <= 0) return;
  auto* destination_bytes = static_cast<std::uint8_t*>(destination);
  do {
    std::memset(destination_bytes, value, row_size);
    destination_bytes += destination_stride;
  } while (--row_count != 0);
}

void copy_rows_47f649(std::uint32_t row_size, std::int32_t row_count,
                      std::int32_t destination_stride,
                      std::int32_t source_stride, const void* source,
                      void* destination) noexcept {
  copy_strided_rows(row_size, row_count, destination_stride, source_stride,
                    source, destination);
}

void copy_rows_swapped_stride_47f794(
    std::uint32_t row_size, std::int32_t row_count,
    std::int32_t source_stride, std::int32_t destination_stride,
    const void* source, void* destination) noexcept {
  copy_strided_rows(row_size, row_count, destination_stride, source_stride,
                    source, destination);
}

}  // namespace caocao::native
