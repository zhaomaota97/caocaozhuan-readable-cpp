#pragma once

#include <cstdint>

namespace caocao::native {

struct SessionDetailRectangle {
  std::int32_t left;
  std::int32_t top;
  std::int32_t right;
  std::int32_t bottom;
};

using SessionDetailGetClientRectangleEntry = std::int32_t (__stdcall*)(
    void* control, SessionDetailRectangle* rectangle) noexcept;
using SessionDetailControlIdentifierEntry = std::int32_t (__stdcall*)(
    void* control) noexcept;
using SessionDetailStyledTextEntry = void (__fastcall*)(
    void* render_block, void* unused_edx, void* device_context,
    SessionDetailRectangle* rectangle, const char* text,
    std::uint32_t mode) noexcept;

struct SessionDetailBackgroundDependencies {
  SessionDetailGetClientRectangleEntry get_client_rectangle;
  SessionDetailControlIdentifierEntry control_identifier;
  SessionDetailStyledTextEntry render_styled_text;
  const char* const* control_texts;
};

SessionDetailBackgroundDependencies&
session_detail_background_dependencies() noexcept;
void reset_session_detail_background_dependencies() noexcept;

// Paint the static background for one session-detail child control. Controls
// 0x560 and 0x564 through 0x56A use their fixed render blocks, captions and
// style modes; all other control identifiers are ignored.
void __fastcall paint_session_detail_background(
    void* object, void* unused_edx, void* device_context,
    void* control) noexcept;

}  // namespace caocao::native
