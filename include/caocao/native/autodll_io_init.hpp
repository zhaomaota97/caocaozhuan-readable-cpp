#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {

constexpr std::uint32_t kAutoDllInitialIoChunkCapacity = 0x20U;
constexpr std::uint32_t kAutoDllIoHandlesPerChunk = 0x20U;
constexpr std::uint32_t kAutoDllMaximumIoHandles = 0x800U;
constexpr std::uint32_t kAutoDllIoChunkCount =
    kAutoDllMaximumIoHandles / kAutoDllIoHandlesPerChunk;
constexpr std::uint32_t kAutoDllIoChunkBytes = 0x480U;

struct AutoDllIoHandle {
  std::uint32_t os_handle;
  std::uint8_t flags;
  std::uint8_t initial_mode;
  std::array<std::uint8_t, 2> unwritten_padding;
  std::uint32_t critical_section_initialization_count;
  std::array<std::uint8_t, 0x18> critical_section;
};

static_assert(offsetof(AutoDllIoHandle, os_handle) == 0x00);
static_assert(offsetof(AutoDllIoHandle, flags) == 0x04);
static_assert(offsetof(AutoDllIoHandle, initial_mode) == 0x05);
static_assert(offsetof(AutoDllIoHandle, critical_section_initialization_count) ==
              0x08);
static_assert(offsetof(AutoDllIoHandle, critical_section) == 0x0C);
static_assert(sizeof(AutoDllIoHandle) == 0x24);

struct AutoDllIoInitializationState {
  std::array<void*, kAutoDllIoChunkCount> chunks{};
  std::uint32_t capacity = 0U;
};

using AutoDllGetStartupInformationEntry = void(__stdcall*)(void*) noexcept;
using AutoDllGetIoFileTypeEntry = std::uint32_t(__stdcall*)(
    std::uint32_t handle) noexcept;
using AutoDllGetStandardHandleEntry = std::uint32_t(__stdcall*)(
    std::uint32_t selector) noexcept;
using AutoDllSetHandleCountEntry = std::int32_t(__stdcall*)(
    std::uint32_t count) noexcept;
using AutoDllAllocateIoChunkEntry = void*(__cdecl*)(std::uint32_t size) noexcept;
using AutoDllInitializeIoCriticalSectionEntry = std::uint32_t(__stdcall*)(
    void* section, std::uint32_t spin_count) noexcept;
using AutoDllDeleteIoCriticalSectionEntry = void(__stdcall*)(
    void* section) noexcept;
using AutoDllFreeIoChunkEntry = void(__cdecl*)(void* chunk) noexcept;

struct AutoDllIoInitializationDependencies {
  AutoDllIoInitializationState* state;
  AutoDllGetStartupInformationEntry get_startup_information;
  AutoDllGetIoFileTypeEntry get_file_type;
  AutoDllGetStandardHandleEntry get_standard_handle;
  AutoDllSetHandleCountEntry set_handle_count;
  AutoDllAllocateIoChunkEntry allocate_chunk;
  AutoDllInitializeIoCriticalSectionEntry initialize_critical_section;
  AutoDllDeleteIoCriticalSectionEntry delete_critical_section;
  AutoDllFreeIoChunkEntry free_chunk;
};

AutoDllIoInitializationDependencies&
autodll_io_initialization_dependencies() noexcept;
void reset_autodll_io_initialization_dependencies() noexcept;

// AutoDLL's startup I/O record is 0x24 bytes: the operating-system handle,
// inheritance/type flags, the initial text mode, an initialization count and
// an embedded critical section. The bytes between the mode and count are not
// written by the native chunk initializer.

// Native entry 0x10001BC5: allocate the first 32-record I/O chunk, import
// inherited handles from STARTUPINFOA's reserved block, grow the pointer table
// in 32-record chunks up to 0x800 records, and initialize missing standard
// input/output/error records. Return zero on success and -1 when the first
// allocation or a critical-section initialization fails. A later chunk growth
// failure leaves the already allocated capacity usable.
std::int32_t __cdecl initialize_autodll_io_handles() noexcept;

// Native entry 0x10001DC3: scan all 64 pointer-table slots rather than only the
// active capacity. For every non-null chunk, delete the critical section of
// each record whose initialization counter is nonzero, release the chunk
// through AutoDLL's block-release path and clear the table slot. Capacity and
// record contents outside the selected fields are left unchanged.
void __cdecl destroy_autodll_io_handles() noexcept;

}  // namespace caocao::native
