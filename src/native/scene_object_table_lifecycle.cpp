#include <caocao/native/scene_object_table_lifecycle.hpp>

#include <caocao/native/startup_heap.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::size_t kEntryCount = 0x28U;
constexpr std::size_t kSecondTableOffset = 0xa0U;
constexpr std::size_t kTableBytes = 0x140U;

void __cdecl release_scene_object_adapter(void* object) noexcept {
  free_heap_block_481020(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object)));
}

constexpr SceneObjectTableLifecycleDependencies kDefaultDependencies = {
    &release_scene_object_adapter};
SceneObjectTableLifecycleDependencies dependencies = kDefaultDependencies;

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void* load_pointer(const void* object, std::size_t offset) noexcept {
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(load_u32(object, offset)));
}

}  // namespace

SceneObjectTableLifecycleDependencies&
scene_object_table_lifecycle_dependencies() noexcept {
  return dependencies;
}

void reset_scene_object_table_lifecycle_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void* __fastcall initialize_scene_object_table_403470(
    void* object, void*) noexcept {
  std::memset(object, 0, kSecondTableOffset);
  std::memset(static_cast<std::uint8_t*>(object) + kSecondTableOffset, 0,
              kTableBytes - kSecondTableOffset);
  return object;
}

void __fastcall release_scene_object_table_4034b0(
    void* object, void*) noexcept {
  auto& hooks = scene_object_table_lifecycle_dependencies();
  for (std::size_t index = 0; index < kEntryCount; ++index) {
    hooks.release_scene_object(
        load_pointer(object, index * sizeof(std::uint32_t)));
    hooks.release_scene_object(load_pointer(
        object, kSecondTableOffset + index * sizeof(std::uint32_t)));
  }
}

void* __fastcall destroy_scene_object_table_4032f0(
    void* object, void*, std::uint32_t delete_flag) noexcept {
  release_scene_object_table_4034b0(object, nullptr);
  if ((delete_flag & 1U) != 0U) {
    scene_object_table_lifecycle_dependencies().release_scene_object(object);
  }
  return object;
}

}  // namespace caocao::native
