#include <caocao/native/startup_io_handles.hpp>

#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/runtime_message_exit.hpp>
#include <caocao/native/startup_heap.hpp>

#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uint32_t kInvalidHandle = 0xffffffffU;
constexpr std::uint8_t kInitialMode = 0x0aU;
constexpr std::uint32_t kFirstChunkBytes = 0x100U;
constexpr std::uintptr_t kNativeCapacity = 0x004BD880U;
constexpr std::uintptr_t kNativeChunks = 0x004BD780U;

std::uint32_t private_handle_capacity = 0U;
std::array<std::uint32_t, kStartupHandleChunkCount> private_chunks{};

char* native_pointer(std::uint32_t address) noexcept {
  return reinterpret_cast<char*>(static_cast<std::uintptr_t>(address));
}

std::uint32_t native_address(const void* pointer) noexcept {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

void __stdcall default_get_startup_information(
    void* information) noexcept {
  ::GetStartupInfoA(static_cast<STARTUPINFOA*>(information));
}

std::uint32_t __stdcall default_get_file_type(
    std::uint32_t handle) noexcept {
  return ::GetFileType(reinterpret_cast<HANDLE>(
      static_cast<std::uintptr_t>(handle)));
}

std::uint32_t __stdcall default_get_standard_handle(
    std::uint32_t selector) noexcept {
  return native_address(::GetStdHandle(static_cast<DWORD>(selector)));
}

std::int32_t __stdcall default_set_handle_count(
    std::uint32_t count) noexcept {
  return ::SetHandleCount(count);
}

std::uint32_t& capacity_storage() noexcept {
  return native_image_is_mapped()
             ? *reinterpret_cast<std::uint32_t*>(kNativeCapacity)
             : private_handle_capacity;
}

std::array<std::uint32_t, kStartupHandleChunkCount>& chunks_storage() noexcept {
  return native_image_is_mapped()
             ? *reinterpret_cast<
                   std::array<std::uint32_t, kStartupHandleChunkCount>*>(
                   kNativeChunks)
             : private_chunks;
}

StartupIoHandleDependencies make_default_dependencies() noexcept {
  return {
      &default_get_startup_information,
      &default_get_file_type,
      &default_get_standard_handle,
      &default_set_handle_count,
      &allocate_heap_block_main,
      &terminate_with_runtime_message,
      &capacity_storage(),
      &chunks_storage(),
  };
}

StartupIoHandleDependencies dependencies = make_default_dependencies();

StartupIoHandle* chunk_handles(std::uint32_t index) noexcept {
  return reinterpret_cast<StartupIoHandle*>(native_pointer(
      (*startup_io_handle_dependencies().chunks)[index]));
}

void initialize_chunk(std::uint32_t chunk_address) noexcept {
  auto* handles = reinterpret_cast<StartupIoHandle*>(
      native_pointer(chunk_address));
  for (std::uint32_t index = 0; index < kStartupHandlesPerChunk; ++index) {
    handles[index].handle = kInvalidHandle;
    handles[index].flags = 0U;
    handles[index].initial_mode = kInitialMode;
    handles[index].padding = {0U, 0U};
  }
}

}  // namespace

StartupIoHandleDependencies& startup_io_handle_dependencies() noexcept {
  if (native_image_is_mapped()) {
    dependencies.capacity = &capacity_storage();
    dependencies.chunks = &chunks_storage();
  }
  return dependencies;
}

void reset_startup_io_handle_dependencies() noexcept {
  private_handle_capacity = 0U;
  private_chunks.fill(0U);
  dependencies = make_default_dependencies();
}

StartupIoHandleSnapshot snapshot_startup_io_handles() noexcept {
  auto& hooks = startup_io_handle_dependencies();
  return {*hooks.capacity,
          (*hooks.capacity + kStartupHandlesPerChunk - 1U) /
              kStartupHandlesPerChunk,
          *hooks.chunks};
}

