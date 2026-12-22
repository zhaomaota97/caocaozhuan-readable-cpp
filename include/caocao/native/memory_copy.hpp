#pragma once

#include <cstdint>

namespace caocao::native {

void copy_bytes(const void* source, void* destination,
                       std::uint32_t size) noexcept;
void* move_bytes_copy_bytes(void* destination, const void* source,
                        std::uint32_t size) noexcept;
void* move_bytes_notice_record_text_dependencies(void* destination, const void* source,
                        std::uint32_t size) noexcept;

}  // namespace caocao::native
