#pragma once

#include <array>
#include <cstdint>

namespace caocao::native {

// Native 0x0042DE12. Present a modal list of at most three action-query
// lines, animate the selected line through the recovered 0x40-by-0x50 portrait
// frames, and return the selected line in the low byte.
std::uint32_t __cdecl query_dialog_action(
    const std::uint16_t* text, std::int32_t action_index) noexcept;

// Pure hit testing used by the modal loop. The native code compares the
// captured backing-store x range first and then each 0x12-pixel-high row.
std::uint8_t dialog_action_query_hit_test(
    std::uint32_t cursor_x, std::uint32_t cursor_y,
    std::uint32_t panel_x,
    const std::array<std::uint32_t, 3>& row_y,
    std::uint32_t row_count) noexcept;

}  // namespace caocao::native
