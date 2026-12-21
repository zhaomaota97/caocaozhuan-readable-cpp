#pragma once

#include <cstdint>

namespace caocao::native {

using NativeDefaultWindowProcedureEntry = std::uintptr_t (__stdcall*)(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;
using NativeGameWindowProcedureEntry = std::uintptr_t (__cdecl*)(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;

struct NativeWindowProcedureDependencies {
  NativeDefaultWindowProcedureEntry default_window_proc;
  NativeGameWindowProcedureEntry game_window_proc;
};

NativeWindowProcedureDependencies&
native_window_procedure_dependencies() noexcept;
void reset_native_window_procedure_dependencies() noexcept;

#define CAOCAO_DECLARE_NATIVE_WINDOW_PROCEDURE(name)                 \
  std::uintptr_t __stdcall name(                                    \
      void* window, std::uint32_t message, std::uintptr_t wparam,    \
      std::intptr_t lparam) noexcept

CAOCAO_DECLARE_NATIVE_WINDOW_PROCEDURE(window_proc_460295);
CAOCAO_DECLARE_NATIVE_WINDOW_PROCEDURE(window_proc_4602e0);
CAOCAO_DECLARE_NATIVE_WINDOW_PROCEDURE(window_proc_45f201);
CAOCAO_DECLARE_NATIVE_WINDOW_PROCEDURE(window_proc_45f427);
CAOCAO_DECLARE_NATIVE_WINDOW_PROCEDURE(window_proc_46032b);
CAOCAO_DECLARE_NATIVE_WINDOW_PROCEDURE(window_proc_460376);
CAOCAO_DECLARE_NATIVE_WINDOW_PROCEDURE(window_proc_4603c1);
CAOCAO_DECLARE_NATIVE_WINDOW_PROCEDURE(window_proc_460511);
CAOCAO_DECLARE_NATIVE_WINDOW_PROCEDURE(window_proc_46055c);
CAOCAO_DECLARE_NATIVE_WINDOW_PROCEDURE(window_proc_4605a7);
CAOCAO_DECLARE_NATIVE_WINDOW_PROCEDURE(window_proc_4605f2);
CAOCAO_DECLARE_NATIVE_WINDOW_PROCEDURE(window_proc_46063d);
CAOCAO_DECLARE_NATIVE_WINDOW_PROCEDURE(window_proc_460688);
CAOCAO_DECLARE_NATIVE_WINDOW_PROCEDURE(window_proc_4606d3);
CAOCAO_DECLARE_NATIVE_WINDOW_PROCEDURE(window_proc_46071e);
CAOCAO_DECLARE_NATIVE_WINDOW_PROCEDURE(window_proc_460769);
CAOCAO_DECLARE_NATIVE_WINDOW_PROCEDURE(window_proc_4607b4);

#undef CAOCAO_DECLARE_NATIVE_WINDOW_PROCEDURE

}  // namespace caocao::native
