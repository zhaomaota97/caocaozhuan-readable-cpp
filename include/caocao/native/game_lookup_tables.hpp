#pragma once

#include <array>
#include <cstdint>

namespace caocao::native {

struct RegisteredLookupRecord {
  std::uint32_t primary;
  std::uint32_t secondary;
  std::uint32_t payload;
};

struct RegisteredLookupSnapshot {
  std::uint32_t count;
  std::array<RegisteredLookupRecord, 10> records;
};

struct GameLookupTableSnapshot {
  std::array<std::uint8_t, 15> state_slots_49efb0;
  std::array<std::uint16_t, 256> font_mask_words_49159a;
  std::array<std::uint32_t, 512> dword_table_4b6cf0;
};

// Native function 0x004269A5. Both operands are truncated to unsigned words;
// x86 IDIV sees those zero-extended words as positive signed integers.
std::uint16_t round_up_word_multiple_4269a5(
    std::uint32_t divisor, std::uint32_t value) noexcept;

// Native function 0x00426EFE. Returns 15 when no byte in the 15-entry state
// table matches the low word of the argument.
std::uint16_t find_state_slot_426efe(std::uint32_t value) noexcept;

// Native function 0x0042702E. Queries the state-table sentinel and returns
// the matching index, or 15 when it is absent.
std::uint16_t query_state_slot_sentinel_42702e() noexcept;
std::uint16_t assign_status_slot_426ff1(std::uint32_t value) noexcept;

// Native function 0x00479694. Searches the fixed 512-entry dword table and
// returns 0xFFFF when the value is absent.
std::uint16_t find_dword_table_index_479694(std::uint32_t value) noexcept;

// Native function 0x004768C0. Clear the 512-entry action table to 0xFFFFFFFF
// (the native memset receives 0xFFFF but consumes only the low byte) and
// collect the ascending indices of the 0xAE action records whose byte 0x2A is
// clear. Return the number of collected records.
std::uint32_t rebuild_action_table_4768c0() noexcept;

// Native function 0x004796DC. Scan exactly 0x73 unit records at 0x004B2C50
// and return the first index whose dword at offset zero through 0x0045F670
// equals the supplied value, or 0xFFFF when no record matches.
std::uint32_t __cdecl find_unit_index_by_field_4796dc(
    std::uint32_t value) noexcept;

// Raw native view of the dword table. 0x00479795 indexes the table with 0xFFFF
// when neither filter finds the selected identity. The x86 address calculation
// is 0x004B6CF0 + 0xFFFF * 4, which is the out-of-image address 0x004F6CEC;
// it is not the table word immediately before 0x004B6CF0.
std::uint32_t action_identity_table_word_at_index(
    std::uint32_t index) noexcept;

// Native function 0x00479954's table mutation: clear all entries, install the
// requested word at index zero, install the 0xFFFF terminator at index one, and
// leave the adjacent pre-table word untouched.
void seed_single_action_identity_table_479954(
    std::uint32_t identity) noexcept;

// Native function 0x0047980D. Rebuild the 512-entry action identity table
// from the fixed 0x73 unit records. A nonzero selector keeps records whose
// byte 0x04 is below 0x23; zero keeps the complementary set. Eligible
// configuration-kind-2 records are inserted by identity as unsigned dwords.
std::uint32_t rebuild_action_identity_table_47980d(
    std::uint32_t selector) noexcept;

// Native function 0x00482F90. The low argument byte indexes both tables. A
// non-zero masked font byte or masked table word makes the predicate true.
bool font_attribute_test_482f90(
    std::uint32_t encoded_index, std::uint32_t mask,
    std::uint32_t required_bits) noexcept;

// Native function 0x00482F70. Tests the low indexed font attribute byte with
// a zero mask word and required mask 0x04.
bool test_low_font_attribute_482f70(std::uint32_t encoded_index) noexcept;

// Native functions 0x00482F20 and 0x00484DE0. Each scans the same fixed
// ten-record table and returns the first record whose selected dword matches.
RegisteredLookupRecord* find_registered_primary_482f20(
    std::uint32_t value) noexcept;
RegisteredLookupRecord* find_registered_secondary_484de0(
    std::uint32_t value) noexcept;
std::uint32_t registered_lookup_module_offset(
    const RegisteredLookupRecord* record) noexcept;

// Native function 0x0040AF14. Returns the native module offset of the selected
// four-byte descriptor; the fallback descriptor is used for indices above 3.
std::uint32_t initialization_block_pointer_offset_40af14(
    std::uint32_t selector) noexcept;

GameLookupTableSnapshot game_lookup_table_snapshot() noexcept;
RegisteredLookupSnapshot registered_lookup_snapshot() noexcept;
void set_differential_game_lookup_value(std::uint32_t address,
                                        std::uint32_t value) noexcept;
void set_differential_registered_lookup_value(std::uint32_t address,
                                              std::uint32_t value) noexcept;

}  // namespace caocao::native
