#pragma once

#include <cstdint>

namespace caocao::native {

using EmbeddedChoiceDrawEntry = void (__cdecl*)(
    void* item, std::int32_t mode, std::int32_t* point) noexcept;
using EmbeddedChoiceInsertEntry = std::uint32_t (__fastcall*)(
    void* object, void* unused_edx, std::uint32_t first,
    std::uint32_t second, std::uint32_t third) noexcept;
using EmbeddedChoiceEndDialogEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t result) noexcept;

struct EmbeddedChoiceDialogDependencies {
  EmbeddedChoiceDrawEntry draw_default_item;
  EmbeddedChoiceInsertEntry insert_choice;
  EmbeddedChoiceEndDialogEntry end_dialog;
};

EmbeddedChoiceDialogDependencies& embedded_choice_dialog_dependencies() noexcept;
void reset_embedded_choice_dialog_dependencies() noexcept;

// Native function 0x0046F0AC. Offer the complete message to the editor at
// receiver +0x14. A nonzero editor result returns one. Otherwise notification
// 0x2B draws its item with default mode one, notification 0x405 inserts the
// receiver's three selection bytes when the signed result is below 200 and then
// ends the dialog with that result. Every accepted message finally falls
// through to the receiver's outer virtual method at slot +0x04.
std::uint32_t __fastcall handle_embedded_choice_dialog_message_46f0ac(
    void* receiver, void* unused_edx, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept;

}  // namespace caocao::native
