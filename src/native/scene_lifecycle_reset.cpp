#include <caocao/native/scene_lifecycle_reset.hpp>

#include <caocao/native/scene_object_table_lifecycle.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

std::uint32_t __fastcall unavailable_wait(void*, void*) noexcept {
  return 0U;
}

constexpr SceneLifecycleResetDependencies kDefaultDependencies = {
    &unavailable_wait};
SceneLifecycleResetDependencies dependencies = kDefaultDependencies;

void* load_pointer(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}

void store_u32(void* object, std::size_t offset, std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

}  // namespace

SceneLifecycleResetDependencies&
scene_lifecycle_reset_dependencies() noexcept {
  return dependencies;
}

void reset_scene_lifecycle_reset_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall reset_scene_lifecycle_4025ae(
    void* object, void*, std::uint32_t wait_for_thread) noexcept {
  if (wait_for_thread != 0U) {
    (void)scene_lifecycle_reset_dependencies().wait_for_thread(object, nullptr);
  }
  auto* const bytes = static_cast<std::uint8_t*>(object);
  std::memset(bytes + 0x1cU, 0, 0x14U);
  std::memset(bytes + 0x30U, 0, 0x14U);
  exchange_u32_4036a0(object, 0U);
  for (std::size_t offset = 0x44U; offset <= 0x54U; offset += 4U) {
    store_u32(object, offset, 0U);
  }
  store_u32(object, 0x18U, 0U);
  bytes[0x58U] = 0U;

  auto* const nested = load_pointer(object, 0xcU);
  if (nested != nullptr) {
    (void)destroy_scene_object_table_4032f0(nested, nullptr, 1U);
  }
  store_u32(object, 0xcU, 0U);
  (void)close_owned_handle_4192c5(
      reinterpret_cast<std::uint32_t*>(bytes + 8U));
  store_u32(object, 0x5cU, 0xfffffc18U);
  store_u32(object, 0x60U, 0xfffffc18U);
}

void __fastcall terminate_scene_lifecycle_40269b(
    void* object, void*) noexcept {
  exchange_u32_4036a0(object, 3U);
  reset_scene_lifecycle_4025ae(object, nullptr, 1U);
}

}  // namespace caocao::native
