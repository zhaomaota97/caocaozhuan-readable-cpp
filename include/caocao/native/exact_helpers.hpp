#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {

std::uint32_t ascii_digit_40fac0(std::uint32_t value) noexcept;
std::uint8_t uppercase_ascii_40fb00(std::uint32_t value) noexcept;
std::uint32_t record_table_entry_40be60(std::uint32_t index) noexcept;
std::uint32_t small_record_table_entry_40be92(std::uint32_t index) noexcept;
std::uint32_t pack_low_two_bits_449b7b(std::uint32_t value) noexcept;
void fill_byte_426a3c(std::uint8_t* output, std::uint32_t count,
                      std::uint32_t value) noexcept;
void fill_word_426a71(std::uint16_t* output, std::uint32_t count,
                      std::uint32_t value) noexcept;
void fill_u32_47fd13(std::uint8_t* output, std::uint32_t count,
                     std::uint32_t value) noexcept;
std::int32_t compare_zero_strings_47fcc3(const std::uint8_t* left,
                                         const std::uint8_t* right) noexcept;
std::uint8_t first_range_is_enabled_420ab6(std::uint32_t value) noexcept;
std::uint8_t second_range_is_enabled_420b42(std::uint32_t value) noexcept;
std::uint8_t third_range_is_enabled_449bac(std::uint32_t value) noexcept;
std::uint16_t round_word_down_to_multiple_4269f6(
    std::uint32_t multiple, std::uint32_t value) noexcept;
std::uint16_t ceil_unsigned_word_div_eight_427837(
    std::uint32_t value) noexcept;
std::uint32_t byte_in_12_16_435182(std::uint32_t value) noexcept;
std::uint8_t byte_above_26_outside_40_43_439576(
    std::uint32_t value) noexcept;
std::uint32_t equal_first_two_bytes_43b420(
    const std::uint8_t* left, const std::uint8_t* right) noexcept;
std::uint32_t mapped_value_43d0b1(std::uint32_t value) noexcept;
std::uint32_t adjusted_value_43f54c(std::uint32_t value,
                                    std::uint32_t class_code) noexcept;
std::uint8_t priority_kind_449ae8(std::uint32_t value) noexcept;
std::uint32_t kind_flag_449b27(std::uint32_t value) noexcept;
std::uint32_t command_is_five_or_six_455c3a(
    std::uint32_t value) noexcept;
std::uint8_t lookup_input_byte_427f04(const std::uint8_t* input,
                                      std::uint16_t* output) noexcept;
std::uintptr_t advance_by_lookup_byte_427f2e(
    const std::uint8_t* input) noexcept;
std::uint16_t quotient_or_remainder_word_427f54(
    std::uint32_t value, std::uint32_t use_remainder) noexcept;
void initialize_six_fields_42f840(
    void* object, std::uint32_t first, std::uint32_t second,
    std::uint32_t third, std::uint32_t fourth,
    std::uint32_t fifth) noexcept;
void* initialize_six_fields_42f810(
    void* object, std::uint32_t first, std::uint32_t second,
    std::uint32_t third, std::uint32_t fourth,
    std::uint32_t fifth) noexcept;
void* initialize_identity_object_4430b0(void* object) noexcept;
void initialize_unit_record_42613(void* object, std::uint8_t value) noexcept;
std::uint32_t classify_packed_identity_4174a2(void* object) noexcept;
std::uint32_t threshold_from_remainder_468c7d(
    std::uint32_t value, std::uint32_t threshold) noexcept;
void reverse_copy_u16_41edf7(
    const std::uint8_t* source, std::uint8_t* output,
    std::uint32_t count) noexcept;
std::uint32_t bounded_string_length_4848c0(
    const char* text, std::uint32_t capacity) noexcept;
std::uint8_t* copy_c_string_481190(
    std::uint8_t* destination, const std::uint8_t* source) noexcept;
std::uint32_t parse_digits_advancing_40ea71(
    const std::uint8_t** cursor) noexcept;
std::uint32_t map_code_page_to_windows_codepage_483730(
    std::uint32_t code_page) noexcept;
std::uintptr_t indexed_member_address_4826f0(
    std::uintptr_t base, const std::uint8_t* parameters) noexcept;
std::uint32_t parse_integer_47fb4c(const char* text) noexcept;
void unpack_nibbles_47f905(
    std::uint32_t width, std::uint32_t rows,
    const std::uint8_t* source, std::uint8_t* output) noexcept;
void expand_bits_47e621(
    std::uint32_t width, std::uint32_t rows,
    const std::uint8_t* source, std::uint8_t* output,
    std::uint32_t foreground, std::uint32_t background) noexcept;

std::uint32_t byte_table_426871(std::uint32_t encoded_index) noexcept;
std::uint8_t byte_table_byte_426871(
    std::uint32_t encoded_index, std::size_t offset) noexcept;
void set_differential_byte_table_byte(
    std::uint32_t encoded_index, std::size_t offset,
    std::uint8_t value) noexcept;
