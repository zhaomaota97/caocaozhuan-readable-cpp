#pragma once

#include <cstdint>

namespace caocao::native {

std::uint32_t session_item_column(
    const void* object, std::uint32_t item) noexcept;
std::uint32_t session_item_row(
    const void* object, std::uint32_t item) noexcept;
std::uint32_t session_drawable_column(
    const void* object, std::uint32_t item) noexcept;
std::uint32_t session_drawable_row(
    const void* object, std::uint32_t item) noexcept;

}  // namespace caocao::native
