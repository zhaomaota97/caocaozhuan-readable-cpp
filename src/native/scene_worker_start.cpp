#include <caocao/native/scene_worker_start.hpp>

#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/scene_lifecycle_reset.hpp>
#include <caocao/native/scene_object_table_lifecycle.hpp>
#include <caocao/native/startup_heap.hpp>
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

constexpr std::size_t kTablePointerOffset = 0x0cU;
constexpr std::size_t kStateOffset = 0x50U;
constexpr std::uint32_t kSceneTableBytes = 0x140U;

std::uint32_t __fastcall default_populate_resources(
    void* object, void* unused_edx) noexcept {
  using RawEntry = std::uint32_t(__fastcall*)(void*, void*) noexcept;
  const auto entry = reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x004028a6U));
  return entry(object, unused_edx);
}

void __stdcall default_exit_thread(std::uint32_t exit_code) noexcept {
  ::ExitThread(static_cast<DWORD>(exit_code));
}

void __fastcall default_store_state(
    void* object, std::uint32_t value) noexcept {
  exchange_u32_4036a0(object, value);
}

constexpr SceneLoadDependencies kDefaultLoadDependencies = {
    &restore_scene_header_402805,
    &destroy_scene_object_table_4032f0,
    &swap_startup_heap_retry_flag_480ff0,
    &allocate_heap_block_480fe0,
    &default_populate_resources,
};
SceneLoadDependencies load_dependencies = kDefaultLoadDependencies;

constexpr SceneWorkerDependencies kDefaultWorkerDependencies = {
    &begin_scene_load_4026ba,
    &default_store_state,
    &reset_scene_lifecycle_4025ae,
    &default_exit_thread,
};
SceneWorkerDependencies worker_dependencies = kDefaultWorkerDependencies;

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

void store_u32(void* object, std::size_t offset, std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

}  // namespace

SceneLoadDependencies& scene_load_dependencies() noexcept {
  return load_dependencies;
}

void reset_scene_load_dependencies() noexcept {
  load_dependencies = kDefaultLoadDependencies;
}

std::uint32_t __fastcall begin_scene_load_4026ba(
    void* object, void* unused_edx) noexcept {
  auto& hooks = load_dependencies;
  if (hooks.restore_header(object, unused_edx) == 0U) return 0U;

  const auto row_width = product_fields_4036c0(object);
  const auto row_origin = increment_and_read_402544(object, row_width);
  store_u32(object, kStateOffset, row_origin);

  auto* const old_table = load_pointer(object, kTablePointerOffset);
  if (old_table != nullptr) {
    (void)hooks.destroy_table(old_table, nullptr, 1U);
    store_u32(object, kTablePointerOffset, 0U);
  }

  const auto previous_heap_flag = hooks.swap_heap_flag(0U);
  const auto allocation = hooks.allocate_heap(kSceneTableBytes);
  auto* const table = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(allocation));
  if (table != nullptr) {
    (void)initialize_scene_object_table_403470(table, nullptr);
  }
  store_u32(object, kTablePointerOffset, allocation);
  (void)hooks.swap_heap_flag(previous_heap_flag);

  if (load_pointer(object, kTablePointerOffset) != nullptr) {
    if (hooks.populate_resources(object, nullptr) != 0U) return 1U;
    (void)hooks.destroy_table(
        load_pointer(object, kTablePointerOffset), nullptr, 1U);
    store_u32(object, kTablePointerOffset, 0U);
  }
  return 1U;
}

SceneWorkerDependencies& scene_worker_dependencies() noexcept {
  return worker_dependencies;
}

void reset_scene_worker_dependencies() noexcept {
  worker_dependencies = kDefaultWorkerDependencies;
}

std::uint32_t __stdcall scene_worker_entry_402574(void* object) noexcept {
  auto& hooks = worker_dependencies;
  if (hooks.begin_load(object, nullptr) == 0U) {
    hooks.reset_scene(object, nullptr, 0U);
  } else {
    hooks.store_state(object, 2U);
  }
  const auto exit_code = load_u32(object, 0U);
  hooks.exit_thread(exit_code);
  return load_u32(object, 0U);
}

}  // namespace caocao::native
