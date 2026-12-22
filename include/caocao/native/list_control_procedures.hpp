#pragma once

#include <cstdint>

namespace caocao::native {

using ListControlTableByteEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t index) noexcept;
using ListControlVtable54Entry = std::int32_t(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t first,
    std::uint32_t second) noexcept;
using ListControlFormatNumberEntry = int(__cdecl*)(
    void* output, const char* format, std::uint32_t value) noexcept;
using ListControlFormatLiteralEntry = int(__cdecl*)(
    void* output, const char* format) noexcept;
using ListControlStoreEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uintptr_t value) noexcept;
using ListControlProcedureDispatchEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx, void* window, std::uint32_t message,
    std::uintptr_t wparam, std::uintptr_t lparam) noexcept;

struct ListControlProcedureState {
  void* receiver_list_control_procedure_state_slot_1;
  void* receiver_list_control_procedure_state_slot_2;
  void* receiver_list_control_procedure_state_slot_3;
  void* receiver_list_control_procedure_state_slot_4;
};

struct ListControlProcedureDependencies {
  ListControlTableByteEntry table_byte;
  ListControlTableByteEntry table_value;
  ListControlVtable54Entry query_vtable_54;
  ListControlFormatNumberEntry format_number;
  ListControlFormatLiteralEntry format_literal;
  ListControlStoreEntry store_list_control_window;
  ListControlStoreEntry store_action_dialog_constructor_dependencies_slot_1;
  ListControlProcedureDispatchEntry dispatch_list_control_procedure_dependencies_slot_1;
  ListControlProcedureDispatchEntry dispatch_list_control_procedure_dependencies_slot_2;
  ListControlProcedureDispatchEntry dispatch_list_control_procedure_dependencies_slot_3;
  ListControlProcedureDispatchEntry dispatch_list_control_procedure_dependencies_slot_4;
};

ListControlProcedureState& list_control_procedure_state() noexcept;
ListControlProcedureDependencies&
list_control_procedure_dependencies() noexcept;
void reset_list_control_procedure_state() noexcept;
void reset_list_control_procedure_dependencies() noexcept;

// Native function 0x0046CC12. Read one action-row byte and, unless it is
// 0xFF, read and return the corresponding row-prefix byte from 0x00443090.
std::uint32_t __fastcall list_control_table_value(
    void* unused_receiver, void* unused_edx, std::uint32_t row,
    std::uint32_t column) noexcept;

// Native function 0x0046CD90. Query virtual slot +0x54 with both low-byte
// arguments, format the integer result (or "--" for 0xFF), then map the exact
// full result to one of the native position constants.
std::uint32_t __fastcall format_list_control_value(
    void* receiver, void* unused_edx, void* output,
    std::uint32_t first, std::uint32_t second) noexcept;

// Readable entry preserving the incoming EAX and ECX register residuals used
// by the native low-byte replacement instructions in 0x0046CD90.
std::uint32_t __cdecl format_list_control_value_with_registers(
    void* receiver, void* output, std::uint32_t first,
    std::uint32_t second, std::uint32_t eax_register,
    std::uint32_t ecx_register) noexcept;

// Native function 0x0046CE1C. Bind global receiver 0x004B68D8 at
// WM_INITDIALOG and forward through 0x0046AA02.
std::uint32_t __stdcall list_control_window_run_slot_1(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept;

// Native function 0x0046CEA9. Bind global receiver 0x004B68DC at
// WM_INITDIALOG and forward through 0x0046B7CE.
std::uint32_t __stdcall list_control_window_run_slot_2(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept;

// Native function 0x0046CF36. Bind global receiver 0x004B68E0 at
// WM_INITDIALOG and forward through 0x0046C065.
std::uint32_t __stdcall list_control_window_run_slot_3(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept;

// Native function 0x0046D00B. Bind global receiver 0x004B68E4 at
// WM_INITDIALOG and forward through 0x004680E7.
std::uint32_t __stdcall list_control_window_run_slot_4(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept;

}  // namespace caocao::native
