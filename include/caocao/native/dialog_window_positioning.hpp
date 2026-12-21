#pragma once

#include <cstdint>

namespace caocao::native {

struct DialogWindowRect {
  std::int32_t left;
  std::int32_t top;
  std::int32_t right;
  std::int32_t bottom;
};

using DialogPositionGetWindowRectEntry = std::int32_t (__stdcall*)(
    void* window, DialogWindowRect* rectangle) noexcept;
using DialogPositionSetWindowPosEntry = std::int32_t (__stdcall*)(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height, std::uint32_t flags) noexcept;

struct DialogWindowPositioningDependencies {
  DialogPositionGetWindowRectEntry get_window_rect;
  DialogPositionSetWindowPosEntry set_window_pos;
};

DialogWindowPositioningDependencies&
dialog_window_positioning_dependencies() noexcept;
void reset_dialog_window_positioning_dependencies() noexcept;

// Native function 0x0046DB60. Center the receiver window horizontally over the
// fixed parent and vertically over its midpoint, clamped below the nested child
// window's bottom edge, then move without changing size or Z-order.
void __fastcall position_dialog_over_parent_46db60(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
