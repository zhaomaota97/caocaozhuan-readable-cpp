#include <caocao/native/scene_lifecycle_members.hpp>

#include <caocao/native/runtime_primitives.hpp>
#include <caocao/native/startup_heap.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void store_u32(void* object, std::size_t offset, std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

std::uint8_t load_u8(const void* object, std::size_t offset) noexcept {
  return static_cast<const std::uint8_t*>(object)[offset];
}

void store_u8(void* object, std::size_t offset, std::uint8_t value) noexcept {
  static_cast<std::uint8_t*>(object)[offset] = value;
}

SceneTrackedFreeEntry free_entry = &free_heap_block_481020;

}  // namespace

SceneTrackedFreeEntry& scene_tracked_free_entry() noexcept {
  return free_entry;
}

void reset_scene_tracked_free_entry() noexcept {
  free_entry = &free_heap_block_481020;
}

std::uint32_t __fastcall clear_scene_arrays_4011f2(
    void* object, void*) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(object);
  const auto previous = load_u32(object, 0x294);
  (void)native_memset_480b30(bytes + 0x0b4, 0, 0x0a0U);
  (void)native_memset_480b30(bytes + 0x154, 0, 0x0a0U);
  (void)native_memset_480b30(bytes + 0x1f4, 0, 0x0a0U);
  store_u32(object, 0x294, 0);
  return previous;
}

std::uint32_t __fastcall remove_tracked_scene_pointer_401425(
    void* object, void*, std::uint32_t pointer) noexcept {
  if (pointer == 0U) return 0;
  const auto count = load_u8(object, 0x319);
  for (std::uint8_t index = 0; index < count; ++index) {
    const auto slot = 0x0dfcU + static_cast<std::size_t>(index) * 4U;
    if (load_u32(object, slot) != pointer) continue;
    scene_tracked_free_entry()(pointer);
    const auto new_count = static_cast<std::uint8_t>(count - 1U);
    store_u8(object, 0x319, new_count);
    store_u32(object, slot, load_u32(
        object, 0x0dfcU + static_cast<std::size_t>(new_count) * 4U));
    store_u32(object,
              0x0dfcU + static_cast<std::size_t>(new_count) * 4U, 0);
    return 1;
  }
  return 0;
}

void __fastcall destroy_scene_members_4016ab(void* object, void*) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(object);
  (void)clear_scene_arrays_4011f2(object, nullptr);
  store_u32(object, 0x298, 0);
  store_u32(object, 0x29c, 0);
  store_u32(object, 0x2a0, 0);
  store_u8(object, 0x2a4, 0);
  (void)native_memset_480b30(bytes + 0x31c, 0, 0x3a0U);
  (void)native_memset_480b30(bytes + 0x6bc, 0, 0x3a0U);
  (void)native_memset_480b30(bytes + 0xa5c, 0, 0x1d0U);
  (void)native_memset_480b30(bytes + 0xc2c, 0, 0x1d0U);
  store_u32(object, 0xfd0, 0);
  for (std::uint8_t index = 0; index < load_u8(object, 0x319); ++index) {
    (void)remove_tracked_scene_pointer_401425(
        object, nullptr,
        load_u32(object, 0x0dfcU + static_cast<std::size_t>(index) * 4U));
  }
  store_u8(object, 0x319, 0);
}

}  // namespace caocao::native
