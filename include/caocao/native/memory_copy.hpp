#pragma once

#include <cstdint>

namespace caocao::native {

void copy_bytes_47fcfd(const void* source, void* destination,
                       std::uint32_t size) noexcept;
void* move_bytes_4819e0(void* destination, const void* source,
                        std::uint32_t size) noexcept;
void* move_bytes_4807f0(void* destination, const void* source,
                        std::uint32_t size) noexcept;

}  // namespace caocao::native
