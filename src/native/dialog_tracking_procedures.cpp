#include <caocao/native/dialog_tracking_procedures.hpp>

#include <caocao/native/direct_sound.hpp>
#include <caocao/native/list_control_runtime.hpp>
#include <caocao/native/native_object.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/startup_heap.hpp>
#include <caocao/native/window_state.hpp>

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kCharBoldObject = 0x004B69B0U;

void* default_allocate_receiver_map(std::uint32_t size) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      allocate_heap_block_default_allocate(size)));
}

void* __fastcall default_initialize_receiver_map(void* allocation) noexcept {
  return clear_first_u32_default_initialize_receiver_map(allocation);
}

std::uint32_t __fastcall default_register_receiver(
    void* map, void*, std::uint32_t window, void* holder) noexcept {
  return register_window_tracker(map, nullptr, window, holder);
}

std::uint32_t default_lookup_receiver(
    const void* head, std::uint32_t key, std::uint32_t* output) noexcept {
  return lookup_linked_list_value(head, key, output);
}

void __cdecl default_reparent(void* parent) noexcept {
  reparent_child_window(parent);
}

void __cdecl default_repaint(
    void* window, std::uintptr_t) noexcept {
  repaint_window_default_refresh_window(window);
}

void __stdcall default_update_char_bold(
    void* object, std::uint32_t command) noexcept {
  // 0x004746AD is the one-argument wrapper around the direct-sound core at
  // 0x00474777: ECX is the fixed two-dword sound state and the stack argument
  // is the sound index. Calling the original address here violates code-only
  // mode because all executable native sections are deliberately read-only.
  play_direct_sound_forced(
      static_cast<DirectSoundState*>(object), nullptr,
      static_cast<std::int32_t>(command));
}

#if defined(_M_IX86)
__declspec(naked) std::uint32_t __stdcall call_vtable_no_args_raw(
    std::uintptr_t, void*) noexcept {
  __asm {
    push ebp
    mov ebp, esp
    mov ecx, dword ptr [ebp + 12]
    mov eax, dword ptr [ebp + 8]
    call eax
    pop ebp
    ret 8
  }
}

__declspec(naked) std::uint32_t __stdcall call_vtable_two_args_raw(
    std::uintptr_t, void*, std::uintptr_t, std::uintptr_t) noexcept {
  __asm {
    push ebp
    mov ebp, esp
    push dword ptr [ebp + 20]
    push dword ptr [ebp + 16]
    mov ecx, dword ptr [ebp + 12]
    mov eax, dword ptr [ebp + 8]
    call eax
    pop ebp
    ret 16
  }
}

__declspec(naked) std::uint32_t __stdcall call_vtable_three_args_raw(
    std::uintptr_t, void*, std::uint32_t, std::uintptr_t,
    std::uintptr_t) noexcept {
  __asm {
    push ebp
    mov ebp, esp
    push dword ptr [ebp + 24]
    push dword ptr [ebp + 20]
    push dword ptr [ebp + 16]
    mov ecx, dword ptr [ebp + 12]
    mov eax, dword ptr [ebp + 8]
    call eax
    pop ebp
    ret 20
  }
}
#else
std::uint32_t __stdcall call_vtable_no_args_raw(
    std::uintptr_t, void*) noexcept {
  return 0U;
}

std::uint32_t __stdcall call_vtable_two_args_raw(
    std::uintptr_t, void*, std::uintptr_t, std::uintptr_t) noexcept {
  return 0U;
}

std::uint32_t __stdcall call_vtable_three_args_raw(
    std::uintptr_t, void*, std::uint32_t, std::uintptr_t,
    std::uintptr_t) noexcept {
  return 0U;
}
#endif

std::uintptr_t load_vtable_procedure(
    void* receiver, std::size_t offset) noexcept {
  std::uintptr_t table = 0;
  std::memcpy(&table, receiver, sizeof(table));
  std::uintptr_t procedure = 0;
  std::memcpy(&procedure,
              reinterpret_cast<const void*>(table + offset),
              sizeof(procedure));
  return procedure;
}

std::uint32_t __cdecl default_invoke_vtable_no_args(
    void* receiver, std::size_t offset) noexcept {
  return call_vtable_no_args_raw(
      load_vtable_procedure(receiver, offset), receiver);
}

