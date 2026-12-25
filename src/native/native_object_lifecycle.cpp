#include <caocao/native/native_object_lifecycle.hpp>

#include <caocao/native/atl_destructor_wrappers.hpp>
#include <caocao/native/native_object.hpp>
#include <caocao/native/object_lifecycle.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/startup_heap.hpp>
#include <caocao/native/window_state.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <sysinfoapi.h>
#include <memoryapi.h>

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>

namespace caocao::native {
namespace {

constexpr std::uint32_t kBaseVtable = 0x00486f00U;
constexpr std::uint32_t kLayoutVtable = 0x00486f20U;

std::uint32_t window_tracker_map = 0;
constexpr std::uintptr_t kNativeWindowTrackerMap = 0x004B68CCU;
bool native_image_mapped = false;

std::uint32_t load_u32(const void* base, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(base) + offset,
              sizeof(value));
  return value;
}

void store_u32(void* base, std::size_t offset,
               std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(base) + offset, &value,
              sizeof(value));
}

void* pointer(std::uint32_t value) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}

bool native_window_tracker_map_is_writable() noexcept {
  if (!native_image_mapped) return false;
  MEMORY_BASIC_INFORMATION information{};
  if (::VirtualQuery(reinterpret_cast<void*>(kNativeWindowTrackerMap),
                     &information, sizeof(information)) == 0 ||
      information.State != MEM_COMMIT) {
    return false;
  }
  return (information.Protect &
          (PAGE_READWRITE | PAGE_EXECUTE_READWRITE | PAGE_WRITECOPY |
           PAGE_EXECUTE_WRITECOPY)) != 0;
}

std::uint32_t read_window_tracker_map() noexcept {
  if (native_window_tracker_map_is_writable()) {
    return *reinterpret_cast<std::uint32_t*>(kNativeWindowTrackerMap);
  }
  return window_tracker_map;
}

void write_window_tracker_map(std::uint32_t value) noexcept {
  window_tracker_map = value;
  if (native_window_tracker_map_is_writable()) {
    *reinterpret_cast<std::uint32_t*>(kNativeWindowTrackerMap) = value;
  }
}

void __cdecl default_free_heap_block(
    std::uint32_t block) noexcept {
  free_heap_block_default_free_heap_block(block);
}

std::uint32_t __cdecl default_allocate_heap_block(
    std::uint32_t size) noexcept {
  return allocate_heap_block_default_allocate(size);
}

void* __fastcall default_destroy_heap_object(
    void* object, std::uint32_t flags) noexcept {
  return destroy_heap_object(object, flags);
}

void* __fastcall default_destroy_base_heap_object(
    void* object, std::uint32_t flags) noexcept {
  return destroy_base_heap_object(object, flags);
}

std::uint32_t __stdcall default_unlink_window_tracker(
    void* map, std::uint32_t key) noexcept {
  return unlink_window_tracker(map, key);
}

void __stdcall default_destroy_layout_range(
    void* base, std::uint32_t stride, std::int32_t count,
    std::uint32_t) noexcept {
  destroy_object_range_reverse_default_destroy_action_objects(
      base, stride, count,
      reinterpret_cast<ObjectDestructor>(&destroy_atl_window_module));
}

std::uint32_t __fastcall default_lookup_window_tracker(
    const void* map, void*, std::uint32_t key,
    std::uint32_t* output) noexcept {
  return lookup_linked_list_value(map, key, output);
}

constexpr NativeObjectLifecycleDependencies kDefaultDependencies = {
    &default_allocate_heap_block,
    &default_free_heap_block,
    &default_unlink_window_tracker,
    &default_destroy_layout_range,
    &default_destroy_heap_object,
    &default_destroy_base_heap_object,
    &destroy_owned_object_native_object_lifecycle_dependencies_slot_1,
    &destroy_owned_object_native_object_lifecycle_dependencies_slot_2,
    &destroy_base_object_helper,
    &destroy_base_object,
    &destroy_subobject,
    &destroy_layout_object_native_object_lifecycle_dependencies,
    &destroy_vtable_object,
    &destroy_windows_object,
    &default_lookup_window_tracker,
};

NativeObjectLifecycleDependencies dependencies = kDefaultDependencies;

}  // namespace

NativeObjectLifecycleDependencies&
native_object_lifecycle_dependencies() noexcept {
  return dependencies;
}

void reset_native_object_lifecycle_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t native_window_tracker_map() noexcept {
  return read_window_tracker_map();
}

void set_native_window_tracker_map(
    std::uint32_t value) noexcept {
  write_window_tracker_map(value);
}

bool native_image_is_mapped() noexcept {
  return native_image_mapped;
}

