#include <caocao/native/scene_thread_start.hpp>

#include <caocao/native/scene_lifecycle_reset.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

std::uint32_t __cdecl unavailable_open_file(
    void*, const std::uint32_t*, std::uint16_t) noexcept {
  return 0;
}

std::uint32_t __stdcall unavailable_create_thread(
    void*, std::uint32_t, void*, void*, std::uint32_t,
    std::uint32_t*) noexcept {
  return 0;
}

int __stdcall unavailable_set_thread_priority(void*, int) noexcept {
  return 0;
}

constexpr SceneThreadStartDependencies kDefaultDependencies = {
    &unavailable_open_file,
    &unavailable_create_thread,
    &unavailable_set_thread_priority,
};
SceneThreadStartDependencies dependencies = kDefaultDependencies;

void store_u32(void* object, std::size_t offset, std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

}  // namespace

SceneThreadStartDependencies& scene_thread_start_dependencies() noexcept {
  return dependencies;
}

void reset_scene_thread_start_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall start_scene_file_thread_402f7f(
    void* object, void*, const std::uint32_t* path,
    std::uint32_t first, std::uint32_t second) noexcept {
  reset_scene_lifecycle_4025ae(object, nullptr, 1U);
  store_u32(object, 0x10U, first);
  store_u32(object, 0x14U, second);

  auto* const bytes = static_cast<std::uint8_t*>(object);
  (void)close_owned_handle_4192c5(
      reinterpret_cast<std::uint32_t*>(bytes + 8U));
  auto& hooks = scene_thread_start_dependencies();
  if (hooks.open_file(bytes + 8U, path, 0U) == 0U) return 0U;

  (void)exchange_u32_4036a0(object, 1U);
  std::uint32_t thread_id = 0;
  const auto thread = hooks.create_thread(
      nullptr, 0U,
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x00402574U)),
      object, 0U, &thread_id);
  store_u32(object, 4U, thread);
  if (thread != 0U) {
    (void)hooks.set_thread_priority(
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(thread)), 2);
  }
  return 1U;
}

}  // namespace caocao::native
