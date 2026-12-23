#pragma once

#include <cstddef>
#include <cstdint>

namespace caocao::native {

// Offset-based accessors reconstructed from Ekd5.exe. The native functions do
// not bounds-check their records; callers must supply a record large enough for
// the documented indexed access. Integer width and byte offsets are observable
// ABI, so they are explicit here instead of being hidden by an inferred class.

std::uint8_t* copy_record_prefix(std::uint8_t* destination,
                                 const std::uint8_t* source) noexcept; // 4065A0
std::uint8_t* decode_binary_record_header(
    std::uint8_t* record, const std::uint8_t* source) noexcept;
std::uint8_t* decode_binary_record_body(
    std::uint8_t* record, const std::uint8_t* source) noexcept;
std::uint8_t* decode_unit_record(
    std::uint8_t* record, std::uint16_t selector, const std::uint8_t* source,
    std::int32_t variant) noexcept;
std::uint8_t* decode_serialized_unit_record(
    std::uint8_t* record, const std::uint8_t* source) noexcept;
std::uint8_t* encode_serialized_unit_record(
    const std::uint8_t* record, std::uint8_t* destination) noexcept;
std::uint8_t* __fastcall parse_record_header(
    void* record, void* unused_edx, const std::uint8_t* source) noexcept;
std::uint8_t __fastcall scaled_state_value(
    void* record, void* unused_edx, std::uint32_t count) noexcept;
std::int32_t __fastcall state_value_minus_18(
    void* record, void* unused_edx) noexcept;
void __fastcall initialize_action_record(void* record) noexcept;
std::uint32_t unit_condition_value(
    const std::uint8_t* entry, std::uint32_t modifier) noexcept;
std::uint8_t unit_action_icon_main(
    std::uint8_t* record, const std::uint8_t* entry_table,
    std::uint32_t index) noexcept;
std::uint8_t adjust_record_key_or_condition(
    std::uint8_t* record, const std::uint8_t* entry_table,
    std::uint32_t value) noexcept;
void decrement_record_key_binding(
    std::uint8_t* record, std::uint32_t value) noexcept;
void set_record_key_binding(
    std::uint8_t* record, std::uint32_t value, std::uint32_t binding) noexcept;
std::uint8_t record_key_binding(
    const std::uint8_t* record, std::uint32_t value) noexcept;
bool record_key_binding_is_below_63(
    const std::uint8_t* record, std::uint32_t value) noexcept;
std::uint8_t record_byte_2c(const std::uint8_t* record) noexcept;      // 4065D0
std::uint8_t record_byte_2b(const std::uint8_t* record) noexcept;      // 406610
std::uint16_t record_word_3d06(const std::uint8_t* record) noexcept;   // 406630
std::uint8_t record_byte_2d(const std::uint8_t* record) noexcept;      // 406650
std::uint8_t record_triple_2e(const std::uint8_t* record,
                              std::uint32_t index) noexcept;           // 4065F0
void set_record_byte_0f(std::uint8_t* record, std::uint32_t value) noexcept;
void clear_record_bits_0d(std::uint8_t* record,
                          std::uint32_t mask) noexcept;                // 406690
void set_record_bits_1e(std::uint8_t* record,
                        std::uint32_t mask) noexcept;                  // 4066C0
std::uint8_t test_record_bits_1e(const std::uint8_t* record,
                                 std::uint32_t mask) noexcept;         // 4066E0
bool record_byte_04_is_below_23(const std::uint8_t* record) noexcept;  // 406710
void increment_record_byte_05_mod8(std::uint8_t* record) noexcept;     // 406730
std::uint32_t clear_record_selector_bits(std::uint32_t value) noexcept;

std::uint16_t record_word_mask_0fff(const std::uint8_t* record) noexcept;
std::uint8_t record_byte_14(const std::uint8_t* record) noexcept;
std::uint8_t record_byte_11(const std::uint8_t* record) noexcept;
std::uint8_t record_byte_06(const std::uint8_t* record) noexcept;
std::uint8_t record_indexed_byte_11(const std::uint8_t* record,
                                    std::int32_t index) noexcept;
std::uint8_t record_indexed_byte_02(const std::uint8_t* record,
                                    std::int32_t index) noexcept;
std::uint8_t record_indexed_byte_09(const std::uint8_t* record,
                                    std::int32_t index) noexcept;
std::uint8_t record_triple_2f(const std::uint8_t* record,
                              std::uint32_t index) noexcept;
std::uint8_t record_byte_18(const std::uint8_t* record) noexcept;
void set_record_triple_2f(std::uint8_t* record, std::uint32_t index,
                          std::uint32_t value) noexcept;
void set_record_triple_30(std::uint8_t* record, std::uint32_t index,
                          std::uint32_t value) noexcept;
std::uint8_t record_triple_30(const std::uint8_t* record,
                              std::uint32_t index) noexcept;

std::uint32_t configuration_constant_zero() noexcept;                  // 418C20
std::uint8_t configuration_byte_12(const std::uint8_t* record) noexcept;
void set_configuration_byte_02(std::uint8_t* record,
                               std::uint32_t value) noexcept;          // 418C50
void set_configuration_byte_06(std::uint8_t* record,
                               std::uint32_t value) noexcept;          // 418C70
std::uint8_t configuration_byte_0c(const std::uint8_t* record) noexcept;
void set_configuration_word_20(std::uint8_t* record,
                               std::uint32_t value) noexcept;          // 418CB0
std::uint8_t* set_configuration_pair(std::uint8_t* record,
                                     std::uint32_t first,
                                     std::uint32_t second) noexcept;
void set_configuration_byte_12(std::uint8_t* record,
                               std::uint32_t value) noexcept;          // 418D00
void set_configuration_byte_04(std::uint8_t* record,
                               std::uint32_t value) noexcept;          // 418D20
void set_configuration_byte_11(std::uint8_t* record,
                               std::uint32_t value) noexcept;          // 418D40
void set_configuration_byte_07(std::uint8_t* record,
                               std::uint32_t value) noexcept;          // 418D60
std::uint8_t configuration_byte_2a(const std::uint8_t* record) noexcept;
bool action_record_configuration_is_clear(
    std::uint32_t index) noexcept;
std::uint32_t evaluate_action_condition_value(
    const void* owner, std::uint8_t condition_index) noexcept;
void clear_configuration_bits_1e(std::uint8_t* record,
                                 std::uint32_t mask) noexcept;         // 418DA0
std::uint8_t* configuration_nested_record(std::uint8_t* record,
                                          std::uint32_t index) noexcept; // 418DD0
void set_configuration_byte_3d0e(std::uint8_t* record,
                                 std::uint32_t value) noexcept;        // 418DF0

using CampaignConfigurationSelectEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t selector) noexcept;
using CampaignConfigurationByteStoreEntry = void(__cdecl*)(
    std::uint32_t address, std::uint32_t value) noexcept;
using CampaignConfigurationWordStoreEntry = void(__cdecl*)(
    std::uint32_t address, std::uint32_t value) noexcept;
using CampaignConfigurationRecordStoreEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t value) noexcept;

struct CampaignConfigurationDependencies {
  CampaignConfigurationSelectEntry select_packed_value;
  CampaignConfigurationByteStoreEntry store_global_byte;
  CampaignConfigurationWordStoreEntry store_global_word;
  CampaignConfigurationRecordStoreEntry store_configuration_byte;
};

CampaignConfigurationDependencies&
campaign_configuration_dependencies() noexcept;
void reset_campaign_configuration_dependencies() noexcept;

// Parse the ten campaign fields in native order. Any ordinary selector whose
// low word is 0x8000, or selector four returning its full 0x80000000 sentinel,
// returns five without changing global state. Successful parsing publishes the
// presence/value words, configuration byte, wrapped progression byte and the
// two optional support flags, then returns one.
std::uint32_t __cdecl apply_campaign_configuration(
    void* packed_command) noexcept;
std::uint32_t __cdecl apply_campaign_configuration_with_hooks(
    void* packed_command,
    const CampaignConfigurationDependencies& hooks) noexcept;

}  // namespace caocao::native
