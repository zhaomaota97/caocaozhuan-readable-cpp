#pragma once

#include <cstdint>

namespace caocao::native {

// Mark the valid orthogonal neighbors of a packed
// byte coordinate through the verified action_neighbor_coordinates coordinate stepper.
void __cdecl mark_adjacent_cells(std::uint16_t position) noexcept;

// Mark the four diagonal neighbors using the
// original signed 0x0048E250 offset table.
void __cdecl mark_diagonal_cells(std::uint16_t position) noexcept;

// Mark every cell below the current byte map
// dimensions in row-major order.
void __cdecl mark_entire_map() noexcept;

}  // namespace caocao::native
