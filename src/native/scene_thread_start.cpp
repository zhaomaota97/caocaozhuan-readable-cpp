#include <caocao/native/scene_thread_start.hpp>

#include <caocao/native/file_open.hpp>
#include <caocao/native/scene_lifecycle_reset.hpp>
#include <caocao/native/scene_worker_start.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

std::uint32_t __cdecl open_scene_file(
    void* handle_slot, const std::uint32_t* path,
    std::uint16_t mode) noexcept {
  return reinterpret_cast<NativeFileHandle*>(handle_slot)
      ->open_file_with_retry(
          reinterpret_cast<const char*>(path), mode);
}

std::uint32_t __stdcall create_scene_thread(
    void* security, std::uint32_t stack_size, void* start_address,
    void* parameter, std::uint32_t creation_flags,
    std::uint32_t* thread_id) noexcept {
  if (reinterpret_cast<std::uintptr_t>(start_address) == 0x00402574U) {
    start_address = reinterpret_cast<void*>(
        reinterpret_cast<std::uintptr_t>(&scene_worker_entry));
  }
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      ::CreateThread(
          static_cast<LPSECURITY_ATTRIBUTES>(security), stack_size,
          reinterpret_cast<LPTHREAD_START_ROUTINE>(start_address), parameter,
          creation_flags, reinterpret_cast<LPDWORD>(thread_id))));
}

int __stdcall set_scene_thread_priority(void* thread, int priority) noexcept {
  return ::SetThreadPriority(static_cast<HANDLE>(thread), priority);
}

constexpr SceneThreadStartDependencies kDefaultDependencies = {
    &open_scene_file,
    &create_scene_thread,
    &set_scene_thread_priority,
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

std::uint32_t __fastcall start_scene_file_thread(
    void* object, void*, const std::uint32_t* path,
    std::uint32_t first, std::uint32_t second) noexcept {
  reset_scene_lifecycle(object, nullptr, 1U);
  store_u32(object, 0x10U, first);
  store_u32(object, 0x14U, second);

  auto* const bytes = static_cast<std::uint8_t*>(object);
  (void)close_owned_handle(
      reinterpret_cast<std::uint32_t*>(bytes + 8U));
  auto& hooks = scene_thread_start_dependencies();
  if (hooks.open_file(bytes + 8U, path, 0U) == 0U) return 0U;

  (void)exchange_u32(object, 1U);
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
