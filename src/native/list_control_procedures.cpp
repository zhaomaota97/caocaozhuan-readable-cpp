#include <caocao/native/list_control_procedures.hpp>

#include <caocao/native/action_dialog_window_routing.hpp>
#include <caocao/native/scalar_fields.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <cstddef>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kActionTableBase = 0x004AE4E0U;
constexpr std::uint32_t kActionTableStride = 0x3CU;
const char* const kDecimalFormat =
    reinterpret_cast<const char*>(static_cast<std::uintptr_t>(0x0048E778U));
const char* const kEmptyFormat =
    reinterpret_cast<const char*>(static_cast<std::uintptr_t>(0x0048E77CU));

ListControlProcedureState current_state = {};

#if defined(_M_IX86)
__declspec(naked) std::uint32_t __stdcall call_thiscall_u32x2_return_raw(
    void*, void*, std::uint32_t, std::uint32_t) {
  __asm {
    push ebp
    mov ebp, esp
    push dword ptr [ebp + 20]
    push dword ptr [ebp + 16]
    mov eax, dword ptr [ebp + 8]
    mov ecx, dword ptr [ebp + 12]
    call eax
    pop ebp
    ret 16
  }
}

__declspec(naked) std::uint32_t __stdcall call_thiscall_u32x4_return_raw(
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t) {
  __asm {
    push ebp
    mov ebp, esp
    push dword ptr [ebp + 28]
    push dword ptr [ebp + 24]
    push dword ptr [ebp + 20]
    push dword ptr [ebp + 16]
    mov eax, dword ptr [ebp + 8]
    mov ecx, dword ptr [ebp + 12]
    call eax
    pop ebp
    ret 24
  }
}
#endif

std::uint32_t __fastcall default_table_byte_443070(
    void* object, void*, std::uint32_t index) noexcept {
  return indexed_byte_443070(object, index);
}

std::uint32_t __fastcall default_table_value_443090(
    void* object, void*, std::uint32_t index) noexcept {
  return indexed_byte_443090(object, index);
}

std::int32_t __fastcall default_query_vtable_54(
    void* object, void*, std::uint32_t first,
    std::uint32_t second) noexcept {
  const auto table = *static_cast<const std::uintptr_t*>(object);
  std::uintptr_t method = 0;
  std::memcpy(&method,
              reinterpret_cast<const void*>(table + 0x54U),
              sizeof(method));
#if defined(_M_IX86)
  return static_cast<std::int32_t>(call_thiscall_u32x2_return_raw(
      reinterpret_cast<void*>(method), object, first, second));
#else
  const auto entry = reinterpret_cast<std::int32_t (*)(
      void*, std::uint32_t, std::uint32_t)>(method);
  return entry(object, first, second);
#endif
}

int default_format_number(
    void* output, const char* format, std::uint32_t value) noexcept {
  return ::wsprintfA(static_cast<LPSTR>(output), format, value);
}

int default_format_literal(void* output, const char* format) noexcept {
  return ::wsprintfA(static_cast<LPSTR>(output), format);
}

void __fastcall default_store_45f650(
    void* object, void*, std::uintptr_t value) noexcept {
  store_u32_45f650(object, static_cast<std::uint32_t>(value));
}

void __fastcall default_store_472a30(
    void* object, void*, std::uintptr_t value) noexcept {
  store_u32_472a30(object, static_cast<std::uint32_t>(value));
}

template <std::uintptr_t kAddress>
std::uint32_t __fastcall default_dispatch(
    void* object, void*, void* window, std::uint32_t message,
    std::uintptr_t wparam, std::uintptr_t lparam) noexcept {
#if defined(_M_IX86)
  return call_thiscall_u32x4_return_raw(
      reinterpret_cast<void*>(kAddress), object,
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window)),
      message, static_cast<std::uint32_t>(wparam),
      static_cast<std::uint32_t>(lparam));
#else
  const auto entry = reinterpret_cast<std::uint32_t (*)(
      void*, void*, std::uint32_t, std::uintptr_t,
      std::uintptr_t)>(kAddress);
  return entry(object, window, message, wparam, lparam);
#endif
}

std::uint32_t __fastcall default_route_46b7ce(
    void* object, void* unused_edx, void* window, std::uint32_t message,
    std::uintptr_t wparam, std::uintptr_t lparam) noexcept {
  return route_action_dialog_window_message_46b7ce(
      object, unused_edx, window, message, wparam,
      reinterpret_cast<void*>(lparam));
}

ListControlProcedureDependencies current_dependencies = {
    &default_table_byte_443070,
    &default_table_value_443090,
    &default_query_vtable_54,
    &default_format_number,
    &default_format_literal,
    &default_store_45f650,
    &default_store_472a30,
    &default_dispatch<0x0046AA02U>,
    &default_route_46b7ce,
    &default_dispatch<0x0046C065U>,
    &default_dispatch<0x004680E7U>,
};

std::uint32_t dispatch_window_message(
    void*& receiver, ListControlStoreEntry store,
    ListControlProcedureDispatchEntry dispatch, void* window,
    std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept {
  if (message == 0x110U) {
    receiver = reinterpret_cast<void*>(lparam);
    store(receiver, nullptr, reinterpret_cast<std::uintptr_t>(window));
  } else if (message == 2U) {
    (void)dispatch(
        receiver, nullptr, window, message, wparam, lparam);
    store(receiver, nullptr, 0U);
    receiver = nullptr;
    return 0U;
  }
  if (receiver == nullptr) return 0U;
  return dispatch(receiver, nullptr, window, message, wparam, lparam);
}

}  // namespace