void set_native_image_mapped(bool mapped) noexcept {
  native_image_mapped = mapped;
}

std::uint32_t __fastcall register_window_tracker(
    void* map, void*, std::uint32_t window, void* holder) noexcept {
  auto& hooks = native_object_lifecycle_dependencies();
  auto head = load_u32(map, 0);
  if (head == 0) {
    const auto allocation = hooks.allocate_heap_block_default_allocate(0x0cU);
    const auto node = allocation == 0
                          ? 0U
                          : static_cast<std::uint32_t>(
                                reinterpret_cast<std::uintptr_t>(
                                    initialize_three_register_window_tracker(
                                        pointer(allocation), window,
                                        static_cast<std::uint32_t>(
                                            reinterpret_cast<std::uintptr_t>(
                                                holder)))));
    store_u32(map, 0, node);
    return 1;
  }

  while (true) {
    if (load_u32(pointer(head), 4) == window) return 0;
    const auto next = load_u32(pointer(head), 0);
    if (next == 0) {
      const auto allocation = hooks.allocate_heap_block_default_allocate(0x0cU);
      const auto node = allocation == 0
                            ? 0U
                            : static_cast<std::uint32_t>(
                                  reinterpret_cast<std::uintptr_t>(
                                      initialize_three_register_window_tracker(
                                          pointer(allocation), window,
                                          static_cast<std::uint32_t>(
                                              reinterpret_cast<std::uintptr_t>(
                                                  holder)))));
      store_u32(pointer(head), 0, node);
      return 1;
    }
    head = next;
  }
}

void __fastcall install_window_tracker(
    void* holder, void*, std::uint32_t window) noexcept {
  auto& hooks = native_object_lifecycle_dependencies();
  auto map_pointer = read_window_tracker_map();
  if (map_pointer == 0) {
    const auto allocation = hooks.allocate_heap_block_default_allocate(4U);
    const auto map = allocation == 0
                         ? 0U
                         : static_cast<std::uint32_t>(
                               reinterpret_cast<std::uintptr_t>(
                                   clear_first_u32_default_initialize_receiver_map(
                                       pointer(allocation))));
    map_pointer = map;
    write_window_tracker_map(map_pointer);
  }

  store_u32(holder, 8, window);
  const auto previous = static_cast<std::uint32_t>(
      get_set_window_long_entry()(pointer(window), -4,
                                  static_cast<std::int32_t>(
                                      reinterpret_cast<std::uintptr_t>(
                                          &route_tracked_window_message))));
  store_u32(holder, 4, previous);
  (void)register_window_tracker(
      pointer(map_pointer), nullptr, window, holder);
}

void __fastcall destroy_owned_object_native_object_lifecycle_dependencies_slot_1(void* object) noexcept {
  auto& hooks = native_object_lifecycle_dependencies();
  const auto owned = load_u32(object, 0);
  if (owned != 0) {
    (void)hooks.destroy_heap_object(pointer(owned), 1);
  }
}

void __fastcall destroy_owned_object_native_object_lifecycle_dependencies_slot_2(void* object) noexcept {
  auto& hooks = native_object_lifecycle_dependencies();
  const auto owned = load_u32(object, 0);
  if (owned != 0) {
    (void)hooks.destroy_heap_object(pointer(owned), 1);
  }
}

std::uint32_t __fastcall unlink_window_tracker(
    void* map, std::uint32_t key) noexcept {
  auto& hooks = native_object_lifecycle_dependencies();
  auto node = load_u32(map, 0);
  if (node == 0) return 0;

  if (load_u32(pointer(node), 4) == key) {
    store_u32(map, 0, load_u32(pointer(node), 0));
    store_u32(pointer(node), 0, 0);
    (void)hooks.destroy_heap_object(pointer(node), 1);
    return 1;
  }

  while (load_u32(pointer(node), 0) != 0) {
    const auto next = load_u32(pointer(node), 0);
    if (load_u32(pointer(next), 4) == key) {
      store_u32(pointer(node), 0, load_u32(pointer(next), 0));
      store_u32(pointer(next), 0, 0);
      (void)hooks.destroy_heap_object(pointer(next), 1);
      return 1;
    }
    node = next;
  }
  return 0;
}

void __fastcall destroy_base_object_helper(void* object) noexcept {
  const auto old_window_procedure = load_u32(object, 4);
  if (old_window_procedure == 0) return;
  auto& hooks = native_object_lifecycle_dependencies();
  (void)hooks.unlink_window_tracker(
      pointer(read_window_tracker_map()), load_u32(object, 8));
  (void)get_set_window_long_entry()(
      pointer(load_u32(object, 8)), -4,
      static_cast<std::int32_t>(old_window_procedure));
  store_u32(object, 4, 0);
}

