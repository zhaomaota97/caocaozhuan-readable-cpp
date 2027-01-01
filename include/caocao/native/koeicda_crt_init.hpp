#pragma once

#include <array>
#include <cstdint>

namespace caocao::native {

struct KoeicdaThreadData;

struct KoeicdaVersionInfo {
  std::uint32_t size;
  std::uint32_t major_version;
  std::uint32_t minor_version;
  std::uint32_t build_number;
  std::uint32_t platform_id;
  std::array<char, 128> service_pack;
};

static_assert(sizeof(KoeicdaVersionInfo) == 0x94);

using KoeicdaVersionQueryEntry = int(__stdcall*)(
    KoeicdaVersionInfo* information) noexcept;
using KoeicdaRuntimeHeapInitEntry = int(__cdecl*)(int reserve_flag) noexcept;
using KoeicdaRuntimeInitEntry = int(__cdecl*)() noexcept;
using KoeicdaRuntimeVoidEntry = void(__cdecl*)() noexcept;
using KoeicdaRuntimeCommandLineEntry = char*(__stdcall*)() noexcept;
using KoeicdaRuntimeEnvironmentEntry = char*(__cdecl*)() noexcept;
using KoeicdaRuntimeCInitEntry = int(__cdecl*)(int mode) noexcept;
using KoeicdaThreadDataAllocateEntry = void*(__cdecl*)(
    std::uint32_t count, std::uint32_t size) noexcept;
using KoeicdaThreadDataFreeEntry = void(__cdecl*)(void* data) noexcept;
using KoeicdaThreadDataInitializeEntry = void(__cdecl*)(
    KoeicdaThreadData* data) noexcept;
using KoeicdaThreadValueSetEntry = int(__stdcall*)(
    std::uint32_t index, void* value) noexcept;
using KoeicdaCrtCurrentThreadIdEntry = std::uint32_t(__stdcall*)() noexcept;

struct KoeicdaCrtInitState {
  std::uint32_t* platform_id;
  std::uint32_t* major_version;
  std::uint32_t* minor_version;
  std::uint32_t* build_number;
  std::uint32_t* composed_version;
  char** command_line;
  char** environment_strings;
  std::int32_t* startup_reference_count;
  std::uint32_t* shutdown_started;
  std::uint32_t* thread_local_index;
};

struct KoeicdaCrtInitDependencies {
  KoeicdaVersionQueryEntry query_version;
  KoeicdaRuntimeHeapInitEntry initialize_heap;
  KoeicdaRuntimeInitEntry initialize_multithreading;
  KoeicdaRuntimeVoidEntry initialize_runtime_checks;
  KoeicdaRuntimeCommandLineEntry get_command_line;
  KoeicdaRuntimeEnvironmentEntry get_environment_strings;
  KoeicdaRuntimeInitEntry initialize_io;
  KoeicdaRuntimeInitEntry initialize_arguments;
  KoeicdaRuntimeInitEntry initialize_environment;
  KoeicdaRuntimeCInitEntry initialize_c;
  KoeicdaRuntimeVoidEntry terminate_io;
  KoeicdaRuntimeVoidEntry terminate_multithreading;
  KoeicdaRuntimeVoidEntry terminate_heap;
  KoeicdaRuntimeVoidEntry cleanup_exit;
  KoeicdaRuntimeVoidEntry release_current_thread_data;
  KoeicdaThreadDataAllocateEntry allocate_thread_data;
  KoeicdaThreadDataFreeEntry free_thread_data;
  KoeicdaThreadDataInitializeEntry initialize_thread_data;
  KoeicdaThreadValueSetEntry set_thread_value;
  KoeicdaCrtCurrentThreadIdEntry get_current_thread_id;
  KoeicdaCrtInitState state;
};

KoeicdaCrtInitDependencies& koeicda_crt_init_dependencies() noexcept;
void reset_koeicda_crt_init_dependencies() noexcept;
std::int32_t& resolve_koeicda_crt_startup_reference_count(
    std::int32_t* configured) noexcept;

// Native entry 0x10001186. Initialize the process CRT and its reference count,
// decrement and tear down an active process, create a per-thread record, or
// release the current thread record. The native DllMain reason is a full dword
// and all unknown reasons return one without side effects.
int __stdcall initialize_crt_runtime(
    void* module, std::uint32_t reason, void* reserved) noexcept;

}  // namespace caocao::native
