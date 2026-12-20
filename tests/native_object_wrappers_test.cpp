#include <caocao/native/native_object.hpp>
#include <caocao/native/native_object_wrappers.hpp>

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>

namespace {

using namespace caocao::native;

std::string events;
void* current_object = nullptr;

void check(bool condition) {
  if (!condition) {
    std::cerr << "check failed; events=" << events << '\n';
    std::exit(1);
  }
}

std::uint32_t load(const void* object, std::size_t offset) {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void event_for(void* object, void* base, const char* prefix) {
  events += prefix;
  events += std::to_string(static_cast<std::uint8_t*>(object) -
                           static_cast<std::uint8_t*>(base));
  events += '/';
}

void __fastcall destroy_surface(void* object, void* unused) noexcept {
  (void)unused;
  event_for(object, current_object, "s=");
}

void __fastcall destroy_base(void* object, void* unused) noexcept {
  (void)unused;
  event_for(object, current_object, "b=");
}

}  // namespace

int main() {
  alignas(4) std::uint8_t object[0x40];
  current_object = object;
  auto& hooks = native_object_wrapper_dependencies();
  hooks.destroy_surface = &destroy_surface;
  hooks.destroy_base = &destroy_base;

  std::memset(object, 0x7E, sizeof(object));
  set_native_object_count_4b68c8(5);
  check(initialize_surface_holder_47b2d0(object, nullptr) == object);
  check(global_object_count_4b68c8() == 6);
  check(load(object, 0x00) == 0x004876D0U);
  check(load(object, 0x04) == 0 && load(object, 0x08) == 0);
  check(load(object, 0x0C) == 0 && load(object, 0x14) == 0);
  for (std::size_t offset = 0x18; offset < 0x34; offset += 4) {
    check(load(object, offset) == 0);
  }
  check(load(object, 0x34) == 0x7E7E7E7EU);

  std::memset(object, 0x5A, sizeof(object));
  set_native_object_count_4b68c8(0xFFFFFFFFU);
  check(initialize_small_surface_holder_47b350(object, nullptr) == object);
  check(global_object_count_4b68c8() == 0);
  check(load(object, 0x00) == 0x004876E0U);
  check(load(object, 0x04) == 0 && load(object, 0x08) == 0);
  check(load(object, 0x0C) == 0);
  for (std::size_t offset = 0x10; offset < 0x2C; offset += 4) {
    check(load(object, offset) == 0);
  }
  check(load(object, 0x2C) == 0x5A5A5A5AU);

  events.clear();
  destroy_surface_holder_47b120(object, nullptr);
  check(events == "s=24/b=0/");

  events.clear();
  destroy_small_surface_holder_47b170(object, nullptr);
  check(events == "s=16/b=0/");

  current_object = nullptr;
  reset_native_object_wrapper_dependencies();
  std::cout << "O\n";
  return 0;
}
