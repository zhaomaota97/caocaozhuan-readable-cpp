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
  return window_proc_game_window_proc(window, message, wparam, lparam);
}

NativeWindowProcedureDependencies dependencies = {
    &default_window_proc,
    &game_window_proc,
};

template <std::uint32_t Identity>
std::uintptr_t dispatch_window_procedure(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  // These wrappers are byte-identical in the original image but their function
  // addresses are observable in WNDCLASSA. Keep a unique relocation in each
  // wrapper so the linker cannot fold their identities together.
  static volatile std::uint32_t identity = Identity;
  (void)identity;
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

#define CAOCAO_DEFINE_NATIVE_WINDOW_PROCEDURE(name, identity)        \
  std::uintptr_t __stdcall name(                                    \
      void* window, std::uint32_t message, std::uintptr_t wparam,    \
      std::intptr_t lparam) noexcept {                              \
    return dispatch_window_procedure<identity>(                      \
        window, message, wparam, lparam);                            \
  }

CAOCAO_DEFINE_NATIVE_WINDOW_PROCEDURE(window_proc_invoke_slot_1, 0x460295U)
CAOCAO_DEFINE_NATIVE_WINDOW_PROCEDURE(window_proc_invoke_slot_2, 0x4602e0U)
CAOCAO_DEFINE_NATIVE_WINDOW_PROCEDURE(window_proc_window_procedure_address_slot_1, 0x45f201U)
CAOCAO_DEFINE_NATIVE_WINDOW_PROCEDURE(window_proc_window_procedure_address_slot_2, 0x45f427U)
CAOCAO_DEFINE_NATIVE_WINDOW_PROCEDURE(window_proc_invoke_slot_3, 0x46032bU)
CAOCAO_DEFINE_NATIVE_WINDOW_PROCEDURE(window_proc_invoke_slot_4, 0x460376U)
CAOCAO_DEFINE_NATIVE_WINDOW_PROCEDURE(window_proc_window_procedure_address_slot_3, 0x4603c1U)
CAOCAO_DEFINE_NATIVE_WINDOW_PROCEDURE(window_proc_invoke_slot_5, 0x460511U)
CAOCAO_DEFINE_NATIVE_WINDOW_PROCEDURE(window_proc_invoke_slot_6, 0x46055cU)
CAOCAO_DEFINE_NATIVE_WINDOW_PROCEDURE(window_proc_invoke_slot_7, 0x4605a7U)
CAOCAO_DEFINE_NATIVE_WINDOW_PROCEDURE(window_proc_invoke_slot_8, 0x4605f2U)
CAOCAO_DEFINE_NATIVE_WINDOW_PROCEDURE(window_proc_invoke_slot_9, 0x46063dU)
CAOCAO_DEFINE_NATIVE_WINDOW_PROCEDURE(window_proc_invoke_slot_10, 0x460688U)
CAOCAO_DEFINE_NATIVE_WINDOW_PROCEDURE(window_proc_invoke_slot_11, 0x4606d3U)
CAOCAO_DEFINE_NATIVE_WINDOW_PROCEDURE(window_proc_invoke_slot_12, 0x46071eU)
CAOCAO_DEFINE_NATIVE_WINDOW_PROCEDURE(window_proc_invoke_slot_13, 0x460769U)
CAOCAO_DEFINE_NATIVE_WINDOW_PROCEDURE(window_proc_invoke_slot_14, 0x4607b4U)

#undef CAOCAO_DEFINE_NATIVE_WINDOW_PROCEDURE

}  // namespace caocao::native
