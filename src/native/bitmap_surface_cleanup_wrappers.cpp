#include <caocao/native/bitmap_surface_cleanup_wrappers.hpp>

#include <caocao/native/trivial_calls.hpp>
#include <caocao/native/win32_image_wrappers.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kGlobalDeviceContext = 0x00492E24U;
constexpr std::uint32_t kFirstFixedSurface = 0x004B6598U;
constexpr std::uint32_t kSecondFixedSurface = 0x004B6058U;

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void* __cdecl system_global_device_context() noexcept {
  return *reinterpret_cast<void* const*>(
      static_cast<std::uintptr_t>(kGlobalDeviceContext));
}

std::uint32_t __cdecl system_surface_object(
    const void* surface) noexcept {
  return load_u32(surface, 0x20U);
}

std::int32_t __stdcall system_delete_device_context_entry(
    void* device_context) noexcept {
  return delete_device_context(device_context);
}

std::int32_t __stdcall system_delete_object_entry(void* object) noexcept {
  return delete_object(object);
}

void __fastcall system_destroy_surface_entry(
    void* surface, void* unused) noexcept {
  destroy_surface_default_destroy_surface_slot_2(surface, unused);
}

constexpr BitmapSurfaceCleanupDependencies kDefaultDependencies = {
    &system_global_device_context,
    &system_surface_object,
    &system_delete_device_context_entry,
    &system_delete_object_entry,
    &system_destroy_surface_entry,
};

BitmapSurfaceCleanupDependencies dependencies = kDefaultDependencies;

void* fixed_surface(std::uint32_t address) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(address));
}

}  // namespace

BitmapSurfaceCleanupDependencies&
bitmap_surface_cleanup_dependencies() noexcept {
  return dependencies;
}

void reset_bitmap_surface_cleanup_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall cleanup_bitmap_surface(
    void* surface, void*) noexcept {
  auto& hooks = bitmap_surface_cleanup_dependencies();
  if (auto* const device_context = hooks.global_device_context()) {
    (void)hooks.delete_device_context(device_context);
  }
  if (const auto object = hooks.surface_object(surface)) {
    (void)hooks.delete_object(
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(object)));
  }
  hooks.destroy_surface(surface, nullptr);
}

void __cdecl cleanup_fixed_surface_main_slot_1() noexcept {
  cleanup_bitmap_surface(fixed_surface(kFirstFixedSurface), nullptr);
}

void __cdecl cleanup_fixed_surface_main_slot_2() noexcept {
  cleanup_bitmap_surface(fixed_surface(kSecondFixedSurface), nullptr);
}

}  // namespace caocao::native
