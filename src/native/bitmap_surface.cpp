#include <caocao/native/bitmap_surface.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr char kDisplayDevice[] = "DISPLAY";
constexpr std::size_t kBitmapInfoOffset = 0;
constexpr std::size_t kBitsOffset = 4;
constexpr std::size_t kBitmapHandleOffset = 0x10;

std::int32_t __stdcall default_delete_object(void* object) noexcept {
  return ::DeleteObject(static_cast<HGDIOBJ>(object));
}

void* __stdcall default_create_dib_bitmap(
    void* device_context, const void* bitmap_info_header,
    std::uint32_t init, const void* bits, const void* bitmap_info,
    std::uint32_t usage) noexcept {
  return ::CreateDIBitmap(
      static_cast<HDC>(device_context),
      static_cast<const BITMAPINFOHEADER*>(bitmap_info_header), init,
      bits, static_cast<const BITMAPINFO*>(bitmap_info), usage);
}

void* __cdecl default_create_display_dc() noexcept {
  return ::CreateDCA(kDisplayDevice, nullptr, nullptr, nullptr);
}

std::int32_t __stdcall default_delete_display_dc(void* dc) noexcept {
  return ::DeleteDC(static_cast<HDC>(dc));
}

std::int32_t __stdcall default_get_device_caps(
    void* dc, std::int32_t index) noexcept {
  return ::GetDeviceCaps(static_cast<HDC>(dc), index);
}

void __cdecl default_rebuild_surface_409b6d(void*) noexcept {
}

void* __cdecl default_initialize_surface_409b08(
    void* surface, void* device_context) noexcept {
  return initialize_surface_bitmap_409b08(surface, device_context);
}

BitmapSurfaceDependencies dependencies{
    &default_delete_object,
    &default_create_dib_bitmap,
    &default_create_display_dc,
    &default_delete_display_dc,
    &default_get_device_caps,
    &default_rebuild_surface_409b6d,
    &default_initialize_surface_409b08,
};

void* load_pointer(const void* address) noexcept {
  void* value = nullptr;
  std::memcpy(&value, address, sizeof(value));
  return value;
}

void store_pointer(void* address, void* value) noexcept {
  std::memcpy(address, &value, sizeof(value));
}

std::uint8_t* byte_offset(void* surface, std::size_t offset) noexcept {
  return static_cast<std::uint8_t*>(surface) + offset;
}

}  // namespace

BitmapSurfaceDependencies& bitmap_surface_dependencies() noexcept {
  return dependencies;
}

void reset_bitmap_surface_dependencies() noexcept {
  dependencies = {
      &default_delete_object,
      &default_create_dib_bitmap,
      &default_create_display_dc,
      &default_delete_display_dc,
      &default_get_device_caps,
      &default_rebuild_surface_409b6d,
      &default_initialize_surface_409b08,
  };
}

std::int32_t display_bit_depth_4096a0(void* device_context) noexcept {
  const bool created = device_context == nullptr;
  if (created) device_context = dependencies.create_display_dc();
  const auto depth = dependencies.get_device_caps(device_context, 12);
  if (created) (void)dependencies.delete_display_dc(device_context);
  return depth;
}

void* initialize_surface_bitmap_409b08(
    void* surface, void* device_context) noexcept {
  void* const bitmap_info = load_pointer(
      byte_offset(surface, kBitmapInfoOffset));
  void* const bits = load_pointer(byte_offset(surface, kBitsOffset));
  if (bitmap_info == nullptr || bits == nullptr) return nullptr;

  void* const old_bitmap = load_pointer(
      byte_offset(surface, kBitmapHandleOffset));
  if (old_bitmap != nullptr) {
    (void)dependencies.delete_object(old_bitmap);
  }
  void* const bitmap = dependencies.create_dib_bitmap(
      device_context, bitmap_info, 4U, bits, bitmap_info, 0U);
  store_pointer(byte_offset(surface, kBitmapHandleOffset), bitmap);
  return bitmap;
}

void* refresh_surface_bitmap_40a51c(void* surface) noexcept {
  void* const bitmap_info = load_pointer(
      byte_offset(surface, kBitmapInfoOffset));
  if (bitmap_info == nullptr) return nullptr;

  void* const device_context = dependencies.create_display_dc();
  const auto depth = display_bit_depth_4096a0(device_context);
  std::uint16_t native_bit_count = 0;
  std::memcpy(&native_bit_count,
              static_cast<const std::uint8_t*>(bitmap_info) + 0x0eU,
              sizeof(native_bit_count));
  if (depth == native_bit_count) {
    dependencies.rebuild_surface_409b6d(surface);
  } else {
    (void)dependencies.initialize_surface_409b08(surface, device_context);
  }
  (void)dependencies.delete_display_dc(device_context);
  return load_pointer(byte_offset(surface, kBitmapHandleOffset));
}

}  // namespace caocao::native
