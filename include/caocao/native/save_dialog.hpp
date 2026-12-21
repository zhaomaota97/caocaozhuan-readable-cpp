#pragma once

#include <cstdint>

namespace caocao::native {

using SaveDialogPredicateEntry = std::uint32_t (__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using SaveDialogConstructEntry = void (__fastcall*)(void* object) noexcept;
using SaveDialogOpenEntry = std::intptr_t (__fastcall*)(
    void* object, void* unused_edx, std::uint32_t mode) noexcept;
using SaveDialogDestroyEntry = void (__fastcall*)(void* object) noexcept;

struct SaveDialogDependencies {
  SaveDialogPredicateEntry busy_41c390;
  SaveDialogConstructEntry construct_41c260;
  SaveDialogOpenEntry open_46efdc;
  SaveDialogDestroyEntry destroy_41c290;
};

SaveDialogDependencies& save_dialog_dependencies() noexcept;
void reset_save_dialog_dependencies() noexcept;

// Native function 0x0041C260. Initialize the base object at +0, the embedded
// native layout at +0x0C, then install vtable 0x00486640 at +0.
void* __fastcall initialize_save_dialog_object_41c260(
    void* object, void* unused_edx) noexcept;

// Native function 0x0041A466. Skip the save dialog when fixed object 0x004B6930
// has a nonzero byte at +0x78. Otherwise construct the 0x280-byte local object,
// open save dialog mode 1, return one only for a signed result in 0 through 9,
// and destroy the local embedded object after either result branch.
std::uint32_t __cdecl save_state_dialog_41a466() noexcept;

// Native function 0x0041A347. Use the same busy gate and 0x280-byte embedded
// dialog object as the save entry, but open load-dialog mode 0.
std::uint32_t __cdecl load_state_dialog_41a347() noexcept;

}  // namespace caocao::native
