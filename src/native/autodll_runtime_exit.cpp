#include <caocao/native/autodll_runtime_exit.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

void* __stdcall default_get_module(const char* module_name) noexcept {
  return ::GetModuleHandleA(module_name);
}

std::uintptr_t __stdcall default_get_procedure(
    void* module, const char* procedure_name) noexcept {
  return reinterpret_cast<std::uintptr_t>(::GetProcAddress(
      static_cast<HMODULE>(module), procedure_name));
}

void __cdecl default_exit_process(std::uint32_t code) noexcept {
  ::ExitProcess(code);
}

void __stdcall default_invoke_managed_exit(std::uint32_t code) noexcept {
  ::ExitProcess(code);
}

const AutoDllRuntimeExitDependencies kDefaultDependencies = {
    &default_get_module,
    &default_get_procedure,
    &default_invoke_managed_exit,
    &default_exit_process,
};

AutoDllRuntimeExitDependencies dependencies = kDefaultDependencies;

}  // namespace

AutoDllRuntimeExitDependencies& autodll_runtime_exit_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_runtime_exit_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl exit_autodll_process_through_runtime(
    std::uint32_t code) noexcept {
  void* module = dependencies.get_module("mscoree.dll");
  if (module != nullptr) {
    const auto procedure = reinterpret_cast<AutoDllManagedExitEntry>(
        dependencies.get_procedure(module, "CorExitProcess"));
    if (procedure != nullptr) dependencies.invoke_managed_exit(code);
  }
  dependencies.exit_process(code);
}

}  // namespace caocao::native
