#include <caocao/native/import_thunks.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {

namespace {

std::uintptr_t __stdcall system_dde_client_transaction(
    void* data, std::uint32_t data_size, void* conversation,
    void* item, std::uint32_t format, std::uint32_t transaction_type,
    std::uint32_t timeout, std::uint32_t* result) noexcept {
  const auto entry = reinterpret_cast<DdeClientTransactionEntry>(
      &::DdeClientTransaction);
  return entry(data, data_size, conversation, item, format,
               transaction_type, timeout, result);
}

void __stdcall system_rtl_unwind(
    void* target_frame, void* target_ip, void* exception_record,
    void* return_value) noexcept {
  ::RtlUnwind(target_frame, target_ip,
              static_cast<PEXCEPTION_RECORD>(exception_record), return_value);
}

DdeClientTransactionEntry dde_entry = &system_dde_client_transaction;
RtlUnwindEntry unwind_entry = &system_rtl_unwind;

}  // namespace

void set_dde_client_transaction_entry(
    DdeClientTransactionEntry entry) noexcept {
  dde_entry = entry;
}

DdeClientTransactionEntry dde_client_transaction_entry() noexcept {
  return dde_entry;
}

void set_rtl_unwind_entry(RtlUnwindEntry entry) noexcept {
  unwind_entry = entry;
}

RtlUnwindEntry rtl_unwind_entry() noexcept {
  return unwind_entry;
}

std::uintptr_t dde_client_transaction_47c74e(
    void* data, std::uint32_t data_size, void* conversation,
    void* item, std::uint32_t format, std::uint32_t transaction_type,
    std::uint32_t timeout, std::uint32_t* result) noexcept {
  return dde_entry(data, data_size, conversation, item, format,
                   transaction_type, timeout, result);
}

void rtl_unwind_484ed0(
    void* target_frame, void* target_ip, void* exception_record,
    void* return_value) noexcept {
  unwind_entry(target_frame, target_ip, exception_record, return_value);
}

}  // namespace caocao::native
