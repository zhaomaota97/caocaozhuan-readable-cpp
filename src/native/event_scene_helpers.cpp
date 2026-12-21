#include <caocao/native/event_scene_helpers.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/runtime_bridge_helpers.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <array>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kPaletteContainer_4ae4c8 = 0x004AE4C8U;
constexpr std::uint32_t kEventScene_492788 = 0x00492788U;
constexpr char kFormat[] = "MCALL%02u.E5";
constexpr std::array<char, 11> kInitialTemplate = {
    'M', 'C', 'A', 'L', 'L', '0', '0', '.', 'E', '5', 0,
};

std::int32_t __cdecl system_format_mcall(
    char* output, std::uint32_t index) noexcept {
  return ::wsprintfA(output, kFormat, index);
}

std::uint32_t __fastcall native_load_scene_402f7f(
    void* scene, void* unused_edx, const char* path,
    std::uint32_t palette, std::uint32_t limit) noexcept {
  using Entry = std::uint32_t (__fastcall*)(
      void*, void*, const char*, std::uint32_t, std::uint32_t);
  return reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x00402F7FU))(
      scene, unused_edx, path, palette, limit);
}

constexpr EventSceneHelperDependencies kDefaultDependencies = {
    &system_format_mcall,
    &container_extent_pointer_47fa40,
    &native_load_scene_402f7f,
    &load_event_scene_4217ff,
    &present_scene_event_421879,
};

EventSceneHelperDependencies dependencies = kDefaultDependencies;

template <typename T>
T* fixed_pointer(std::uint32_t address) noexcept {
  return reinterpret_cast<T*>(static_cast<std::uintptr_t>(address));
}

}  // namespace

EventSceneHelperDependencies& event_scene_helper_dependencies() noexcept {
  return dependencies;
}

void reset_event_scene_helper_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall load_event_scene_4217ff(
    void* receiver, void* unused_edx, std::uint32_t request) noexcept {
  (void)receiver;
  (void)unused_edx;
  auto& hooks = event_scene_helper_dependencies();
  std::array<char, 12> name{};
  std::memcpy(name.data(), kInitialTemplate.data(), kInitialTemplate.size());
  (void)hooks.format_mcall_name(
      name.data(), (request & 0xFFU) % 100U);
  const auto palette = hooks.lookup_palette_47fa40(
      fixed_pointer<void>(kPaletteContainer_4ae4c8), 0U, 0U, 4U);
  return hooks.load_scene_402f7f(
      fixed_pointer<void>(kEventScene_492788), nullptr, name.data(), palette,
      0x44C00U);
}

void __fastcall conditional_event_scene_4218a9(
    void* receiver, void* unused_edx, std::int32_t center_x,
    std::int32_t center_y, std::uint32_t mode) noexcept {
  (void)unused_edx;
  auto& hooks = event_scene_helper_dependencies();
  if (hooks.load_event_scene(receiver, nullptr, mode) != 0U) {
    hooks.present_event_scene(receiver, nullptr, center_x, center_y);
  }
}

}  // namespace caocao::native
