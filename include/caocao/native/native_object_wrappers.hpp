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

// Initialize the base object and five embedded
// surface holders at offsets 0x18, 0x4C, 0x80, 0xB4 and 0xE0, then install
// the composite vtable at 0x00487658.
void* __fastcall initialize_surface_composite(
    void* object, void*) noexcept;

// Destroy the five embedded surface holders in
// reverse construction order, then destroy the base subobject.
void __fastcall destroy_surface_composite(
    void* object, void*) noexcept;

// Initialize the base object and three embedded
// surface holders at offsets 0x18, 0x4C and 0x80, then install vtable
// 0x00487668.
void* __fastcall initialize_medium_surface_composite(
    void* object, void*) noexcept;

// Destroy the three embedded surface holders in
// reverse construction order, then destroy the base subobject.
void __fastcall destroy_medium_surface_composite(
    void* object, void*) noexcept;

std::uint8_t* fixed_surface_composite_storage() noexcept;
std::uint8_t* fixed_medium_surface_storage() noexcept;

// Initialize the fixed composite at 0x004B6A98.
void __cdecl initialize_fixed_surface_composite() noexcept;

// Destroy the fixed composite at 0x004B6A98.
void __cdecl destroy_fixed_surface_composite() noexcept;

// Initialize the fixed medium object at 0x004B6BC0.
void __cdecl initialize_fixed_medium_surface() noexcept;

// Destroy the fixed medium object at 0x004B6BC0.
void __cdecl destroy_fixed_medium_surface() noexcept;

// Initialize the fixed surface object, then register
// its native exit callback through 0x00475907.
void __cdecl run_fixed_surface_lifecycle() noexcept;

// Initialize the fixed medium object, then register
// its native exit callback through 0x00475946.
void __cdecl run_fixed_medium_lifecycle() noexcept;

// Initialize a base object, clear seven dwords at
// offset 0x18, install vtable 0x004876D0 and clear offsets 0x0C and 0x14.
void* __fastcall initialize_surface_holder(void* object, void*) noexcept;

// Initialize a base object, clear seven dwords at
// offset 0x10, install vtable 0x004876E0 and clear offset 0x0C.
void* __fastcall initialize_small_surface_holder(
    void* object, void*) noexcept;

// Destroy the surface at offset 0x18, then destroy
// the base object.
void __fastcall destroy_surface_holder(void* object, void*) noexcept;

// Destroy the surface at offset 0x10, then destroy
// the base object.
void __fastcall destroy_small_surface_holder(
    void* object, void*) noexcept;

}  // namespace caocao::native
