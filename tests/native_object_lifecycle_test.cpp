#include <caocao/native/native_object.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/window_state.hpp>

#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>

namespace {

using namespace caocao::native;

std::string events;
void event(const char* value) { events += value; }
void check(bool condition) {
  if (!condition) {
    std::cerr << "check failed; events=" << events << '\n';
    std::exit(1);
  }
}

void __cdecl free_block(std::uint32_t value) noexcept {
  event(value == 0x70000000U ? "f7" : "fx");
}
void* __fastcall heap_destroy(
    void* value, std::uint32_t flags) noexcept {
  event(flags == 1U ? "h1" : "h0");
  return value;
}
void* __fastcall base_heap_destroy(
    void* value, std::uint32_t flags) noexcept {
  event(flags == 1U ? "H1" : "H0");
  return value;
}
std::uint32_t __stdcall unlink(void*, std::uint32_t key) noexcept {
  event(key == 0x61000000U ? "u6" : "u?");
  return 1;
}
void __fastcall owned(void*) noexcept { event("c"); }
void __fastcall owned_base(void*) noexcept { event("C"); }
void __fastcall base_helper(void*) noexcept { event("b"); }
void __fastcall base(void*) noexcept { event("p"); }
void __fastcall subobject(void*) noexcept { event("s"); }
void __fastcall layout(void*) noexcept { event("l"); }
void __fastcall vtable(void*) noexcept { event("v"); }
void __fastcall windows(void*) noexcept { event("w"); }
std::int32_t __stdcall set_window_long(
    void* window, std::int32_t index, std::int32_t value) noexcept {
  event(window == reinterpret_cast<void*>(0x61000000U) &&
                index == -4 && value == 0x12345678
            ? "w4"
            : "w?");
  return 1;
}

std::uint32_t load(const void* base, std::size_t offset) {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(base) + offset, 4);
  return value;
}

}  // namespace

int main() {
  alignas(4) std::uint8_t object[0x700]{};
  auto& hooks = native_object_lifecycle_dependencies();
  hooks.free_heap_block_default_free_heap_block = &free_block;
  hooks.destroy_heap_object = &heap_destroy;
  hooks.destroy_base_heap_object = &base_heap_destroy;
  hooks.unlink_window_tracker = &unlink;
  hooks.destroy_owned_object_native_object_lifecycle_dependencies_slot_1 = &owned;
  hooks.destroy_owned_object_native_object_lifecycle_dependencies_slot_2 = &owned_base;
  hooks.destroy_base_object_helper = &base_helper;
  hooks.destroy_base_object = &base;
  hooks.destroy_subobject = &subobject;
  hooks.destroy_layout_object_native_object_lifecycle_dependencies = &layout;
  hooks.destroy_vtable_object = &vtable;
  hooks.destroy_windows_object = &windows;
  set_set_window_long_entry(&set_window_long);

  *reinterpret_cast<std::uint32_t*>(object) = 0x71000000U;
  destroy_owned_object_native_object_lifecycle_dependencies_slot_1(object);
  destroy_owned_object_native_object_lifecycle_dependencies_slot_2(object);
  check(events == "h1h1");

  events.clear();
  destroy_heap_object(object, 1);
  destroy_base_heap_object(object, 0);
  check(events == "cfxC");

  events.clear();
  *reinterpret_cast<std::uint32_t*>(object + 0x18) = 0x70000000U;
  destroy_layout_object_native_object_lifecycle_dependencies(object);
  check(events == "f7sp");

  events.clear();
  *reinterpret_cast<std::uint32_t*>(object + 4) = 0x12345678U;
  *reinterpret_cast<std::uint32_t*>(object + 8) = 0x61000000U;
  set_native_window_tracker_map(0x62000000U);
  destroy_base_object_helper(object);
  check(events == "u6w4");
  check(load(object, 4) == 0);

  events.clear();
  set_native_object_count(2);
  destroy_base_object(object);
  check(events == "b");
  check(load(object, 0) == 0x00486f00U);

  events.clear();
  destroy_vtable_object(object);
  destroy_windows_object(object);
  destroy_text_window_object(object);
  destroy_text_composite_object(object);
  check(events == "lvswwws");

  reset_native_object_lifecycle_dependencies();
  std::cout << "O\n";
  return 0;
}
