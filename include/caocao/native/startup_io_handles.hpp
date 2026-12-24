#pragma once

#include <array>
#include <cstdint>

namespace caocao::native {

constexpr std::uint32_t kStartupHandleChunkCount = 64U;
constexpr std::uint32_t kStartupHandlesPerChunk = 32U;
constexpr std::uint32_t kStartupMaximumHandles = 0x800U;

struct StartupIoHandle {
  std::uint32_t handle;
  std::uint8_t flags;
  std::uint8_t initial_mode;
  std::array<std::uint8_t, 2> padding;
};

struct StartupIoHandleSnapshot {
  std::uint32_t capacity;
  std::uint32_t chunk_count;
  std::array<std::uint32_t, kStartupHandleChunkCount> chunks;
};

using StartupInfoEntry = void(__stdcall*)(void* information) noexcept;
using StartupFileTypeEntry = std::uint32_t(__stdcall*)(
    std::uint32_t handle) noexcept;
using StartupStandardHandleEntry = std::uint32_t(__stdcall*)(
    std::uint32_t selector) noexcept;
using StartupSetHandleCountEntry = std::int32_t(__stdcall*)(
    std::uint32_t count) noexcept;
using StartupHandleAllocateEntry = std::uint32_t(__cdecl*)(
    std::uint32_t size) noexcept;
using StartupHandleExitEntry = void(__cdecl*)(
    std::uint32_t message) noexcept;

struct StartupIoHandleDependencies {
  StartupInfoEntry get_startup_information;
  StartupFileTypeEntry get_file_type;
  StartupStandardHandleEntry get_standard_handle;
  StartupSetHandleCountEntry set_handle_count;
  StartupHandleAllocateEntry allocate;
  StartupHandleExitEntry terminate;
  std::uint32_t* capacity;
  std::array<std::uint32_t, kStartupHandleChunkCount>* chunks;
};

StartupIoHandleDependencies& startup_io_handle_dependencies() noexcept;
void reset_startup_io_handle_dependencies() noexcept;
StartupIoHandleSnapshot snapshot_startup_io_handles() noexcept;
const StartupIoHandle* startup_io_handle(std::uint32_t index) noexcept;

// Allocate the first 32-entry ioinfo chunk, import inherited handles from the
// STARTUPINFO reserved block, grow the chunk table in 32-handle increments up
// to 0x800 entries, then initialize missing standard input/output/error handles
// from their fixed selectors. Preserve inherited-handle flags, file-type bits,
// the 0x0A initial-mode byte, and the final SetHandleCount capacity. Failure to
// allocate the first chunk requests runtime message 0x1B.
void __cdecl initialize_startup_io_handles() noexcept;

}  // namespace caocao::native