const StartupIoHandle* startup_io_handle(std::uint32_t index) noexcept {
  if (index >= *startup_io_handle_dependencies().capacity) return nullptr;
  return chunk_handles(index / kStartupHandlesPerChunk) +
         index % kStartupHandlesPerChunk;
}

void __cdecl initialize_startup_io_handles() noexcept {
  auto& hooks = startup_io_handle_dependencies();
  auto& capacity = *hooks.capacity;
  auto& chunks = *hooks.chunks;

  const auto first_chunk = hooks.allocate(kFirstChunkBytes);
  if (first_chunk == 0U) {
    hooks.terminate(0x1bU);
    return;
  }
  chunks[0] = first_chunk;
  capacity = kStartupHandlesPerChunk;
  initialize_chunk(first_chunk);

  STARTUPINFOA information{};
  hooks.get_startup_information(&information);
  if (information.cbReserved2 != 0U && information.lpReserved2 != nullptr) {
    auto* reserved = reinterpret_cast<std::uint8_t*>(information.lpReserved2);
    std::int32_t reserved_count = 0;
    std::memcpy(&reserved_count, reserved, sizeof(reserved_count));
    auto* flags = reserved + sizeof(reserved_count);
    auto* handles = reinterpret_cast<std::uint8_t*>(
        reinterpret_cast<std::uintptr_t>(flags) +
        static_cast<std::uint32_t>(reserved_count));

    if (reserved_count >= static_cast<std::int32_t>(kStartupMaximumHandles)) {
      reserved_count = static_cast<std::int32_t>(kStartupMaximumHandles);
    }

    while (static_cast<std::int32_t>(capacity) < reserved_count) {
      const auto chunk = hooks.allocate(kFirstChunkBytes);
      if (chunk == 0U) {
        reserved_count = static_cast<std::int32_t>(capacity);
        break;
      }
      chunks[capacity / kStartupHandlesPerChunk] = chunk;
      capacity += kStartupHandlesPerChunk;
      initialize_chunk(chunk);
    }

    for (std::int32_t index = 0; index < reserved_count; ++index) {
      std::uint32_t handle = kInvalidHandle;
      std::memcpy(&handle,
                  handles + static_cast<std::uint32_t>(index) * 4U,
                  sizeof(handle));
      const auto inheritance_flags = flags[static_cast<std::uint32_t>(index)];
      if (handle != kInvalidHandle && (inheritance_flags & 1U) != 0U &&
          ((inheritance_flags & 8U) != 0U ||
           hooks.get_file_type(handle) != 0U)) {
        auto* entry = chunk_handles(
            static_cast<std::uint32_t>(index) / kStartupHandlesPerChunk) +
            static_cast<std::uint32_t>(index) % kStartupHandlesPerChunk;
        entry->handle = handle;
        entry->flags = inheritance_flags;
      }
    }
  }

  for (std::uint32_t index = 0; index < 3U; ++index) {
    auto* entry = chunk_handles(0U) + index;
    if (entry->handle != kInvalidHandle) {
      entry->flags |= 0x80U;
      continue;
    }

    entry->flags = 0x81U;
    const auto selector = index == 0U
        ? 0xfffffff6U
        : (index == 1U ? 0xfffffff5U : 0xfffffff4U);
    const auto handle = hooks.get_standard_handle(selector);
    const auto file_type = handle == kInvalidHandle
        ? 0U
        : hooks.get_file_type(handle);
    if (handle == kInvalidHandle || file_type == 0U) {
      entry->flags |= 0x40U;
      continue;
    }
    entry->handle = handle;
    const auto file_type_low = file_type & 0xffU;
    if (file_type_low == 2U) {
      entry->flags |= 0x40U;
    } else if (file_type_low == 3U) {
      entry->flags |= 8U;
    }
  }

  (void)hooks.set_handle_count(capacity);
}

}  // namespace caocao::native
