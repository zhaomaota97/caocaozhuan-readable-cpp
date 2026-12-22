#pragma once

#include <cstdint>

namespace caocao::native {

using SequenceTextSelectorEntry = std::uint32_t(__fastcall*)(
    void* command_stream, void* unused_edx, std::uint32_t selector) noexcept;
using SequenceTextCopyEntry = std::uint8_t*(*)(
    const void* unused_object, std::uint8_t* output,
    const std::uint8_t* source) noexcept;
using SequenceTextPanelEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t side,
    const std::uint16_t* text, std::uint32_t action) noexcept;

struct SequenceTextPanelDependencies {
  SequenceTextSelectorEntry select_value;
  SequenceTextCopyEntry copy_text;
  SequenceTextPanelEntry reveal_panel;
  SequenceTextPanelEntry draw_panel;
};

SequenceTextPanelDependencies&
sequence_text_panel_dependencies() noexcept;
void reset_sequence_text_panel_dependencies() noexcept;

// Native function 0x004175FC. Read side selector 0x26, string selector 5 and
// action selector 0x4C; on success copy the line-marked text and reveal the
// fixed dialog-pause receiver with the low-word side and low-byte action.
std::uint32_t __cdecl reveal_selected_sequence_text(
    void* command_stream) noexcept;

// Native function 0x00417701. Read side selector 0x26, string selector 5 and
// mode selector 0x26; on success copy the line-marked text and draw the fixed
// dialog-pause receiver with the two low words.
std::uint32_t __cdecl draw_selected_sequence_text(
    void* command_stream) noexcept;

}  // namespace caocao::native