std::uint32_t record_index_42689a(std::uint32_t record_address) noexcept;
std::uint32_t high_nibble_4268aa(std::uint32_t encoded_value) noexcept;
std::uint32_t low_twelve_bits_4268bc(std::uint32_t encoded_value) noexcept;
std::uint32_t record_address_426aa8(std::uint32_t encoded_index) noexcept;
std::uint32_t classify_byte_406906(std::uint32_t value) noexcept;
std::uint16_t constant_u16_4284bc() noexcept;
std::uint8_t first_byte_40b8b0(const std::uint8_t* object) noexcept;
std::uint32_t constant_pointer_40e230(const void* object) noexcept;
std::uint32_t constant_pointer_40e2b0(const void* object) noexcept;
std::uint32_t constant_pointer_40e450(const void* object) noexcept;
std::uint16_t constant_u16_42a4e7(const void* object) noexcept;

std::uint32_t field_u32_410950(const void* object) noexcept;
std::uint32_t field_u32_410970(const void* object) noexcept;
std::uint32_t field_u32_410990(const void* object) noexcept;
std::uint32_t field_u32_41a170(const void* object) noexcept;
std::uint8_t field_u8_41c2b0(const void* object) noexcept;
std::uint8_t field_u8_41c2d0(const void* object) noexcept;
std::uint8_t field_u8_41c310(const void* object) noexcept;
std::uint8_t field_u8_41c330(const void* object) noexcept;
std::uint8_t field_u8_41dd70(const void* object) noexcept;
std::uint8_t field_u8_41ddb0(const void* object) noexcept;
std::uint8_t field_u8_41ddf0(const void* object) noexcept;
std::uint8_t field_u8_41df90(const void* object) noexcept;
std::uint8_t field_u8_41dfb0(const void* object) noexcept;
std::uint8_t field_u8_41dfd0(const void* object) noexcept;
std::uint8_t field_u8_41dff0(const void* object) noexcept;
std::uint8_t field_u8_41e010(const void* object) noexcept;
std::uint8_t field_u8_41e030(const void* object) noexcept;
std::uint8_t field_u8_425ab0(const void* object) noexcept;
std::uint8_t field_u8_425ad0(const void* object) noexcept;
std::uint8_t field_u8_425b30(const void* object) noexcept;
std::uint8_t field_u8_425b50(const void* object) noexcept;
std::uint32_t field_u32_425c26(const void* object) noexcept;
std::uint32_t field_u32_425c37(const void* object) noexcept;
std::uint32_t field_u32_4262d2(const void* object) noexcept;
std::uint8_t field_u8_42a950(const void* object) noexcept;
std::uint16_t field_u16_42a990(const void* object) noexcept;
std::uint8_t field_u8_4327a0(const void* object) noexcept;
std::uint8_t field_u8_4327c0(const void* object) noexcept;
std::uint8_t field_u8_43e320(const void* object) noexcept;
std::uint32_t field_u32_44f7b0(const void* object) noexcept;
std::uint8_t field_u8_44f9a0(const void* object) noexcept;
std::uint8_t field_u8_44f9c0(const void* object) noexcept;
std::uint32_t field_u32_451a4f(const void* object) noexcept;
std::uint32_t field_u32_451a60(const void* object) noexcept;
std::uint8_t field_u8_40dfd0(const void* object) noexcept;
std::uint32_t read_available_action_value(const void* object) noexcept;
std::uint32_t field_u32_40fe0e(const void* object) noexcept;
std::uint8_t field_u8_418e10(const void* object) noexcept;
std::uint32_t field_u32_419320(const void* object) noexcept;
std::uint32_t field_u32_455d83(const void* object) noexcept;
std::uint32_t field_u32_45f670(const void* object) noexcept;

void store_u32_455d93(void* object, std::uint32_t value) noexcept;
void store_u32_455db9(void* object, std::uint32_t value) noexcept;
void store_u32_455de0(void* object, std::uint32_t value) noexcept;
void store_u32_455e07(void* object, std::uint32_t value) noexcept;
void store_u32_455e2e(void* object, std::uint32_t value) noexcept;
void store_u32_455e55(void* object, std::uint32_t value) noexcept;
void store_u32_455e7c(void* object, std::uint32_t value) noexcept;
void store_u32_455ea3(void* object, std::uint32_t value) noexcept;
void store_u32_455eca(void* object, std::uint32_t value) noexcept;
void store_u32_455ef1(void* object, std::uint32_t value) noexcept;
void store_u32_455f18(void* object, std::uint32_t value) noexcept;
void store_u32_455f3f(void* object, std::uint32_t value) noexcept;
void store_u32_455f66(void* object, std::uint32_t value) noexcept;
void store_u32_455f8d(void* object, std::uint32_t value) noexcept;
void store_u32_455fb4(void* object, std::uint32_t value) noexcept;