std::uint32_t __cdecl default_invoke_vtable_two_args(
    void* receiver, std::size_t offset, std::uintptr_t first,
    std::uintptr_t second) noexcept {
  return call_vtable_two_args_raw(
      load_vtable_procedure(receiver, offset), receiver, first, second);
}

std::uint32_t __cdecl default_invoke_vtable_three_args(
    void* receiver, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept {
  return call_vtable_three_args_raw(
      load_vtable_procedure(receiver, 0U), receiver, message, wparam,
      lparam);
}

constexpr DialogTrackingProcedureDependencies kDefaultDependencies = {
    &default_allocate_receiver_map,
    &default_initialize_receiver_map,
    &default_register_receiver,
    &default_lookup_receiver,
    &default_reparent,
    &default_repaint,
    &default_update_char_bold,
    &default_invoke_vtable_no_args,
    &default_invoke_vtable_two_args,
    &default_invoke_vtable_three_args,
};

DialogTrackingProcedureDependencies dependencies = kDefaultDependencies;

std::uint32_t load_u32(const void* base, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value,
              static_cast<const std::uint8_t*>(base) + offset,
              sizeof(value));
  return value;
}

std::uint8_t load_u8(const void* base, std::size_t offset) noexcept {
  return *(static_cast<const std::uint8_t*>(base) + offset);
}

void store_u32(void* base, std::size_t offset, std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(base) + offset,
              &value, sizeof(value));
}

std::uint32_t value(const void* pointer) noexcept {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

void* pointer(std::uint32_t raw) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(raw));
}

std::uint32_t call_slot_no_args(
    void* receiver, std::size_t offset) noexcept {
  return dialog_tracking_procedure_dependencies().invoke_vtable_no_args(
      receiver, offset);
}

std::uint32_t call_slot_two_args(
    void* receiver, std::size_t offset, std::uintptr_t first,
    std::uintptr_t second) noexcept {
  return dialog_tracking_procedure_dependencies().invoke_vtable_two_args(
      receiver, offset, first, second);
}

