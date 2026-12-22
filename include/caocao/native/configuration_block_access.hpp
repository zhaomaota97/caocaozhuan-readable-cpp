#pragma once

#include <cstdint>

namespace caocao::native {

using ConfigurationBlockInitEntry = void* (__fastcall*)(void* holder) noexcept;
using ConfigurationBlockOpenEntry = std::uint32_t (__fastcall*)(
    void* holder, void* unused_edx, const char* filename,
    std::uint16_t mode) noexcept;
using ConfigurationBlockPathEntry = const char* (__cdecl*)(
    const char* filename) noexcept;
using ConfigurationBlockCreateEntry = std::uint32_t (__fastcall*)(
    void* holder, void* unused_edx, const char* path) noexcept;
using ConfigurationBlockIoEntry = std::uint32_t (__fastcall*)(
    void* holder, void* unused_edx, std::int32_t offset, void* buffer,
    std::uint32_t bytes) noexcept;
using ConfigurationBlockCloseEntry = std::uint32_t (__fastcall*)(
    void* holder, void* unused_edx) noexcept;

struct ConfigurationBlockAccessDependencies {
  ConfigurationBlockInitEntry init_holder;
  ConfigurationBlockOpenEntry open_existing;
  ConfigurationBlockPathEntry current_directory_path;
  ConfigurationBlockCreateEntry open_or_create;
  ConfigurationBlockIoEntry write_at;
  ConfigurationBlockIoEntry read_at;
  ConfigurationBlockCloseEntry close_handle;
  ConfigurationBlockCloseEntry release_handle;
  const char* resource_name;
};

ConfigurationBlockAccessDependencies&
configuration_block_access_dependencies() noexcept;
void reset_configuration_block_access_dependencies() noexcept;

// Native function 0x0041A1B0. Open SVCMN.E5S read-write. If it already exists,
// build the current-directory path, create it through 0x004190BB, zero the
// complete 0x6C-byte block, replace the byte selected by the low eight bits of
// the first argument, and write the whole block at offset zero. If opening the
// existing file failed, write only the replacement byte at that selected
// offset. Always close and then release the holder.
void __cdecl write_configuration_block_41a1b0(
    std::uint32_t selector, std::uint8_t value) noexcept;

// Native function 0x0041A284. Open SVCMN.E5S read-write. If it already exists,
// build the current-directory path, create it through 0x004190BB, zero the
// complete 0x6C-byte block, and write the whole block at offset zero. Read one
// byte from the offset selected by the low eight bits of the argument, close
// and release the holder, and return the byte read.
std::uint8_t __cdecl read_configuration_block_41a284(
    std::uint32_t selector) noexcept;

void __cdecl write_configuration_block_41a1b0_with_dependencies(
    std::uint32_t selector, std::uint8_t value,
    const ConfigurationBlockAccessDependencies& dependencies) noexcept;
std::uint8_t __cdecl read_configuration_block_41a284_with_dependencies(
    std::uint32_t selector,
    const ConfigurationBlockAccessDependencies& dependencies) noexcept;

}  // namespace caocao::native
