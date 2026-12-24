#pragma once

#include <cstdint>

namespace caocao::native {

using SecurityErrorHandlerEntry = void(__cdecl*)(
    std::uint32_t code, std::uint32_t argument) noexcept;
using SecurityErrorModuleNameEntry = std::uint32_t(__stdcall*)(
    std::uint32_t module, char* path, std::uint32_t capacity) noexcept;
using SecurityErrorMessageBoxEntry = std::int32_t(__cdecl*)(
    const char* text, const char* caption, std::uint32_t type) noexcept;
using SecurityErrorExitEntry = void(__cdecl*)(std::uint32_t code) noexcept;

struct SecurityErrorDependencies {
  SecurityErrorHandlerEntry handler;
  SecurityErrorModuleNameEntry get_module_file_name;
  SecurityErrorMessageBoxEntry message_box;
  SecurityErrorExitEntry exit_process;
};

SecurityErrorDependencies& security_error_dependencies() noexcept;
void reset_security_error_dependencies() noexcept;

// Native entry 0x10005733: invoke a configured security handler with both
// caller arguments, otherwise display the buffer-overrun or unknown-security
// diagnostic and terminate with exit code three.
void __cdecl handle_security_error(
    std::uint32_t code, std::uint32_t argument) noexcept;

}  // namespace caocao::native
