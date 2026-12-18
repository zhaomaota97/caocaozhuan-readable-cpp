#pragma once

#include <cstddef>
#include <cstdint>

namespace caocao::native {

void fill_image_47f5f9(std::int32_t width, std::int32_t height,
                       void* destination, std::int32_t mode) noexcept;
void fill_rows_47f61d(std::size_t row_size, std::int32_t row_count,
                      std::int32_t destination_stride,
                      std::uint8_t value, void* destination) noexcept;
void copy_rows_47f649(std::uint32_t row_size, std::int32_t row_count,
                      std::int32_t destination_stride,
                      std::int32_t source_stride, const void* source,
                      void* destination) noexcept;
void copy_rows_swapped_stride_47f794(
    std::uint32_t row_size, std::int32_t row_count,
    std::int32_t source_stride, std::int32_t destination_stride,
    const void* source, void* destination) noexcept;

}  // namespace caocao::native
