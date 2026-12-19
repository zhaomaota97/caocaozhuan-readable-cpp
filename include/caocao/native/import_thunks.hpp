#pragma once

#include <cstdint>

namespace caocao::native {

using DdeClientTransactionEntry = std::uintptr_t (__stdcall*)(
    void* data, std::uint32_t data_size, void* conversation,
    void* item, std::uint32_t format, std::uint32_t transaction_type,
    std::uint32_t timeout, std::uint32_t* result) noexcept;

using RtlUnwindEntry = void (__stdcall*)(
    void* target_frame, void* target_ip, void* exception_record,
    void* return_value) noexcept;

void set_dde_client_transaction_entry(DdeClientTransactionEntry entry) noexcept;
DdeClientTransactionEntry dde_client_transaction_entry() noexcept;
void set_rtl_unwind_entry(RtlUnwindEntry entry) noexcept;
RtlUnwindEntry rtl_unwind_entry() noexcept;

std::uintptr_t dde_client_transaction_47c74e(
    void* data, std::uint32_t data_size, void* conversation,
    void* item, std::uint32_t format, std::uint32_t transaction_type,
    std::uint32_t timeout, std::uint32_t* result) noexcept;
void rtl_unwind_484ed0(
    void* target_frame, void* target_ip, void* exception_record,
    void* return_value) noexcept;

}  // namespace caocao::native
