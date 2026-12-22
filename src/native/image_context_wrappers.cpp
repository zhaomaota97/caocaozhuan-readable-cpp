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
  delete_palette_object_default_delete_palette_slot_2(holder);
  return reinterpret_cast<std::uintptr_t>(holder);
}

std::uintptr_t __fastcall default_destroy_image_list(
    void* holder, void*) noexcept {
  return destroy_image_list_default_destroy_image_list(holder);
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

std::uintptr_t __cdecl cleanup_palette_context() noexcept {
  return image_context_wrapper_dependencies().delete_palette_object(
      fixed_context(kPaletteContext), nullptr);
}

std::uintptr_t __cdecl destroy_image_list_execute_slot_1() noexcept {
  return image_context_wrapper_dependencies().destroy_image_list(
      fixed_context(kImageListContext0c), nullptr);
}

std::uintptr_t __cdecl destroy_image_list_execute_slot_2() noexcept {
  return image_context_wrapper_dependencies().destroy_image_list(
      fixed_context(kImageListContext10), nullptr);
}

std::uintptr_t __cdecl destroy_image_list_execute_slot_3() noexcept {
  return image_context_wrapper_dependencies().destroy_image_list(
      fixed_context(kImageListContext18), nullptr);
}

std::uintptr_t __cdecl destroy_image_list_execute_slot_4() noexcept {
  return image_context_wrapper_dependencies().destroy_image_list(
      fixed_context(kImageListContext14), nullptr);
}

std::uintptr_t __cdecl destroy_image_list_execute_slot_5() noexcept {
  return image_context_wrapper_dependencies().destroy_image_list(
      fixed_context(kImageListContext1c), nullptr);
}

}  // namespace caocao::native
