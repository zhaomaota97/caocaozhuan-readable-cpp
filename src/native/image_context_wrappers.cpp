#include <caocao/native/image_context_wrappers.hpp>

#include <caocao/native/win32_image_wrappers.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kPaletteContext = 0x00492E08U;
constexpr std::uintptr_t kImageListContext0c = 0x00492E0CU;
constexpr std::uintptr_t kImageListContext10 = 0x00492E10U;
constexpr std::uintptr_t kImageListContext14 = 0x00492E14U;
constexpr std::uintptr_t kImageListContext18 = 0x00492E18U;
constexpr std::uintptr_t kImageListContext1c = 0x00492E1CU;

std::uintptr_t __fastcall default_delete_palette(
    void* holder, void*) noexcept {
  delete_palette_object_40b8e0(holder);
  return reinterpret_cast<std::uintptr_t>(holder);
}

std::uintptr_t __fastcall default_destroy_image_list(
    void* holder, void*) noexcept {
  return destroy_image_list_40b17f(holder);
}

constexpr ImageContextWrapperDependencies kDefaultDependencies = {
    &default_delete_palette,
    &default_destroy_image_list,
};

ImageContextWrapperDependencies dependencies = kDefaultDependencies;

void* fixed_context(std::uintptr_t address) noexcept {
  return reinterpret_cast<void*>(address);
}

}  // namespace

ImageContextWrapperDependencies&
image_context_wrapper_dependencies() noexcept {
  return dependencies;
}

void reset_image_context_wrapper_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uintptr_t __cdecl cleanup_palette_context_40b5b3() noexcept {
  return image_context_wrapper_dependencies().delete_palette_object(
      fixed_context(kPaletteContext), nullptr);
}

std::uintptr_t __cdecl destroy_image_list_00492e0c_40b5ff() noexcept {
  return image_context_wrapper_dependencies().destroy_image_list(
      fixed_context(kImageListContext0c), nullptr);
}

std::uintptr_t __cdecl destroy_image_list_00492e10_40b64b() noexcept {
  return image_context_wrapper_dependencies().destroy_image_list(
      fixed_context(kImageListContext10), nullptr);
}

std::uintptr_t __cdecl destroy_image_list_00492e18_40b697() noexcept {
  return image_context_wrapper_dependencies().destroy_image_list(
      fixed_context(kImageListContext18), nullptr);
}

std::uintptr_t __cdecl destroy_image_list_00492e14_40b6e3() noexcept {
  return image_context_wrapper_dependencies().destroy_image_list(
      fixed_context(kImageListContext14), nullptr);
}

std::uintptr_t __cdecl destroy_image_list_00492e1c_40b72f() noexcept {
  return image_context_wrapper_dependencies().destroy_image_list(
      fixed_context(kImageListContext1c), nullptr);
}

}  // namespace caocao::native
