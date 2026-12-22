#include <caocao/native/session_dialog_paint.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

std::int32_t __stdcall default_client_rect(
    void* window, StyledTextRectangle* rectangle) noexcept {
  return ::GetClientRect(static_cast<HWND>(window),
                         reinterpret_cast<RECT*>(rectangle));
}

std::int32_t __stdcall default_control_id(void* window) noexcept {
  return ::GetDlgCtrlID(static_cast<HWND>(window));
}

void __fastcall default_render_styled_text(
    void* render_block, void* unused_edx, void* device_context,
    StyledTextRectangle* rectangle, const char* text,
    std::uint32_t mode) noexcept {
  render_styled_text(render_block, unused_edx, device_context, rectangle,
                     text, mode);
}

constexpr SessionDialogPaintDependencies kDefaultDependencies = {
    &default_client_rect,
    &default_control_id,
    &default_render_styled_text,
};

SessionDialogPaintDependencies dependencies = kDefaultDependencies;

struct PaintTarget {
  std::int32_t control_id;
  std::size_t block_offset;
  std::uintptr_t text_address;
  std::uint32_t mode;
};

constexpr std::array<PaintTarget, 8> kTargets = {{
    {0x560, 0x114, 0x004B5F5CU, 1U},
    {0x564, 0x134, 0x004B5F60U, 3U},
    {0x565, 0x154, 0x004B5F64U, 5U},
    {0x566, 0x174, 0x004B5F68U, 6U},
    {0x567, 0x194, 0x004B5F6CU, 6U},
    {0x568, 0x1B4, 0x004B5F70U, 6U},
    {0x569, 0x1D4, 0x004B5F74U, 6U},
    {0x56A, 0x1F4, 0x004B5F78U, 6U},
}};

}  // namespace

SessionDialogPaintDependencies&
session_dialog_paint_dependencies() noexcept {
  return dependencies;
}

void reset_session_dialog_paint_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall paint_session_dialog_control(
    void* session, void* unused_edx, void* device_context,
    void* control) noexcept {
  (void)unused_edx;
  StyledTextRectangle rectangle{};
  (void)dependencies.get_client_rect(control, &rectangle);
  const auto control_id = dependencies.get_control_id(control);
  for (const auto& target : kTargets) {
    if (control_id != target.control_id) continue;
    dependencies.render_styled_text(
        static_cast<std::uint8_t*>(session) + target.block_offset, nullptr,
        device_context, &rectangle,
        reinterpret_cast<const char*>(target.text_address), target.mode);
    return;
  }
}

}  // namespace caocao::native
