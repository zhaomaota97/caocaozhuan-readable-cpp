#pragma once

#include <array>
#include <cstdint>

namespace caocao::native {

constexpr std::uint32_t kKoeicdaIoHandleChunkCount = 64U;
constexpr std::uint32_t kKoeicdaIoHandlesPerChunk = 32U;
constexpr std::uint32_t kKoeicdaIoMaximumHandles = 0x800U;

struct KoeicdaIoStreamRecord {
  std::uint32_t handle;
  std::uint8_t flags;
  std::uint8_t initial_mode;
  std::array<std::uint8_t, 2> padding;
  std::uint32_t marker;
  std::array<std::uint8_t, 0x18> critical_section;
};

static_assert(sizeof(KoeicdaIoStreamRecord) == 0x24);

using KoeicdaIoAllocateEntry = void*(__cdecl*)(std::uint32_t size) noexcept;
using KoeicdaIoCriticalSectionEntry = int(__cdecl*)(
    void* section, std::uint32_t spin_count) noexcept;
using KoeicdaIoStartupInfoEntry = void(__stdcall*)(
    void* information) noexcept;
using KoeicdaIoFileTypeEntry = std::uint32_t(__stdcall*)(
    std::uint32_t handle) noexcept;
using KoeicdaIoStandardHandleEntry = std::uint32_t(__stdcall*)(
    std::uint32_t selector) noexcept;
using KoeicdaIoSetHandleCountEntry = std::int32_t(__stdcall*)(
    std::uint32_t count) noexcept;

struct KoeicdaIoInitDependencies {
  KoeicdaIoAllocateEntry allocate;
  KoeicdaIoCriticalSectionEntry initialize_critical_section;
  KoeicdaIoStartupInfoEntry get_startup_information;
  KoeicdaIoFileTypeEntry get_file_type;
  KoeicdaIoStandardHandleEntry get_standard_handle;
  KoeicdaIoSetHandleCountEntry set_handle_count;
  std::uint32_t* capacity;
  std::array<void*, kKoeicdaIoHandleChunkCount>* blocks;
};

KoeicdaIoInitDependencies& koeicda_io_init_dependencies() noexcept;
void reset_koeicda_io_init_dependencies() noexcept;
const KoeicdaIoStreamRecord* koeicda_io_stream(std::uint32_t index) noexcept;

// Native entry 0x10001A00. Allocate and initialize the first 32-entry stream
// block, import inherited handles from STARTUPINFO, grow up to 0x800 entries,
// initialize the three standard streams, and publish the final handle count.
// A failed allocation or critical-section initialization returns minus one.
int __cdecl initialize_io_streams() noexcept;

}  // namespace caocao::native
