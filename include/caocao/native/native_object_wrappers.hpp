#pragma once

#include <cstdint>

namespace caocao::native {

using NativeObjectWrapperEntry = void (__fastcall*)(void* object, void*) noexcept;

struct NativeObjectWrapperDependencies {
  NativeObjectWrapperEntry destroy_surface;
  NativeObjectWrapperEntry destroy_base;
};

struct NativeObjectCompositeDependencies {
  NativeObjectWrapperEntry destroy_base_subobject;
};

using NativeObjectSequenceRegistrationEntry = std::int32_t(__cdecl*)() noexcept;

struct NativeObjectFixedDependencies {
  void (__cdecl* initialize_surface)() noexcept;
  void (__cdecl* destroy_surface)() noexcept;
  NativeObjectSequenceRegistrationEntry register_surface;
  void (__cdecl* initialize_medium)() noexcept;
  void (__cdecl* destroy_medium)() noexcept;
  NativeObjectSequenceRegistrationEntry register_medium;
};

NativeObjectWrapperDependencies&
native_object_wrapper_dependencies() noexcept;
void reset_native_object_wrapper_dependencies() noexcept;
NativeObjectCompositeDependencies&
native_object_composite_dependencies() noexcept;
void reset_native_object_composite_dependencies() noexcept;
NativeObjectFixedDependencies&
native_object_fixed_dependencies() noexcept;
void reset_native_object_fixed_dependencies() noexcept;

// Native function 0x0047B080. Initialize the base object and five embedded
// surface holders at offsets 0x18, 0x4C, 0x80, 0xB4 and 0xE0, then install
// the composite vtable at 0x00487658.
void* __fastcall initialize_surface_composite_47b080(
    void* object, void*) noexcept;

// Native function 0x0047AFF0. Destroy the five embedded surface holders in
// reverse construction order, then destroy the base subobject.
void __fastcall destroy_surface_composite_47aff0(
    void* object, void*) noexcept;

// Native function 0x0047B230. Initialize the base object and three embedded
// surface holders at offsets 0x18, 0x4C and 0x80, then install vtable
// 0x00487668.
void* __fastcall initialize_medium_surface_composite_47b230(
    void* object, void*) noexcept;

// Native function 0x0047B1C0. Destroy the three embedded surface holders in
// reverse construction order, then destroy the base subobject.
void __fastcall destroy_medium_surface_composite_47b1c0(
    void* object, void*) noexcept;

std::uint8_t* fixed_surface_composite_storage_4b6a98() noexcept;
std::uint8_t* fixed_medium_surface_storage_4b6bc0() noexcept;

// Native function 0x004758F8. Initialize the fixed composite at 0x004B6A98.
void __cdecl initialize_fixed_surface_composite_4758f8() noexcept;

// Native function 0x00475919. Destroy the fixed composite at 0x004B6A98.
void __cdecl destroy_fixed_surface_composite_475919() noexcept;

// Native function 0x00475937. Initialize the fixed medium object at 0x004B6BC0.
void __cdecl initialize_fixed_medium_surface_475937() noexcept;

// Native function 0x00475958. Destroy the fixed medium object at 0x004B6BC0.
void __cdecl destroy_fixed_medium_surface_475958() noexcept;

// Native function 0x004758E9. Initialize the fixed surface object, then register
// its native exit callback through 0x00475907.
void __cdecl run_fixed_surface_lifecycle_4758e9() noexcept;

// Native function 0x00475928. Initialize the fixed medium object, then register
// its native exit callback through 0x00475946.
void __cdecl run_fixed_medium_lifecycle_475928() noexcept;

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
