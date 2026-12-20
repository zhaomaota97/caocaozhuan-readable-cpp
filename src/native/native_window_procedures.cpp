#include <caocao/native/native_window_procedures.hpp>

#include <caocao/native/game_globals.hpp>
#include <caocao/native/win32_image_wrappers.hpp>

namespace caocao::native {
namespace {

std::uintptr_t __stdcall default_window_proc(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return get_def_window_proc_entry()(window, message, wparam, lparam);
}

std::uintptr_t __cdecl game_window_proc(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return window_proc_47ef5f(window, message, wparam, lparam);
}

NativeWindowProcedureDependencies dependencies = {
    &default_window_proc,
    &game_window_proc,
};

std::uintptr_t dispatch_window_procedure(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  auto& hooks = native_window_procedure_dependencies();
  if (message == 0x111U) {
    return hooks.default_window_proc(window, message, wparam, lparam);
  }
  return hooks.game_window_proc(window, message, wparam, lparam);
}

}  // namespace

NativeWindowProcedureDependencies&
native_window_procedure_dependencies() noexcept {
  return dependencies;
}

void reset_native_window_procedure_dependencies() noexcept {
  dependencies = {&default_window_proc, &game_window_proc};
}

#define CAOCAO_DEFINE_NATIVE_WINDOW_PROCEDURE(name)                  \
  std::uintptr_t __stdcall name(                                    \
      void* window, std::uint32_t message, std::uintptr_t wparam,    \
      std::intptr_t lparam) noexcept {                              \
    return dispatch_window_procedure(window, message, wparam, lparam); \
  }

CAOCAO_DEFINE_NATIVE_WINDOW_PROCEDURE(window_proc_460295)
CAOCAO_DEFINE_NATIVE_WINDOW_PROCEDURE(window_proc_4602e0)
CAOCAO_DEFINE_NATIVE_WINDOW_PROCEDURE(window_proc_46032b)
CAOCAO_DEFINE_NATIVE_WINDOW_PROCEDURE(window_proc_460376)
CAOCAO_DEFINE_NATIVE_WINDOW_PROCEDURE(window_proc_460511)
CAOCAO_DEFINE_NATIVE_WINDOW_PROCEDURE(window_proc_46055c)
CAOCAO_DEFINE_NATIVE_WINDOW_PROCEDURE(window_proc_4605a7)
CAOCAO_DEFINE_NATIVE_WINDOW_PROCEDURE(window_proc_4605f2)
CAOCAO_DEFINE_NATIVE_WINDOW_PROCEDURE(window_proc_46063d)
CAOCAO_DEFINE_NATIVE_WINDOW_PROCEDURE(window_proc_460688)
CAOCAO_DEFINE_NATIVE_WINDOW_PROCEDURE(window_proc_4606d3)
CAOCAO_DEFINE_NATIVE_WINDOW_PROCEDURE(window_proc_46071e)
CAOCAO_DEFINE_NATIVE_WINDOW_PROCEDURE(window_proc_460769)
CAOCAO_DEFINE_NATIVE_WINDOW_PROCEDURE(window_proc_4607b4)

#undef CAOCAO_DEFINE_NATIVE_WINDOW_PROCEDURE

}  // namespace caocao::native
