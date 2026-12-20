#pragma once

#include <cstdint>

namespace caocao::native {

using ActionStatusTextSetTextEntry = int(__stdcall*)(void* window,
                                                     const char* text) noexcept;

struct ActionStatusTextDependencies {
  ActionStatusTextSetTextEntry set_window_text;
};

ActionStatusTextDependencies& action_status_text_dependencies() noexcept;
void reset_action_status_text_dependencies() noexcept;

// Native function 0x00478A0F. Build the selected unit's status line from the
// native GBK literals. Disabled status bits are emitted in mask order 8, 2,
// 0x10 and 4. The five stat bytes at +0x18, +0x1A, +0x19, +0x1B and +0x1C are
// then emitted as decrease for values below three and increase for values
// above three. Value three produces no stat text. "Normal" is used when no text
// has accumulated, and bit two at record +0x0D appends "action complete".
void __cdecl set_action_status_text_478a0f(void* window,
                                            std::uint8_t unit_index) noexcept;

}  // namespace caocao::native
