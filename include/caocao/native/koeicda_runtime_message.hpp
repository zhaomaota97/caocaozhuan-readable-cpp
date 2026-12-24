#pragma once

#include <cstdint>

namespace caocao::native {

using KoeicdaRuntimeMessageHandleEntry = std::uint32_t(__stdcall*)(
    std::uint32_t selector) noexcept;
using KoeicdaRuntimeMessageWriteEntry = std::int32_t(__stdcall*)(
    std::uint32_t handle, const char* bytes, std::uint32_t count,
    std::uint32_t* written, void* overlapped) noexcept;
using KoeicdaRuntimeMessageModuleNameEntry = std::uint32_t(__stdcall*)(
    std::uint32_t module, char* path, std::uint32_t capacity) noexcept;
using KoeicdaRuntimeMessageBoxEntry = std::int32_t(__cdecl*)(
    const char* text, const char* caption, std::uint32_t type) noexcept;

struct KoeicdaRuntimeMessageDependencies {
  std::uint32_t* shutdown_mode;
  std::uint32_t* diagnostic_mode;
  KoeicdaRuntimeMessageHandleEntry get_standard_handle;
  KoeicdaRuntimeMessageWriteEntry write_file;
  KoeicdaRuntimeMessageModuleNameEntry get_module_file_name;
  KoeicdaRuntimeMessageBoxEntry message_box;
};

KoeicdaRuntimeMessageDependencies&
koeicda_runtime_message_dependencies() noexcept;
void reset_koeicda_runtime_message_dependencies() noexcept;

// Native entry 0x100024D1. Look up one of the nineteen fixed CRT messages.
// Direct diagnostic mode writes the exact table bytes to standard error.
// Otherwise identifiers other than 0xFC build the program-path diagnostic and
// display it with type 0x12010; an absent identifier has no side effects.
void __cdecl write_koeicda_runtime_message(
    std::uint32_t identifier) noexcept;

}  // namespace caocao::native
