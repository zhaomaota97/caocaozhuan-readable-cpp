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

CAOCAO_DECLARE_NATIVE_WINDOW_PROCEDURE(window_proc_invoke_slot_1);
CAOCAO_DECLARE_NATIVE_WINDOW_PROCEDURE(window_proc_invoke_slot_2);
CAOCAO_DECLARE_NATIVE_WINDOW_PROCEDURE(window_proc_window_procedure_address_slot_1);
CAOCAO_DECLARE_NATIVE_WINDOW_PROCEDURE(window_proc_window_procedure_address_slot_2);
CAOCAO_DECLARE_NATIVE_WINDOW_PROCEDURE(window_proc_invoke_slot_3);
CAOCAO_DECLARE_NATIVE_WINDOW_PROCEDURE(window_proc_invoke_slot_4);
CAOCAO_DECLARE_NATIVE_WINDOW_PROCEDURE(window_proc_window_procedure_address_slot_3);
CAOCAO_DECLARE_NATIVE_WINDOW_PROCEDURE(window_proc_invoke_slot_5);
CAOCAO_DECLARE_NATIVE_WINDOW_PROCEDURE(window_proc_invoke_slot_6);
CAOCAO_DECLARE_NATIVE_WINDOW_PROCEDURE(window_proc_invoke_slot_7);
CAOCAO_DECLARE_NATIVE_WINDOW_PROCEDURE(window_proc_invoke_slot_8);
CAOCAO_DECLARE_NATIVE_WINDOW_PROCEDURE(window_proc_invoke_slot_9);
CAOCAO_DECLARE_NATIVE_WINDOW_PROCEDURE(window_proc_invoke_slot_10);
CAOCAO_DECLARE_NATIVE_WINDOW_PROCEDURE(window_proc_invoke_slot_11);
CAOCAO_DECLARE_NATIVE_WINDOW_PROCEDURE(window_proc_invoke_slot_12);
CAOCAO_DECLARE_NATIVE_WINDOW_PROCEDURE(window_proc_invoke_slot_13);
CAOCAO_DECLARE_NATIVE_WINDOW_PROCEDURE(window_proc_invoke_slot_14);

#undef CAOCAO_DECLARE_NATIVE_WINDOW_PROCEDURE

}  // namespace caocao::native
