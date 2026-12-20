#pragma once

namespace caocao::native {

using NativeObjectWrapperEntry = void (__fastcall*)(void* object, void*) noexcept;

struct NativeObjectWrapperDependencies {
  NativeObjectWrapperEntry destroy_surface;
  NativeObjectWrapperEntry destroy_base;
};

NativeObjectWrapperDependencies&
native_object_wrapper_dependencies() noexcept;
void reset_native_object_wrapper_dependencies() noexcept;

// Native function 0x0047B2D0. Initialize a base object, clear seven dwords at
// offset 0x18, install vtable 0x004876D0 and clear offsets 0x0C and 0x14.
void* __fastcall initialize_surface_holder_47b2d0(void* object, void*) noexcept;

// Native function 0x0047B350. Initialize a base object, clear seven dwords at
// offset 0x10, install vtable 0x004876E0 and clear offset 0x0C.
void* __fastcall initialize_small_surface_holder_47b350(
    void* object, void*) noexcept;

// Native function 0x0047B120. Destroy the surface at offset 0x18, then destroy
// the base object.
void __fastcall destroy_surface_holder_47b120(void* object, void*) noexcept;

// Native function 0x0047B170. Destroy the surface at offset 0x10, then destroy
// the base object.
void __fastcall destroy_small_surface_holder_47b170(
    void* object, void*) noexcept;

}  // namespace caocao::native
