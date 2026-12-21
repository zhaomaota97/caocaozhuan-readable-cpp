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
  void* receiver_4b68d8;
  void* receiver_4b68dc;
  void* receiver_4b68e0;
  void* receiver_4b68e4;
};

struct ListControlProcedureDependencies {
  ListControlTableByteEntry table_byte_443070;
  ListControlTableByteEntry table_value_443090;
  ListControlVtable54Entry query_vtable_54;
  ListControlFormatNumberEntry format_number;
  ListControlFormatLiteralEntry format_literal;
  ListControlStoreEntry store_45f650;
  ListControlStoreEntry store_472a30;
  ListControlProcedureDispatchEntry dispatch_46aa02;
  ListControlProcedureDispatchEntry dispatch_46b7ce;
  ListControlProcedureDispatchEntry dispatch_46c065;
  ListControlProcedureDispatchEntry dispatch_4680e7;
};

ListControlProcedureState& list_control_procedure_state() noexcept;
ListControlProcedureDependencies&
list_control_procedure_dependencies() noexcept;
void reset_list_control_procedure_state() noexcept;
void reset_list_control_procedure_dependencies() noexcept;

// Native function 0x0046CC12. Read one action-row byte and, unless it is
// 0xFF, read and return the corresponding row-prefix byte from 0x00443090.
std::uint32_t __fastcall list_control_table_value_46cc12(
    void* unused_receiver, void* unused_edx, std::uint32_t row,
    std::uint32_t column) noexcept;

// Native function 0x0046CD90. Query virtual slot +0x54 with both low-byte
// arguments, format the integer result (or "--" for 0xFF), then map the exact
// full result to one of the native position constants.
std::uint32_t __fastcall format_list_control_value_46cd90(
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
std::uint32_t __stdcall list_control_window_46ce1c(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept;

// Native function 0x0046CEA9. Bind global receiver 0x004B68DC at
// WM_INITDIALOG and forward through 0x0046B7CE.
std::uint32_t __stdcall list_control_window_46cea9(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept;

// Native function 0x0046CF36. Bind global receiver 0x004B68E0 at
// WM_INITDIALOG and forward through 0x0046C065.
std::uint32_t __stdcall list_control_window_46cf36(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept;

// Native function 0x0046D00B. Bind global receiver 0x004B68E4 at
// WM_INITDIALOG and forward through 0x004680E7.
std::uint32_t __stdcall list_control_window_46d00b(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept;

}  // namespace caocao::native
