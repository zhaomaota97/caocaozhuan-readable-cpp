#pragma once

#include <cstdint>

namespace caocao::native {

using DialogMarketLookupEntry = std::uint8_t* (__cdecl*)(
    std::uint32_t index) noexcept;
using DialogMarketConditionEntry = std::uint32_t (__cdecl*)(
    const std::uint8_t* entry, std::uint32_t modifier) noexcept;
using DialogMarketScaledByteEntry = std::uint32_t (__cdecl*)(
    const std::uint8_t* entry) noexcept;
using DialogMarketIdentityEntry = std::uintptr_t (__fastcall*)(
    const std::uint8_t* entry) noexcept;
using DialogMarketFormatEntry = void (__fastcall*)(
    void* receiver, void*, const char* format, std::uint32_t quantity,
    std::uint32_t entry_address, std::uint32_t amount) noexcept;

struct DialogPurchaseMessageDependencies {
  DialogMarketLookupEntry lookup_entry;
  DialogMarketConditionEntry condition_value;
  DialogMarketScaledByteEntry scaled_byte;
  DialogMarketIdentityEntry entry_identity;
  DialogMarketFormatEntry format_message;
};

DialogPurchaseMessageDependencies&
dialog_purchase_message_dependencies() noexcept;
void reset_dialog_purchase_message_dependencies() noexcept;
std::uint8_t* dialog_market_entry_table() noexcept;

// Native function 0x0046DDE0. Select the 0x19-byte entry at fixed table
// 0x004A1140 plus receiver +0x44, derive an amount from either the condition
// value or byte +0x12 times 100, multiply by receiver byte +0x40, and format
// the zero/nonzero-mode purchase message with quantity, entry and amount.
void __fastcall render_purchase_message_46dde0(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
