#include <caocao/native/dialog_purchase_message.hpp>

#include <caocao/native/dialog_format_render.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::size_t kDialogModeOffset = 0x3cU;
constexpr std::size_t kQuantityOffset = 0x40U;
constexpr std::size_t kEntryIndexOffset = 0x44U;
constexpr std::size_t kMarketEntrySize = 0x19U;
constexpr std::size_t kMarketEntryCount = 0x100U;
constexpr std::uintptr_t kNativeMarketEntries = 0x004A1140U;

constexpr std::array<std::uint8_t, 26> kBuyFormatBytes = {
    0x25, 0x64, 0xb8, 0xf6, 0x25, 0x73, 0xd0, 0xe8, 0xd2, 0xaa, 0x25,
    0x64, 0xa1, 0xa3, 0x0a, 0xd2, 0xaa, 0xc2, 0xf2, 0xbd, 0xf8, 0xc2,
    0xf0, 0xa3, 0xbf, 0x00};
constexpr std::array<std::uint8_t, 26> kSellFormatBytes = {
    0x25, 0x64, 0xb8, 0xf6, 0x25, 0x73, 0xbf, 0xc9, 0xc2, 0xf4, 0x25,
    0x64, 0xa1, 0xa3, 0x0a, 0xd2, 0xaa, 0xc2, 0xf4, 0xb5, 0xf4, 0xc2,
    0xf0, 0xa3, 0xbf, 0x00};

std::array<std::uint8_t, kMarketEntrySize * kMarketEntryCount>
    market_entries{};

std::uint8_t* __cdecl lookup_market_entry(std::uint32_t index) noexcept {
  return dialog_market_entry_table() + index * kMarketEntrySize;
}

std::uint32_t __cdecl condition_value(
    const std::uint8_t* entry, std::uint32_t modifier) noexcept {
  return unit_condition_value(entry, modifier);
}

std::uint32_t __cdecl scaled_byte(const std::uint8_t* entry) noexcept {
  return measure_action_cost(entry);
}

std::uintptr_t __fastcall entry_identity(const std::uint8_t* entry) noexcept {
  return pointer_self(entry);
}

void __fastcall format_purchase_message(
    void* receiver, void* unused_edx, const char* format,
    std::uint32_t quantity, std::uint32_t entry_address,
    std::uint32_t amount) noexcept {
  (void)unused_edx;
  format_dialog_fragment(
      receiver, format, quantity, entry_address, amount);
}

constexpr DialogPurchaseMessageDependencies kDefaultDependencies = {
    &lookup_market_entry,
    &condition_value,
    &scaled_byte,
    &entry_identity,
    &format_purchase_message,
};

DialogPurchaseMessageDependencies dependencies = kDefaultDependencies;

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::uint8_t load_u8(const void* object, std::size_t offset) noexcept {
  return *(static_cast<const std::uint8_t*>(object) + offset);
}

}  // namespace

DialogPurchaseMessageDependencies&
dialog_purchase_message_dependencies() noexcept {
  return dependencies;
}

void reset_dialog_purchase_message_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint8_t* dialog_market_entry_table() noexcept {
  if (native_image_is_mapped()) {
    return reinterpret_cast<std::uint8_t*>(kNativeMarketEntries);
  }
  return market_entries.data();
}

void __fastcall render_purchase_message(
    void* receiver, void* unused_edx) noexcept {
  (void)unused_edx;
  auto& hooks = dependencies;
  const auto index = load_u32(receiver, kEntryIndexOffset);
  auto* const entry = hooks.lookup_entry(index);
  const auto quantity = static_cast<std::uint32_t>(
      load_u8(receiver, kQuantityOffset));

  std::uint32_t amount = 0;
  const char* format = nullptr;
  if (load_u32(receiver, kDialogModeOffset) == 0U) {
    amount = hooks.condition_value(entry, 0U);
    format = reinterpret_cast<const char*>(kSellFormatBytes.data());
  } else {
    amount = hooks.scaled_byte(entry);
    format = reinterpret_cast<const char*>(kBuyFormatBytes.data());
  }
  const auto total = quantity * amount;
  const auto entry_address = static_cast<std::uint32_t>(
      hooks.entry_identity(entry));
  hooks.format_message(receiver, nullptr, format, quantity, entry_address,
                       total);
}

}  // namespace caocao::native
