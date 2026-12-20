#pragma once

#include <cstdint>

namespace caocao::native {

// Native function 0x00401000. Copy the twenty-byte allocation descriptor into
// the scene object, build its four pointer tables and return the next native
// allocation cursor. A previously non-zero cursor returns zero unchanged.
std::uint32_t initialize_allocation_layout_401000(
    void* object, const void* allocation) noexcept;

}  // namespace caocao::native
