#pragma once

#include <cstdint>

namespace caocao::native {

using TextWindowLifecycleEntry = std::uint32_t(__fastcall*)(
    void* receiver, void*) noexcept;

struct TextWindowLifecycleDependencies {
  TextWindowLifecycleEntry construct_base_40df70;
  TextWindowLifecycleEntry construct_member_463322;
  TextWindowLifecycleEntry destroy_member_40e1f0;
  TextWindowLifecycleEntry destroy_base_40df90;
};

TextWindowLifecycleDependencies&
text_window_lifecycle_dependencies() noexcept;
void reset_text_window_lifecycle_dependencies() noexcept;

// Native function 0x0040DEC0. Construct the inherited text-window base and
// receiver +0x2C member, install vtable 0x00486458 and return the receiver.
void* __fastcall construct_text_window_40dec0(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x0040DF20. Destroy receiver +0x2C and then the text-window
// base, preserving the final base-destructor result.
std::uint32_t __fastcall destroy_text_window_40df20(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