void store_u8_41c2f0(void* object, std::uint32_t value) noexcept;
void store_u8_41dd90(void* object, std::uint32_t value) noexcept;
void store_u8_41ddd0(void* object, std::uint32_t value) noexcept;
void store_u8_41de10(void* object, std::uint32_t value) noexcept;
void store_u8_41de50(void* object, std::uint32_t value) noexcept;
void store_u8_41de90(void* object, std::uint32_t value) noexcept;
void store_u8_41ded0(void* object, std::uint32_t value) noexcept;
void store_u8_41df10(void* object, std::uint32_t value) noexcept;
void store_u8_41df50(void* object, std::uint32_t value) noexcept;

std::uint16_t field_u16_42af70(const void* object) noexcept;
std::uint16_t field_u16_42afb0(const void* object) noexcept;
std::uint16_t field_u16_42afd0(const void* object) noexcept;
std::uint16_t field_u16_42aff0(const void* object) noexcept;
void store_u16_42af90(void* object, std::uint32_t value) noexcept;
std::uintptr_t pointer_offset_41c370(const void* object) noexcept;
void store_u8_zero_42c430(void* object) noexcept;

std::uint32_t constant_pointer_44f8f0(const void* object) noexcept;
std::uint32_t constant_pointer_472860(const void* object) noexcept;
std::uint32_t constant_pointer_472870(const void* object) noexcept;
std::uint32_t constant_pointer_47b340(const void* object) noexcept;
std::uint32_t constant_pointer_47b400(const void* object) noexcept;

std::uintptr_t pointer_offset_403360(const void* object) noexcept;
std::uintptr_t pointer_offset_41ef20(const void* object) noexcept;
std::uintptr_t pointer_offset_451a71(const void* object) noexcept;
std::uintptr_t pointer_offset_451a82(const void* object) noexcept;

std::uint32_t field_u32_455da8(const void* object) noexcept;
std::uint32_t field_u32_455dcf(const void* object) noexcept;
std::uint32_t field_u32_455df6(const void* object) noexcept;
std::uint32_t field_u32_455e1d(const void* object) noexcept;
std::uint32_t field_u32_455e44(const void* object) noexcept;
std::uint32_t field_u32_455e6b(const void* object) noexcept;
std::uint32_t field_u32_455e92(const void* object) noexcept;
std::uint32_t field_u32_455eb9(const void* object) noexcept;
std::uint32_t field_u32_455ee0(const void* object) noexcept;
std::uint32_t field_u32_455f07(const void* object) noexcept;
std::uint32_t field_u32_455f2e(const void* object) noexcept;
std::uint32_t field_u32_455f55(const void* object) noexcept;
std::uint32_t field_u32_455f7c(const void* object) noexcept;
std::uint32_t field_u32_455fa3(const void* object) noexcept;
std::uint32_t field_u32_451a93(const void* object) noexcept;
std::uint32_t field_u32_451aa4(const void* object) noexcept;
std::uint32_t field_u32_451c19(const void* object) noexcept;
std::uint32_t field_u32_453e97(const void* object) noexcept;
std::uint8_t field_u8_45f7b0(const void* object) noexcept;
std::uint32_t field_u32_472840(const void* object) noexcept;
std::uint8_t field_u8_472c70(const void* object) noexcept;
std::uint32_t field_u32_472c90(const void* object) noexcept;
std::uint32_t read_object_controller_field(const void* object) noexcept;
std::uint32_t field_u32_473140(const void* object) noexcept;
std::uint32_t field_u32_47c534(const void* object) noexcept;
std::uint32_t field_u32_47c545(const void* object) noexcept;
std::uint32_t field_u32_47c556(const void* object) noexcept;
std::uint16_t field_u16_418e50(const void* object) noexcept;
std::uint16_t field_u16_418e70(const void* object) noexcept;
std::uint16_t field_u16_42aa00(const void* object) noexcept;
std::uint16_t field_u16_42aa20(const void* object) noexcept;
std::uint16_t field_u16_42ac90(const void* object) noexcept;
std::uint16_t field_u16_42acf0(const void* object) noexcept;
std::uint16_t field_u16_42ad10(const void* object) noexcept;
std::uint16_t field_u16_42ad70(const void* object) noexcept;
std::uint16_t field_u16_42add0(const void* object) noexcept;
std::uint16_t field_u16_42adf0(const void* object) noexcept;

void* initialize_u32_pair_47fa78(void* object, std::uint32_t value) noexcept;
std::uint32_t block_slice_offset_47f9e2(
    void* object, std::uint32_t span, std::uint32_t first_index,
    std::uint32_t count) noexcept;
std::uint32_t container_extent_pointer_47fa40(
    void* object, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept;
std::uint32_t container_initial_probe_40e090(void* object) noexcept;
std::uintptr_t pointer_self_45f710(const void* object) noexcept;
std::uintptr_t pointer_offset_42aad0(const void* object) noexcept;
std::uint32_t constant_4112df() noexcept;

}  // namespace caocao::native
