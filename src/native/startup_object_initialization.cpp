#include <caocao/native/startup_object_initialization.hpp>

#include <caocao/native/runtime_primitives.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

void store_u32(void* object, std::size_t offset, std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

void store_u8(void* object, std::size_t offset, std::uint8_t value) noexcept {
  static_cast<std::uint8_t*>(object)[offset] = value;
}

}  // namespace

void* initialize_scene_storage_4033b0(void* object) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(object);
  (void)initialize_render_state_403420(object);
  (void)native_memset_480b30(bytes + 0x0b4, 0, 0x0a0U);
  (void)native_memset_480b30(bytes + 0x154, 0, 0x0a0U);
  (void)native_memset_480b30(bytes + 0x1f4, 0, 0x0a0U);
  store_u32(object, 0x294, 0);
  return object;
}

void* initialize_large_scene_401265(void* object) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(object);
  (void)initialize_scene_storage_4033b0(object);
  store_u32(object, 0x298, 0);
  store_u32(object, 0x29c, 0);
  store_u32(object, 0x2a0, 0);
  store_u8(object, 0x2a4, 0);
  store_u8(object, 0x319, 0);
  (void)native_memset_480b30(bytes + 0x31c, 0, 0x3a0U);
  (void)native_memset_480b30(bytes + 0x6bc, 0, 0x3a0U);
  (void)native_memset_480b30(bytes + 0xa5c, 0, 0x1d0U);
  (void)native_memset_480b30(bytes + 0xc2c, 0, 0x1d0U);
  (void)native_memset_480b30(bytes + 0xdfc, 0, 0x1d4U);
  store_u32(object, 0xfd0, 0);
  return object;
}

void* initialize_registry_state_403510(void* object) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(object);
  (void)clear_first_u32_403320(bytes + 0x08);
  (void)initialize_render_state_403420(bytes + 0x1c);
  (void)initialize_palette_state_403600(bytes + 0x30);
  store_u8(object, 0x58, 0);
  store_u32(object, 0x54, 0);
  store_u32(object, 0x50, 0);
  store_u32(object, 0x4c, 0);
  store_u32(object, 0x48, 0);
  store_u32(object, 0x44, 0);
  store_u32(object, 0x5c, 0xfffffc18U);
  store_u32(object, 0x60, 0xfffffc18U);
  store_u32(object, 0x00, 0);
  store_u32(object, 0x04, 0);
  store_u32(object, 0x0c, 0);
  store_u32(object, 0x10, 0);
  store_u32(object, 0x14, 0);
  store_u32(object, 0x18, 0);
  return object;
}

}  // namespace caocao::native
