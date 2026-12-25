#pragma once

#include <cstdint>

namespace caocao::native {

using NativeObjectFreeEntry =
    void (__cdecl*)(std::uint32_t block) noexcept;
using NativeObjectAllocateEntry =
    std::uint32_t (__cdecl*)(std::uint32_t size) noexcept;
using NativeObjectOneArgEntry =
    void (__fastcall*)(void* object) noexcept;
using NativeObjectHeapDestructorEntry =
    void* (__fastcall*)(void* object, std::uint32_t flags) noexcept;
using NativeObjectUnlinkEntry =
    std::uint32_t (__stdcall*)(void* map, std::uint32_t key) noexcept;
using NativeObjectLayoutRangeDestroyEntry = void (__stdcall*)(
    void* base, std::uint32_t stride, std::int32_t count,
    std::uint32_t destructor_address) noexcept;
using NativeObjectLookupEntry = std::uint32_t (__fastcall*)(
    const void* map, void* unused_edx, std::uint32_t key,
    std::uint32_t* output) noexcept;

struct NativeObjectLifecycleDependencies {
  NativeObjectAllocateEntry allocate_heap_block_default_allocate;
  NativeObjectFreeEntry free_heap_block_default_free_heap_block;
  NativeObjectUnlinkEntry unlink_window_tracker;
  NativeObjectLayoutRangeDestroyEntry destroy_layout_range_native_object_lifecycle_dependencies;
  NativeObjectHeapDestructorEntry destroy_heap_object;
  NativeObjectHeapDestructorEntry destroy_base_heap_object;
  NativeObjectOneArgEntry destroy_owned_object_native_object_lifecycle_dependencies_slot_1;
  NativeObjectOneArgEntry destroy_owned_object_native_object_lifecycle_dependencies_slot_2;
  NativeObjectOneArgEntry destroy_base_object_helper;
  NativeObjectOneArgEntry destroy_base_object;
  NativeObjectOneArgEntry destroy_subobject;
  NativeObjectOneArgEntry destroy_layout_object_native_object_lifecycle_dependencies;
  NativeObjectOneArgEntry destroy_vtable_object;
  NativeObjectOneArgEntry destroy_windows_object;
  NativeObjectLookupEntry lookup_window_tracker;
};

NativeObjectLifecycleDependencies&
native_object_lifecycle_dependencies() noexcept;
void reset_native_object_lifecycle_dependencies() noexcept;

std::uint32_t native_window_tracker_map() noexcept;
void set_native_window_tracker_map(std::uint32_t value) noexcept;
bool native_image_is_mapped() noexcept;
void set_native_image_mapped(bool mapped) noexcept;

// Insert one window/holder tracker after the last
// node in the native linked list, or return zero when the window key already
// exists. Allocation failure still reports success and stores a null node.
std::uint32_t __fastcall register_window_tracker(
    void* map, void* unused_edx, std::uint32_t window,
    void* holder) noexcept;

// Lazily initialize the global window tracker map,
// store the window at holder +8, replace its WNDPROC with route_tracked_window_message while
// saving the previous procedure at holder +4, then register the holder.
void __fastcall install_window_tracker(
    void* holder, void* unused_edx, std::uint32_t window) noexcept;

// Destroy the owned pointer stored at offset zero
// through destroy_heap_object, preserving the caller's pointer field.
void __fastcall destroy_owned_object_native_object_lifecycle_dependencies_slot_1(void* object) noexcept;

// The base-class ownership helper has the same
// unlink/free semantics as destroy_owned_object but is used by destroy_base_heap_object.
void __fastcall destroy_owned_object_native_object_lifecycle_dependencies_slot_2(void* object) noexcept;

// Remove the first linked-list node whose key at
// offset four matches, clear the detached node's next pointer, destroy it and
// return one; return zero when no node matches.
std::uint32_t __fastcall unlink_window_tracker(
    void* map, std::uint32_t key) noexcept;

// Unregister a window-procedure holder from the
// global map, restore its previous WNDPROC through SetWindowLongA(-4), and
// clear the old-procedure field.
void __fastcall destroy_base_object_helper(void* object) noexcept;

// Install the base vtable, release the window-map
// registration, decrement the native object count and destroy the global map
// when the count reaches zero.
void __fastcall destroy_base_object(void* object) noexcept;

// Run the destroy_owned_object member cleanup and optionally
// free the object, returning the original pointer.
void* __fastcall destroy_heap_object(
    void* object, std::uint32_t flags) noexcept;

// Run the destroy_owned_object member cleanup and optionally
// free the object, returning the original pointer.
void* __fastcall destroy_base_heap_object(
    void* object, std::uint32_t flags) noexcept;

// Alias the base destructor for a 0x40-offset
// composite subobject.
void __fastcall destroy_subobject(void* object) noexcept;

// Destroy the layout object's allocation at offset
// 0x18, then its 0x40-offset subobject and finally its base object.
void __fastcall destroy_layout_object_native_object_lifecycle_dependencies(void* object) noexcept;

// Forward the object to destroy_layout_object.
void __fastcall destroy_vtable_object(void* object) noexcept;

// Forward the object through destroy_vtable_object.
void __fastcall destroy_windows_object(void* object) noexcept;

// Forward receiver +0x0C to destroy_layout_range.
void __fastcall destroy_layout_object_invoke(void* object) noexcept;

// Destroy 0x32 strided elements at receiver +0x1C
// with stride 0x34 and native destructor destroy_atl_window_module.
void __fastcall destroy_layout_range_destroy_layout_object(void* object) noexcept;

// Destroy the text subobject at 0x6A8, then the
// windows-object chain at 0x14.
void __fastcall destroy_text_window_object(void* object) noexcept;

// Destroy windows objects at 0x68 and 0x18, then
// the 0xC-offset subobject.
void __fastcall destroy_text_composite_object(void* object) noexcept;

// Resolve the tracked object for the supplied
// window, invoke its first virtual handler with the complete message, and on
// WM_DESTROY unregister the object and clear its window field before returning
// the handler result.
std::int32_t __stdcall route_tracked_window_message(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept;

}  // namespace caocao::native
