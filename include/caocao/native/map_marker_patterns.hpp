#pragma once

#include <cstdint>

namespace caocao::native {

// Native function 0x0045389F. Mark the valid orthogonal neighbors of a packed
// byte coordinate through the verified 0x004359F5 coordinate stepper.
void __cdecl mark_adjacent_cells_45389f(std::uint16_t position) noexcept;

// Native function 0x00453913. Mark the four diagonal neighbors using the
// original signed 0x0048E250 offset table.
void __cdecl mark_diagonal_cells_453913(std::uint16_t position) noexcept;

// Native function 0x00453978. Mark every cell below the current byte map
// dimensions in row-major order.
void __cdecl mark_entire_map_453978() noexcept;

}  // namespace caocao::native
