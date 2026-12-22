#pragma once

#include <cstdint>

namespace caocao::native {

using IconImageListLoadEntry = bool(__cdecl*)(
    void* surface, void* module, std::uint32_t resource_id) noexcept;
using IconImageListRefreshEntry = void*(__cdecl*)(void* surface) noexcept;
using IconImageListMaskEntry = std::int32_t(__cdecl*)(
    void* surface, std::uint32_t mask_value) noexcept;
using IconImageListDestroySurfaceEntry = void(__cdecl*)(void* surface) noexcept;
using IconImageListCreateEntry = void*(__stdcall*)(
    std::int32_t width, std::int32_t height, std::uint32_t flags,
    std::int32_t initial, std::int32_t grow) noexcept;
using IconImageListAddEntry = std::int32_t(__stdcall*)(
    void* list, void* color_bitmap, void* mask_bitmap) noexcept;
using IconImageListDestroyEntry = std::int32_t(__stdcall*)(void* list) noexcept;
using IconImageListErrorEntry = void(__cdecl*)(const char* format) noexcept;

struct IconImageListDependencies {
  IconImageListLoadEntry load_bitmap_resource;
  IconImageListRefreshEntry refresh_surface_bitmap;
  IconImageListMaskEntry initialize_surface_mask;
  IconImageListDestroySurfaceEntry destroy_surface;
  IconImageListDestroySurfaceEntry destroy_surface_container;
  IconImageListCreateEntry create_image_list;
  IconImageListAddEntry add_image_list;
  IconImageListDestroyEntry destroy_image_list;
  IconImageListErrorEntry allocation_error;
};

IconImageListDependencies& icon_image_list_dependencies() noexcept;
void reset_icon_image_list_dependencies() noexcept;

// Replace the receiver's image list with a 16, 32 or custom-sized list,
// load a consecutive resource range starting at the supplied native resource
// base, add each colour bitmap with an optional transparency mask, destroy the
// temporary surface after every item, and return the stored list handle.
std::uint32_t __fastcall construct_icon_image_list(
    void* receiver, void* unused_edx, void* module, std::int32_t count,
    std::uint32_t masked, std::int32_t size_kind,
    std::int32_t first_resource) noexcept;

}  // namespace caocao::native
