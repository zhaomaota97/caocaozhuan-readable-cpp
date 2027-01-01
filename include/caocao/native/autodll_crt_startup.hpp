#pragma once

#include <array>
#include <cstdint>

namespace caocao::native {

struct AutoDllVersionInformation {
  std::array<std::uint8_t, 0x94> bytes;
};

struct AutoDllCrtStartupState {
  std::uint32_t* platform_type;
  std::uint32_t* major_version;
  std::uint32_t* minor_version;
  std::uint32_t* encoded_build;
  std::uint32_t* composed_version;
  char** command_line;
  char** environment_strings;
  std::int32_t* startup_reference_count;
  std::uint32_t* shutdown_notification_state;
  std::int32_t* thread_slot;
};

using AutoDllQueryVersionEntry = std::int32_t(__stdcall*)(
    AutoDllVersionInformation* information) noexcept;
using AutoDllStartupHeapEntry = std::uint32_t(__cdecl*)(std::uint32_t) noexcept;
using AutoDllStartupVoidEntry = void(__cdecl*)() noexcept;
using AutoDllStartupIntegerEntry = std::int32_t(__cdecl*)() noexcept;
using AutoDllStartupValueEntry = std::uint32_t(__cdecl*)() noexcept;
using AutoDllStartupPointerEntry = char*(__cdecl*)() noexcept;
using AutoDllStartupInitializerEntry = std::uint32_t(__cdecl*)(
    std::uint32_t) noexcept;
using AutoDllStartupAllocateEntry = void*(__cdecl*)(
    std::uint32_t count, std::uint32_t size) noexcept;
using AutoDllStartupFreeEntry = void(__cdecl*)(void* block) noexcept;
using AutoDllStartupInitializeRecordEntry = void(__cdecl*)(void*) noexcept;
using AutoDllStartupThreadIdEntry = std::uint32_t(__stdcall*)() noexcept;
using AutoDllStartupThreadSetEntry = std::uint32_t(__stdcall*)(
    std::uint32_t index, void* value) noexcept;
using AutoDllStartupCleanupRecordEntry = void(__cdecl*)(void*) noexcept;

struct AutoDllCrtStartupDependencies {
  AutoDllCrtStartupState state;
  AutoDllQueryVersionEntry query_version;
  AutoDllStartupHeapEntry initialize_heap;
  AutoDllStartupValueEntry initialize_thread_runtime;
  AutoDllStartupVoidEntry destroy_heap;
  AutoDllStartupVoidEntry initialize_runtime_checks;
  char* (__stdcall* get_command_line)() noexcept;
  AutoDllStartupPointerEntry convert_environment_strings;
  AutoDllStartupIntegerEntry initialize_io;
  AutoDllStartupIntegerEntry initialize_command_line;
  AutoDllStartupIntegerEntry initialize_environment;
  AutoDllStartupInitializerEntry run_initializers;
  AutoDllStartupVoidEntry destroy_io;
  AutoDllStartupVoidEntry terminate_thread_state;
  AutoDllStartupValueEntry notify_empty_thread;
  AutoDllStartupAllocateEntry allocate_zeroed;
  AutoDllStartupFreeEntry free_block;
  AutoDllStartupInitializeRecordEntry initialize_thread_record;
  AutoDllStartupThreadIdEntry get_current_thread_id;
  AutoDllStartupThreadSetEntry set_thread_value;
  AutoDllStartupCleanupRecordEntry cleanup_thread_record;
};

AutoDllCrtStartupDependencies& autodll_crt_startup_dependencies() noexcept;
void reset_autodll_crt_startup_dependencies() noexcept;
std::uint32_t& autodll_platform_type_fallback() noexcept;
std::uint32_t& autodll_runtime_version_fallback() noexcept;
char*& autodll_environment_block_fallback() noexcept;
char*& autodll_process_command_line_fallback() noexcept;
std::uint32_t& autodll_process_termination_started_fallback() noexcept;

// Native entry 0x1000134B. Handle the AutoDLL CRT process attach, detach,
// thread attach and thread detach reasons with the native heap, thread, I/O,
// command-line, environment, initializer-table and thread-record ordering.
std::int32_t __stdcall run_autodll_crt_startup(
    void* instance, std::uint32_t reason, void* reserved) noexcept;

}  // namespace caocao::native