void __fastcall destroy_base_object(void* object) noexcept {
  auto& hooks = native_object_lifecycle_dependencies();
  store_u32(object, 0, kBaseVtable);
  hooks.destroy_base_object_helper(object);
  decrement_native_object_count();
  if (global_object_count() == 0) {
    const auto map_pointer = read_window_tracker_map();
    if (map_pointer != 0) {
      (void)hooks.destroy_base_heap_object(
          pointer(map_pointer), 1);
    }
    write_window_tracker_map(0);
  }
}

void* __fastcall destroy_heap_object(
    void* object, std::uint32_t flags) noexcept {
  auto& hooks = native_object_lifecycle_dependencies();
  hooks.destroy_owned_object_native_object_lifecycle_dependencies_slot_1(object);
  if ((flags & 1U) != 0) {
    hooks.free_heap_block_default_free_heap_block(static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(object)));
  }
  return object;
}

void* __fastcall destroy_base_heap_object(
    void* object, std::uint32_t flags) noexcept {
  auto& hooks = native_object_lifecycle_dependencies();
  hooks.destroy_owned_object_native_object_lifecycle_dependencies_slot_2(object);
  if ((flags & 1U) != 0) {
    hooks.free_heap_block_default_free_heap_block(static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(object)));
  }
  return object;
}

void __fastcall destroy_subobject(void* object) noexcept {
  native_object_lifecycle_dependencies().destroy_base_object(object);
}

void __fastcall destroy_layout_object_native_object_lifecycle_dependencies(void* object) noexcept {
  auto& hooks = native_object_lifecycle_dependencies();
  store_u32(object, 0, kLayoutVtable);
  const auto allocation = load_u32(object, 0x18);
  if (allocation != 0) {
    hooks.free_heap_block_default_free_heap_block(allocation);
  }
  hooks.destroy_subobject(
      static_cast<std::uint8_t*>(object) + 0x40);
  hooks.destroy_base_object(object);
}

void __fastcall destroy_vtable_object(void* object) noexcept {
  native_object_lifecycle_dependencies().destroy_layout_object_native_object_lifecycle_dependencies(object);
}

void __fastcall destroy_windows_object(void* object) noexcept {
  native_object_lifecycle_dependencies().destroy_vtable_object(object);
}

void __fastcall destroy_layout_object_invoke(void* object) noexcept {
  destroy_layout_range_destroy_layout_object(static_cast<std::uint8_t*>(object) + 0x0C);
}

void __fastcall destroy_layout_range_destroy_layout_object(void* object) noexcept {
  native_object_lifecycle_dependencies().destroy_layout_range_native_object_lifecycle_dependencies(
      static_cast<std::uint8_t*>(object) + 0x1CU, 0x34U, 0x32,
      0x00475880U);
}

void __fastcall destroy_text_window_object(void* object) noexcept {
  auto& hooks = native_object_lifecycle_dependencies();
  hooks.destroy_subobject(
      static_cast<std::uint8_t*>(object) + 0x6a8);
  hooks.destroy_windows_object(
      static_cast<std::uint8_t*>(object) + 0x14);
}

void __fastcall destroy_text_composite_object(void* object) noexcept {
  auto& hooks = native_object_lifecycle_dependencies();
  hooks.destroy_windows_object(
      static_cast<std::uint8_t*>(object) + 0x68);
  hooks.destroy_windows_object(
      static_cast<std::uint8_t*>(object) + 0x18);
  hooks.destroy_subobject(
      static_cast<std::uint8_t*>(object) + 0x0c);
}

std::int32_t __stdcall route_tracked_window_message(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  auto& hooks = native_object_lifecycle_dependencies();
  std::uint32_t tracker;
  (void)hooks.lookup_window_tracker(
      pointer(read_window_tracker_map()), nullptr,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(window)),
      &tracker);
  const auto vtable = load_u32(pointer(tracker), 0);
  using Handler = std::int32_t(__fastcall*)(
      void*, void*, std::uint32_t, std::uint32_t,
      std::uint32_t) noexcept;
  const auto handler = reinterpret_cast<Handler>(static_cast<std::uintptr_t>(
      load_u32(pointer(vtable), 0)));
  const auto result = handler(
      pointer(tracker), nullptr, message, wparam, lparam);
  if (message == 2U) {
    hooks.destroy_base_object_helper(pointer(tracker));
    store_u32(pointer(tracker), 8, 0);
  }
  return result;
}

}  // namespace caocao::native
