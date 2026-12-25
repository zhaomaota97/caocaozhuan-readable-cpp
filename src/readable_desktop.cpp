#include <caocao/native/process_startup.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <cstdio>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace {

HMODULE native_resource_module = nullptr;
bool trace_enabled = false;
bool audio_muted = false;

void* __stdcall readable_get_module(const char* name) noexcept {
  if (name == nullptr && native_resource_module != nullptr) {
    return native_resource_module;
  }
  return ::GetModuleHandleA(name);
}

}  // namespace

extern "C" __declspec(dllexport) void __cdecl GhidraSetNativeImageBase(
    void* base) noexcept {
  caocao::native::set_native_image_mapped(base != nullptr);
}

extern "C" __declspec(dllexport) void __cdecl GhidraSetNativeResourceModule(
    HMODULE module) noexcept {
  native_resource_module = module;
}

extern "C" __declspec(dllexport) void __cdecl GhidraSetNativeTrace(
    int enabled) noexcept {
  trace_enabled = enabled != 0;
}

extern "C" __declspec(dllexport) void __cdecl GhidraSetAudioMuted(
    int muted) noexcept {
  audio_muted = muted != 0;
}

extern "C" __declspec(dllexport) void __cdecl crt_program_entry() {
  auto& dependencies = caocao::native::process_startup_dependencies();
  dependencies.get_module = &readable_get_module;
  caocao::native::install_readable_runtime_dependencies();
  if (trace_enabled) std::fprintf(stderr, "readable-host startup begin\n");
  const auto result = caocao::native::run_process_startup();
  if (trace_enabled) {
    std::fprintf(stderr, "readable-host startup complete result=%08lx muted=%d\n",
                 static_cast<unsigned long>(result), audio_muted ? 1 : 0);
  }
}