std::uint32_t call_slot_three_args(
    void* receiver, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept {
  return dialog_tracking_procedure_dependencies().invoke_vtable_three_args(
      receiver, message, wparam, lparam);
}

std::uint32_t dispatch_default(
    void* receiver, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept {
  return call_slot_three_args(receiver, message, wparam, lparam);
}

std::uint32_t dispatch_after_reparent(
    void* receiver, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept {
  dialog_tracking_procedure_dependencies().reparent(
      pointer(load_u32(receiver, 4U)));
  return dispatch_default(receiver, message, wparam, lparam);
}

}  // namespace

DialogTrackingProcedureDependencies&
dialog_tracking_procedure_dependencies() noexcept {
  return dependencies;
}

void reset_dialog_tracking_procedure_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __stdcall dialog_tracking_window(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept {
  auto& hooks = dialog_tracking_procedure_dependencies();
  auto* holder = reinterpret_cast<void*>(lparam);
  auto* tracker = list_control_tracker();
  std::uint32_t register_result = 0U;

  if (message == 0x110U) {
    if (tracker == nullptr) {
      tracker = hooks.allocate_receiver_map(4U);
      tracker = tracker == nullptr
                    ? nullptr : hooks.initialize_receiver_map(tracker);
      set_list_control_tracker(tracker);
    }
    register_result = hooks.register_receiver(
        tracker, nullptr, value(window), holder);
    store_u32(holder, 4U, value(window));
  }

  tracker = list_control_tracker();
  if (tracker == nullptr) {
    if (message == 0x110U && readable_runtime_trace_enabled()) {
      std::fprintf(stderr,
                   "dialog-tracking init window=%08x tracker=00000000 "
                   "holder=%08x register=%08x dispatch=no-tracker\n",
                   value(window), value(holder), register_result);
      std::fflush(stderr);
    }
    return 0U;
  }

  std::uint32_t receiver = 0;
  const auto lookup_result =
      hooks.lookup_receiver(tracker, value(window), &receiver);
  if (readable_runtime_trace_enabled() &&
      (message == 0x110U || lookup_result == 0U || message == 2U)) {
    std::fprintf(stderr,
                 "dialog-tracking message=%04x window=%08x tracker=%08x "
                 "holder=%08x register=%08x lookup=%08x receiver=%08x\n",
                 message, value(window), value(tracker), value(holder),
                 register_result, lookup_result, receiver);
    std::fflush(stderr);
  }
  if (lookup_result == 0U) {
    return 0U;
  }
  const auto track_action_result = receiver == 0x004B5E98U;
  const auto action_result_before = track_action_result
      ? static_cast<unsigned int>(load_u8(pointer(receiver), 0x28U)) : 0U;
  if (readable_runtime_trace_enabled() &&
      track_action_result &&
      (message == 0x0010U || message == 0x0111U ||
       message == 0x030FU || message == 0x0002U)) {
    std::fprintf(stderr,
                 "dialog-tracking action-message=%04x wparam=%08x "
                 "command=%04x lparam=%08x result-byte=%02x receiver=%08x\n",
                 message, static_cast<std::uint32_t>(wparam),
                 static_cast<unsigned int>(wparam) & 0xFFFFU,
                 static_cast<std::uint32_t>(lparam),
                 static_cast<unsigned int>(
                     load_u8(pointer(receiver), 0x28U)),
                 receiver);
    std::fflush(stderr);
  }
  const auto result = dialog_tracking_message(
      pointer(receiver), nullptr, message, wparam, lparam);
  if (readable_runtime_trace_enabled() &&
      (message == 0x110U || message == 2U)) {
    std::fprintf(stderr,
                 "dialog-tracking result=%08x message=%04x receiver=%08x\n",
                 result, message, receiver);
    std::fflush(stderr);
  }
  if (readable_runtime_trace_enabled() && track_action_result) {
    std::fprintf(stderr,
                 "dialog-tracking action-result-byte before=%02x after=%02x "
                 "receiver=%08x message=%04x dispatch=%08x\n",
                 action_result_before,
                 static_cast<unsigned int>(
                     load_u8(pointer(receiver), 0x28U)),
                 receiver, message, result);
    std::fflush(stderr);
  }
  return result;
}

std::uint32_t __fastcall dialog_tracking_message(
    void* receiver, void*, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept {
  auto& hooks = dialog_tracking_procedure_dependencies();
  if (message <= 0x110U) {
    if (message == 0x110U) {
      (void)call_slot_no_args(receiver, 0x08U);
      (void)call_slot_no_args(receiver, 0x0CU);
      return 0U;
    }
    if (message == 2U) {
      (void)call_slot_no_args(receiver, 0x14U);
      return 0U;
    }
    return dispatch_default(receiver, message, wparam, lparam);
  }

  if (message <= 0x135U) {
    if (message == 0x135U) {
      (void)call_slot_two_args(receiver, 0x20U, wparam, lparam);
      return 0U;
    }
    if (message == 0x111U) {
      if ((wparam & 0xFFFFU) == 2U) {
        if (lparam == 0U && load_u32(receiver, 8U) != 0U) {
          hooks.update_char_bold(
              pointer(static_cast<std::uint32_t>(kCharBoldObject)), 1U);
        }
        (void)call_slot_no_args(receiver, 0x10U);
        return 0U;
      }
      return dispatch_after_reparent(receiver, message, wparam, lparam);
    }
    return dispatch_default(receiver, message, wparam, lparam);
  }

  if (message <= 0x30FU) {
    if (message == 0x30FU) {
      return dispatch_after_reparent(receiver, message, wparam, lparam);
    }
    if (message == 0x136U) {
      (void)call_slot_two_args(receiver, 0x18U, wparam, lparam);
      return 0U;
    }
    if (message == 0x138U) {
      (void)call_slot_two_args(receiver, 0x1CU, wparam, lparam);
      return 0U;
    }
    return dispatch_default(receiver, message, wparam, lparam);
  }

  if (message == 0x311U) {
    hooks.repaint(pointer(load_u32(receiver, 4U)), wparam);
    return 0U;
  }
  return dispatch_default(receiver, message, wparam, lparam);
}

}  // namespace caocao::native
