#include <caocao/native/native_object.hpp>
#include <caocao/native/native_object_wrappers.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/trivial_calls.hpp>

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

void __fastcall destroy_base_subobject(void*, void* unused) noexcept {
  (void)unused;
  events += "B=0/";
}

void __cdecl sequence_initialize_surface() noexcept {
  events += "I/";
  initialize_fixed_surface_composite_4758f8();
}

void __cdecl sequence_destroy_surface() noexcept {
  events += "D/";
}

std::int32_t __cdecl sequence_register_surface() noexcept {
  events += "R/";
  return -1;
}

void __cdecl sequence_initialize_medium() noexcept {
  events += "H/";
  initialize_fixed_medium_surface_475937();
}

void __cdecl sequence_destroy_medium() noexcept {
  events += "G/";
}

std::int32_t __cdecl sequence_register_medium() noexcept {
  events += "Q/";
  return 0;
}

}  // namespace

int main() {
  alignas(4) std::uint8_t object[0x40];
  current_object = object;
  auto& hooks = native_object_wrapper_dependencies();
  hooks.destroy_surface = &destroy_surface;
  hooks.destroy_base = &destroy_base;
  native_object_composite_dependencies().destroy_base_subobject =
      &destroy_base_subobject;
  auto& fixed = native_object_fixed_dependencies();
  fixed.initialize_surface = &sequence_initialize_surface;
  fixed.destroy_surface = &sequence_destroy_surface;
  fixed.register_surface = &sequence_register_surface;
  fixed.initialize_medium = &sequence_initialize_medium;
  fixed.destroy_medium = &sequence_destroy_medium;
  fixed.register_medium = &sequence_register_medium;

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

  alignas(4) std::uint8_t composite[0x120];
  current_object = composite;
  std::memset(composite, 0x6D, sizeof(composite));
  set_native_object_count_4b68c8(5);
  check(initialize_surface_composite_47b080(composite, nullptr) == composite);
  check(global_object_count_4b68c8() == 11);
  check(load(composite, 0x00) == 0x00487658U);
  check(load(composite, 0x18) == 0x004876D0U);
  check(load(composite, 0x4C) == 0x004876D0U);
  check(load(composite, 0x80) == 0x004876D0U);
  check(load(composite, 0xB4) == 0x004876E0U);
  check(load(composite, 0xE0) == 0x004876E0U);
  check(load(composite, 0x10C) == 0x6D6D6D6DU);

  events.clear();
  destroy_surface_composite_47aff0(composite, nullptr);
  check(events == "s=240/b=224/s=196/b=180/s=152/b=128/"
                    "s=100/b=76/s=48/b=24/B=0/");

  constexpr std::uint8_t kMediumSeed = 0x2D;
  std::memset(composite, kMediumSeed, sizeof(composite));
  set_native_object_count_4b68c8(0xFFFFFFFFU);
  check(initialize_medium_surface_composite_47b230(composite, nullptr) ==
        composite);
  check(global_object_count_4b68c8() == 3);
  check(load(composite, 0x00) == 0x00487668U);
  check(load(composite, 0x18) == 0x004876D0U);
  check(load(composite, 0x4C) == 0x004876D0U);
  check(load(composite, 0x80) == 0x004876D0U);
  check(load(composite, 0xB4) == 0x2D2D2D2DU);

  events.clear();
  destroy_medium_surface_composite_47b1c0(composite, nullptr);
  check(events == "s=152/b=128/s=100/b=76/s=48/b=24/B=0/");

  auto* surface = fixed_surface_composite_storage_4b6a98();
  std::memset(surface, 0x51, 0x120);
  current_object = surface;
  set_native_object_count_4b68c8(5);
  initialize_fixed_surface_composite_4758f8();
  check(global_object_count_4b68c8() == 11);
  check(load(surface, 0x00) == 0x00487658U);
  events.clear();
  destroy_fixed_surface_composite_475919();
  check(events == "s=240/b=224/s=196/b=180/s=152/b=128/"
                    "s=100/b=76/s=48/b=24/B=0/");

  auto* medium = fixed_medium_surface_storage_4b6bc0();
  std::memset(medium, 0x52, 0xB4);
  current_object = medium;
  set_native_object_count_4b68c8(0xFFFFFFFFU);
  initialize_fixed_medium_surface_475937();
  check(global_object_count_4b68c8() == 3);
  check(load(medium, 0x00) == 0x00487668U);
  events.clear();
  destroy_fixed_medium_surface_475958();
  check(events == "s=152/b=128/s=100/b=76/s=48/b=24/B=0/");

  events.clear();
  run_fixed_surface_lifecycle_4758e9();
  check(events == "I/R/");
  events.clear();
  run_fixed_medium_lifecycle_475928();
  check(events == "H/Q/");

  std::memset(composite, 0x35, sizeof(composite));
  set_native_object_count_4b68c8(5);
  check(initialize_layout_47b2b0(composite, nullptr) == composite);
  check(global_object_count_4b68c8() == 7);
  check(load(composite, 0x00) == 0x00487678U);
  check(load(composite, 0x40) == 0x00486F78U);
  check(load(composite, 0x4C) == 0);
  check(load(composite, 0x50) == 0x35353535U);
  check(constant_pointer_47b340(composite) == 0x00486950U);

  current_object = nullptr;
  reset_native_object_fixed_dependencies();
  reset_native_object_composite_dependencies();
  reset_native_object_wrapper_dependencies();
  std::cout << "O\n";
  return 0;
}
