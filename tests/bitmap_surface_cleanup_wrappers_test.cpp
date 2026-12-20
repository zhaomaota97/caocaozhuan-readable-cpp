#include <caocao/native/bitmap_surface_cleanup_wrappers.hpp>

#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <string>

namespace {

using namespace caocao::native;

std::uint32_t global_device_context = 0;
std::uint32_t surface_object = 0;
std::string events;

void check(bool condition) {
  if (!condition) std::exit(1);
}

std::string hex32(std::uint32_t value) {
  static constexpr char digits[] = "0123456789abcdef";
  std::string result(8, '0');
  for (int index = 7; index >= 0; --index) {
    result[static_cast<std::size_t>(index)] = digits[value & 0xFU];
    value >>= 4U;
  }
  return result;
}

void event(const char* tag, std::uint32_t value) {
  events += tag;
  events += hex32(value);
  events += '/';
}

std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

void* __cdecl read_global_device_context() noexcept {
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(global_device_context));
}

std::uint32_t __cdecl read_surface_object(const void* surface) noexcept {
  (void)surface;
  return surface_object;
}

std::int32_t __stdcall remove_device_context(void* value) noexcept {
  event("d", pointer_value(value));
  return 1;
}

std::int32_t __stdcall remove_object(void* value) noexcept {
  event("o", pointer_value(value));
  return 1;
}

void __fastcall destroy_surface(void* value, void*) noexcept {
  event("x", pointer_value(value));
}

}  // namespace

int main() {
  auto& hooks = bitmap_surface_cleanup_dependencies();
  hooks.global_device_context = &read_global_device_context;
  hooks.surface_object = &read_surface_object;
  hooks.delete_device_context = &remove_device_context;
  hooks.delete_object = &remove_object;
  hooks.destroy_surface = &destroy_surface;

  global_device_context = 0x61000000U;
  surface_object = 0x62000000U;
  events.clear();
  cleanup_bitmap_surface_40acbc(
      reinterpret_cast<void*>(0x63000000U), nullptr);
  check(events == "d61000000/o62000000/x63000000/");

  global_device_context = 0;
  events.clear();
  cleanup_bitmap_surface_40acbc(
      reinterpret_cast<void*>(0x63000000U), nullptr);
  check(events == "o62000000/x63000000/");

  global_device_context = 0x61000000U;
  surface_object = 0;
  events.clear();
  cleanup_bitmap_surface_40acbc(
      reinterpret_cast<void*>(0x63000000U), nullptr);
  check(events == "d61000000/x63000000/");

  global_device_context = 0;
  events.clear();
  cleanup_bitmap_surface_40acbc(
      reinterpret_cast<void*>(0x63000000U), nullptr);
  check(events == "x63000000/");

  global_device_context = 0x61000000U;
  surface_object = 0x62000000U;
  events.clear();
  cleanup_fixed_surface_47126d();
  check(events == "d61000000/o62000000/x004b6598/");

  events.clear();
  cleanup_fixed_surface_47127c();
  check(events == "d61000000/o62000000/x004b6058/");

  reset_bitmap_surface_cleanup_dependencies();
  std::cout << "O\n";
  return 0;
}
