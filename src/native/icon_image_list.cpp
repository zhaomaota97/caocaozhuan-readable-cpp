#include <caocao/native/icon_image_list.hpp>

#include <caocao/native/bitmap_surface.hpp>
#include <caocao/native/native_message_dialog.hpp>
#include <caocao/native/trivial_calls.hpp>
#include <caocao/native/win32_image_wrappers.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <commctrl.h>

#include <array>
#include <bit>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kAllocationErrorFormat = 0x00486EF0U;
constexpr std::uint32_t kImageListWithoutMask = 0xFEU;
constexpr std::uint32_t kImageListWithMask = 0xFFU;

bool __cdecl default_load_bitmap_resource(
    void* surface, void* module, std::uint32_t resource_id) noexcept {
  return load_bitmap_resource(surface, module, resource_id);
}

void* __cdecl default_refresh_surface_bitmap(void* surface) noexcept {
  return refresh_surface_bitmap(surface);
}

std::int32_t __cdecl default_initialize_surface_mask(
    void* surface, std::uint32_t mask_value) noexcept {
  return initialize_surface_mask(surface, mask_value);
}

void __cdecl default_destroy_surface(void* surface) noexcept {
  destroy_surface_default_destroy_surface_slot_2(surface, nullptr);
}

void __cdecl default_destroy_surface_container(void* surface) noexcept {
  destroy_surface_default_destroy_surface_slot_2(surface, nullptr);
}

void* __stdcall default_create_image_list(
    std::int32_t width, std::int32_t height, std::uint32_t flags,
    std::int32_t initial, std::int32_t grow) noexcept {
  return ::ImageList_Create(width, height, flags, initial, grow);
}

std::int32_t __stdcall default_add_image_list(
    void* list, void* color_bitmap, void* mask_bitmap) noexcept {
  return ::ImageList_Add(static_cast<HIMAGELIST>(list),
      static_cast<HBITMAP>(color_bitmap),
      static_cast<HBITMAP>(mask_bitmap));
}

std::int32_t __stdcall default_destroy_image_list(void* list) noexcept {
  return get_image_list_destroy_entry()(list);
}

void __cdecl default_allocation_error(const char* format) noexcept {
  show_native_error_message(format);
}

constexpr IconImageListDependencies kDefaultDependencies = {
    &default_load_bitmap_resource,
    &default_refresh_surface_bitmap,
    &default_initialize_surface_mask,
    &default_destroy_surface,
    &default_destroy_surface_container,
    &default_create_image_list,
    &default_add_image_list,
    &default_destroy_image_list,
    &default_allocation_error,
};

IconImageListDependencies dependencies = kDefaultDependencies;

std::uint32_t load_u32(const void* address) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, address, sizeof(value));
  return value;
}

void store_u32(void* address, std::uint32_t value) noexcept {
  std::memcpy(address, &value, sizeof(value));
}

std::int32_t wrapping_add(std::int32_t value, std::int32_t amount) noexcept {
  return std::bit_cast<std::int32_t>(
      std::bit_cast<std::uint32_t>(value) +
      std::bit_cast<std::uint32_t>(amount));
}

}  // namespace

IconImageListDependencies& icon_image_list_dependencies() noexcept {
  return dependencies;
}

void reset_icon_image_list_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall construct_icon_image_list(
    void* receiver, void*, void* module, std::int32_t count,
    std::uint32_t masked, std::int32_t size_kind,
    std::int32_t first_resource) noexcept {
  auto& hooks = icon_image_list_dependencies();
  const std::int32_t size = size_kind == 0
      ? 0x10
      : size_kind == 1 ? 0x20 : size_kind;
  std::array<std::uint32_t, 7> surface{};
  const std::uint32_t flags = masked == 0
      ? kImageListWithoutMask
      : kImageListWithMask;

  const auto previous = load_u32(receiver);
  if (previous != 0U) {
    (void)hooks.destroy_image_list(
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(previous)));
  }
  const auto created = hooks.create_image_list(
      size, size, flags, count, count);
  store_u32(receiver, static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(created)));
  if (created == nullptr) {
    hooks.allocation_error(
        reinterpret_cast<const char*>(kAllocationErrorFormat));
  }

  const auto start = wrapping_add(first_resource, -100);
  const auto end = wrapping_add(count, start);
  for (auto index = start; index < end; index = wrapping_add(index, 1)) {
    const auto resource_id = size_kind <= 1
        ? static_cast<std::uint32_t>(size_kind) + 100U +
            std::bit_cast<std::uint32_t>(index) * 2U
        : static_cast<std::uint32_t>(index) + 100U;
    (void)hooks.load_bitmap_resource(surface.data(), module, resource_id);

    void* mask = nullptr;
    if (masked != 0U) {
      mask = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
          hooks.initialize_surface_mask(surface.data(), 0U)));
    }
    void* const color = hooks.refresh_surface_bitmap(surface.data());
    const auto list = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
        load_u32(receiver)));
    (void)hooks.add_image_list(list, color, mask);
    hooks.destroy_surface(surface.data());
  }

  const auto result = load_u32(receiver);
  hooks.destroy_surface_container(surface.data());
  return result;
}

}  // namespace caocao::native