extern "C" std::uint32_t __cdecl list_control_format_impl(
    void* receiver, void* output, std::uint32_t first,
    std::uint32_t second, std::uint32_t eax_register,
    std::uint32_t ecx_register) noexcept {
  auto& hooks = list_control_procedure_dependencies();
  const auto first_with_residual =
      (ecx_register & 0xFFFFFF00U) | (first & 0xFFU);
  const auto second_with_residual =
      (eax_register & 0xFFFFFF00U) | (second & 0xFFU);
  const auto queried = hooks.query_vtable_54(
      receiver, nullptr, first_with_residual, second_with_residual);
  if (queried == 0xFF) {
    (void)hooks.format_literal(output, kEmptyFormat);
  } else {
    (void)hooks.format_number(
        output, kDecimalFormat, static_cast<std::uint32_t>(queried));
  }
  switch (queried) {
    case 1:
      return 0x100003DU;
    case 2:
      return 0x100005BU;
    case 3:
      return 0x1000026U;
    default:
      return 0x100001EU;
  }
}

ListControlProcedureState& list_control_procedure_state() noexcept {
  return current_state;
}

ListControlProcedureDependencies&
list_control_procedure_dependencies() noexcept {
  return current_dependencies;
}

void reset_list_control_procedure_state() noexcept {
  current_state = {};
}

void reset_list_control_procedure_dependencies() noexcept {
  current_dependencies = {
      &default_table_byte_443070,
      &default_table_value_443090,
      &default_query_vtable_54,
      &default_format_number,
      &default_format_literal,
      &default_store_45f650,
      &default_store_472a30,
      &default_dispatch<0x0046AA02U>,
      &default_route_46b7ce,
      &default_dispatch<0x0046C065U>,
      &default_dispatch<0x004680E7U>,
  };
}

std::uint32_t __fastcall list_control_table_value_46cc12(
    void*, void*, std::uint32_t row, std::uint32_t column) noexcept {
  auto& hooks = list_control_procedure_dependencies();
  const auto* object = reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(
          kActionTableBase + (row & 0xFFU) * kActionTableStride));
  auto* mutable_object = const_cast<void*>(object);
  const auto item = column & 0xFFU;
  if ((hooks.table_byte_443070(
          mutable_object, nullptr, item) & 0xFFU) == 0xFFU) {
    return 0U;
  }
  return hooks.table_value_443090(
      mutable_object, nullptr, item) & 0xFFU;
}

std::uint32_t __cdecl format_list_control_value_with_registers(
    void* receiver, void* output, std::uint32_t first,
    std::uint32_t second, std::uint32_t eax_register,
    std::uint32_t ecx_register) noexcept {
  return list_control_format_impl(
      receiver, output, first, second, eax_register, ecx_register);
}

#if defined(_M_IX86)
__declspec(naked) std::uint32_t __fastcall format_list_control_value_46cd90(
    void*, void*, void*, std::uint32_t, std::uint32_t) noexcept {
  __asm {
    push ebp
    mov ebp, esp
    push ebx
    push esi
    mov ebx, eax
    mov esi, ecx
    push esi
    push ebx
    push dword ptr [ebp + 16]
    push dword ptr [ebp + 12]
    push dword ptr [ebp + 8]
    push esi
    call list_control_format_impl
    add esp, 24
    pop esi
    pop ebx
    pop ebp
    ret 12
  }
}
#else
std::uint32_t __fastcall format_list_control_value_46cd90(
    void* receiver, void*, void* output, std::uint32_t first,
    std::uint32_t second) noexcept {
  return format_list_control_value_with_registers(
      receiver, output, first, second, 0U,
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(receiver)));
}
#endif

std::uint32_t __stdcall list_control_window_46ce1c(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept {
  auto& hooks = list_control_procedure_dependencies();
  auto& state = list_control_procedure_state();
  return dispatch_window_message(
      state.receiver_4b68d8, hooks.store_45f650, hooks.dispatch_46aa02,
      window, message, wparam, lparam);
}

std::uint32_t __stdcall list_control_window_46cea9(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept {
  auto& hooks = list_control_procedure_dependencies();
  auto& state = list_control_procedure_state();
  return dispatch_window_message(
      state.receiver_4b68dc, hooks.store_45f650, hooks.dispatch_46b7ce,
      window, message, wparam, lparam);
}

std::uint32_t __stdcall list_control_window_46cf36(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept {
  auto& hooks = list_control_procedure_dependencies();
  auto& state = list_control_procedure_state();
  return dispatch_window_message(
      state.receiver_4b68e0, hooks.store_45f650, hooks.dispatch_46c065,
      window, message, wparam, lparam);
}

std::uint32_t __stdcall list_control_window_46d00b(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept {
  auto& hooks = list_control_procedure_dependencies();
  auto& state = list_control_procedure_state();
  return dispatch_window_message(
      state.receiver_4b68e4, hooks.store_472a30, hooks.dispatch_4680e7,
      window, message, wparam, lparam);
}

}  // namespace caocao::native
