#include <caocao/native/session_detail_background.hpp>

#include <caocao/native/styled_text_renderer.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <array>
#include <cstddef>

namespace caocao::native {
namespace {

const std::array<const char*, 8> kControlTexts = {{
    reinterpret_cast<const char*>(0x004b5f5cU),
    reinterpret_cast<const char*>(0x004b5f60U),
    reinterpret_cast<const char*>(0x004b5f64U),
    reinterpret_cast<const char*>(0x004b5f68U),
    reinterpret_cast<const char*>(0x004b5f6cU),
    reinterpret_cast<const char*>(0x004b5f70U),
    reinterpret_cast<const char*>(0x004b5f74U),
    reinterpret_cast<const char*>(0x004b5f78U),
}};

std::int32_t __stdcall default_get_client_rectangle(
    void* control, SessionDetailRectangle* rectangle) noexcept {
  return ::GetClientRect(static_cast<HWND>(control),
                         reinterpret_cast<RECT*>(rectangle));
}

std::int32_t __stdcall default_control_identifier(void* control) noexcept {
  return ::GetDlgCtrlID(static_cast<HWND>(control));
}

void __fastcall default_render_styled_text(
    void* render_block, void* unused_edx, void* device_context,
    SessionDetailRectangle* rectangle, const char* text,
    std::uint32_t mode) noexcept {
  render_styled_text(
      render_block, unused_edx, device_context,
      reinterpret_cast<StyledTextRectangle*>(rectangle), text, mode);
}

const SessionDetailBackgroundDependencies kDefaultDependencies = {
    &default_get_client_rectangle,
    &default_control_identifier,
    &default_render_styled_text,
    kControlTexts.data(),
};

SessionDetailBackgroundDependencies dependencies = kDefaultDependencies;

struct ControlLayout {
  std::int32_t identifier;
  std::size_t render_block_offset;
  std::uint32_t mode;
  std::size_t text_index;
};

constexpr std::array<ControlLayout, 8> kLayouts = {{
    {0x560, 0x114U, 1U, 0U},
    {0x564, 0x134U, 3U, 1U},
    {0x565, 0x154U, 5U, 2U},
    {0x566, 0x174U, 6U, 3U},
    {0x567, 0x194U, 6U, 4U},
    {0x568, 0x1b4U, 6U, 5U},
    {0x569, 0x1d4U, 6U, 6U},
    {0x56a, 0x1f4U, 6U, 7U},
}};

}  // namespace

SessionDetailBackgroundDependencies&
session_detail_background_dependencies() noexcept {
  return dependencies;
}

void reset_session_detail_background_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall paint_session_detail_background(
    void* object, void*, void* device_context, void* control) noexcept {
  SessionDetailRectangle rectangle{};
  (void)dependencies.get_client_rectangle(control, &rectangle);
  const auto identifier = dependencies.control_identifier(control);

  for (const auto& layout : kLayouts) {
    if (layout.identifier != identifier) continue;
    auto* const render_block =
        static_cast<std::uint8_t*>(object) + layout.render_block_offset;
    dependencies.render_styled_text(
        render_block, nullptr, device_context, &rectangle,
        dependencies.control_texts[layout.text_index], layout.mode);
    return;
  }
}

}  // namespace caocao::native
