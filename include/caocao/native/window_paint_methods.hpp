#pragma once

#include <cstdint>

namespace caocao::native {

using WindowPaintMethodPointConversionEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t* point) noexcept;
using WindowPaintMethodBorderEntry = void (__cdecl*)(
    void* device_context, void* window, std::int32_t mode,
    std::int32_t* rectangle) noexcept;
using WindowPaintMethodStyledBorderEntry = void (__cdecl*)(
    void* device_context, void* window, std::int32_t mode,
    std::int32_t* rectangle) noexcept;

struct WindowPaintMethodDependencies {
  WindowPaintMethodPointConversionEntry client_to_screen;
  WindowPaintMethodPointConversionEntry screen_to_client;
  WindowPaintMethodBorderEntry draw_border;
  WindowPaintMethodStyledBorderEntry draw_styled_border;
};

WindowPaintMethodDependencies& window_paint_method_dependencies() noexcept;
void reset_window_paint_method_dependencies() noexcept;

// Native function 0x004705D4. Draw mode-one default border at receiver +0x18.
void __fastcall draw_receiver_border_4705d4(
    void* receiver, void* unused_edx, void* device_context,
    void* window) noexcept;

// Native function 0x004705FA. Convert the control origin through screen and
// parent-client coordinates, add receiver +0x18/+0x1C, then draw mode-one
// styled border with the resulting native point.
void __fastcall draw_parent_relative_border_4705fa(
    void* receiver, void* unused_edx, void* device_context,
    void* window) noexcept;

}  // namespace caocao::native
