#pragma once

#include <cstdint>

namespace caocao::native {

using KoeicdaDllMainCallback = int(__stdcall*)(
    void* instance, std::uint32_t reason, void* reserved) noexcept;

struct KoeicdaDllMainCrtStartupDependencies {
  std::int32_t* startup_reference_count;
  KoeicdaDllMainCallback* registered_callback;
  KoeicdaDllMainCallback fixed_callback;
  KoeicdaDllMainCallback initialize_runtime;
};

KoeicdaDllMainCrtStartupDependencies&
koeicda_dll_main_crt_startup_dependencies() noexcept;
void reset_koeicda_dll_main_crt_startup_dependencies() noexcept;

// Native entry 0x10001307. Run the optional registered DLL-main callback,
// initialize the process or thread CRT state when required, invoke the fixed
// DLL-main target, roll back a reason-one failure, and run the teardown
// callback for process-detach and thread-detach reasons.
int __stdcall run_dll_main_crt_startup(
    void* instance, std::uint32_t reason, void* reserved) noexcept;

}  // namespace caocao::native
