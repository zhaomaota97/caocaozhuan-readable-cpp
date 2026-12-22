#pragma once

#include <cstdint>

namespace caocao::native {

void* clear_first_u32_403320(void* object) noexcept;
void* clear_first_u32_40b8c0(void* object) noexcept;
std::uint32_t nested_word_value(const void* object) noexcept;
std::uint32_t nested_word_is_positive(const void* object) noexcept;
std::uint32_t nested_signed_absolute(const void* object) noexcept;
std::uint32_t field_reaches_two_thirds(const void* object) noexcept;
std::uint8_t direction_table_entry(const void* object) noexcept;
std::uint8_t direction_choice(const void* object,
                                     std::uint32_t requested) noexcept;
std::uint8_t* copy_two_bytes_to_object(
    void* object, std::uint8_t* source) noexcept;
std::uint8_t* copy_two_object_bytes(
    void* object, std::uint8_t* output) noexcept;
std::uint32_t nested_indexed_u32(const void* object) noexcept;
std::uint32_t nested_word_count(const void* object) noexcept;
std::uint8_t increment_state_and_consume_byte(void* object) noexcept;
std::uint32_t increment_and_read(void* object,
                                        std::uint32_t amount) noexcept;
void configure_4262a2(void* object, std::uint32_t first,
                      std::uint32_t second) noexcept;
std::uint32_t nested_record_offset(const void* object) noexcept;
std::uint32_t progress_position(const void* object) noexcept;
void saturate_field(void* object) noexcept;
void* initialize_vtable_40e3a0(void* object) noexcept;
std::uint8_t* copy_two_blocks(void* object,
                                     const std::uint8_t* source) noexcept;
const std::uint8_t* scan_zero_and_advance(void* object) noexcept;
std::uint8_t nested_state_class(const void* object) noexcept;
std::uint8_t nested_state_band(const void* object) noexcept;
std::uint32_t selection_state_allowed(
    const void* object, std::uint32_t index) noexcept;
bool nested_state_band_is_not_three(const void* object) noexcept;
bool nested_state_band_is_below_two(const void* object) noexcept;
bool nested_early_state_flag(const void* object) noexcept;
void* initialize_zero_state(void* object) noexcept;
std::uint32_t indexed_positive_or_tail(
    const void* object, std::uint32_t index) noexcept;
void set_word_bits_zero(void* object, std::uint32_t value,
                               std::uint32_t mask) noexcept;
void set_word_bits_28(void* object, std::uint32_t value,
                             std::uint32_t mask) noexcept;
void set_byte_bits(void* object, std::uint32_t bits) noexcept;
std::uint32_t word_bit_and_value(
    const void* object, std::uint32_t value) noexcept;
std::uint32_t first_u32_equals_one(const void* object) noexcept;
std::uint32_t selector_value_40b0e8(const void* object) noexcept;
std::uint8_t keyboard_byte(std::uint32_t value) noexcept;
void store_clamped_u32(void* object, std::uint32_t value) noexcept;
void add_to_clamped_value(void* object, std::uint32_t value) noexcept;
void subtract_from_clamped_value(void* object,
                                        std::uint32_t value) noexcept;
std::uint8_t find_packed_triplet(
    const void* object, std::uint32_t packed) noexcept;
std::uint32_t triplet_table_has_free_entry(
    const void* object) noexcept;
void enable_global_triplet_bits(
    const void* object, std::uint32_t mask) noexcept;
void disable_global_triplet_bits(
    const void* object, std::uint32_t mask) noexcept;
void add_to_u32_pair(void* object, std::uint32_t value) noexcept;
std::uint32_t object_bit_is_clear(const void* object,
                                        std::uint32_t bit) noexcept;
void clear_object_bit(void* object, std::uint32_t bit) noexcept;
void set_object_bit(void* object, std::uint32_t bit) noexcept;
std::uint32_t editable_key(std::uint32_t value) noexcept;
std::uint32_t selection_key(std::uint32_t value) noexcept;
std::uint32_t byte_mask_is_set_425af0(const void* object,
                                     std::uint32_t mask) noexcept;
std::uint32_t byte_equals_16(std::uint32_t value) noexcept;
std::uint32_t byte_in_27_2b(std::uint32_t value) noexcept;
std::uint32_t byte_in_2c_2d(std::uint32_t value) noexcept;
void decrement_positive_u32(void* object) noexcept;
void decrement_nonzero_u8(void* object) noexcept;
std::uint32_t round_up_multiple(std::uint32_t divisor,
                                      std::uint32_t value) noexcept;
std::uint8_t byte_if_at_most_three(const void* object) noexcept;
std::uint8_t range_class_2_or_3(std::uint32_t value) noexcept;
void* initialize_three_fields(void* object) noexcept;
void* initialize_u32_pair_40b73e(void* object, std::uint32_t first,
                                 std::uint32_t second) noexcept;

void store_u8_40be00(void* object, std::uint32_t value) noexcept;
void store_u8_40be20(void* object, std::uint32_t value) noexcept;
std::uint32_t field_u32_40be40(const void* object) noexcept;

std::uint16_t field_u16_40d261(const void* object) noexcept;
void store_u16_40d277(void* object, std::uint32_t value) noexcept;
std::uint32_t unsigned_byte_half(const void* object) noexcept;
std::uint32_t __fastcall word_mask_nonzero(
    const void* object, void* unused_edx, std::uint32_t mask) noexcept;
void store_u8_40dfb0(void* object, std::uint32_t value) noexcept;
void store_u8_40dff0(void* object, std::uint32_t value) noexcept;
void store_u8_40e010(void* object, std::uint32_t value) noexcept;
void store_u16_40e180(void* object, std::uint32_t value) noexcept;

void store_indexed_u32_4184d1(void* object, std::uint32_t index,
                              std::uint32_t value) noexcept;
void store_u32_4184eb(void* object, std::uint32_t value) noexcept;
std::uint32_t field_u32_418504(const void* object) noexcept;
void store_u32_418518(void* object, std::uint32_t value) noexcept;
std::uint32_t field_u32_418531(const void* object) noexcept;
void* clear_u32_pair(void* object) noexcept;
std::uint32_t initialize_fields_41023c(void* object) noexcept;
void* initialize_fields_410910(void* object) noexcept;

std::uint16_t field_u16_42a910(const void* object) noexcept;
std::uint32_t high_nibble_42a930(const void* object) noexcept;
void store_u16_42aa40(void* object, std::uint32_t value) noexcept;
void store_u16_42ac50(void* object, std::uint32_t value) noexcept;
void store_u16_42ad90(void* object, std::uint32_t value) noexcept;
void store_u16_42adb0(void* object, std::uint32_t value) noexcept;
void store_u8_42c410(void* object, std::uint32_t value) noexcept;
void store_u8_443140(void* object, std::uint32_t value) noexcept;

void store_u32_44f960(void* object, std::uint32_t value) noexcept;
void store_u32_453e81(void* object, std::uint32_t value) noexcept;
void store_u8_45ba9e(void* object, std::uint32_t value) noexcept;
std::uintptr_t pointer_offset_461c70(const void* object) noexcept;
std::uintptr_t pointer_offset_461c90(const void* object) noexcept;

void store_u32_46367b(void* object, std::uint32_t value) noexcept;
void store_u32_472880(void* object, std::uint32_t value) noexcept;
void store_u32_4728a0(void* object, std::uint32_t value) noexcept;
void store_u32_472a30(void* object, std::uint32_t value) noexcept;
std::uint32_t nonnegative_472dc0(std::uint32_t value) noexcept;
void store_u32_472fd0(void* object, std::uint32_t value) noexcept;
void store_u32_4730f0(void* object, std::uint32_t value) noexcept;
void* initialize_eight_records(void* object) noexcept;
void* initialize_u32_pair_474ac0(void* object) noexcept;
void store_u32_47c567(void* object, std::uint32_t value) noexcept;
void store_u32_47c57d(void* object, std::uint32_t value) noexcept;
void store_u32_47c593(void* object, std::uint32_t value) noexcept;
void* clear_u32_5(void* object) noexcept;

void store_u32_4350f0(void* object, std::uint32_t value) noexcept;
void store_u32_435110(void* object, std::uint32_t value) noexcept;
void store_u32_435130(void* object, std::uint32_t value) noexcept;
void store_u32_43e440(void* object, std::uint32_t value) noexcept;
void store_u32_43e460(void* object, std::uint32_t value) noexcept;
void store_u32_451c03(void* object, std::uint32_t value) noexcept;
void store_u32_455d6a(void* object, std::uint32_t value) noexcept;

void store_u8_443100(void* object, std::uint32_t value) noexcept;
void store_u8_443120(void* object, std::uint32_t value) noexcept;
void store_u8_443160(void* object, std::uint32_t value) noexcept;
void store_u8_443180(void* object, std::uint32_t value) noexcept;
void store_u8_44f980(void* object, std::uint32_t value) noexcept;
void store_u8_451ea0(void* object, std::uint32_t value) noexcept;
void store_u8_455d54(void* object, std::uint32_t value) noexcept;
void store_u8_45b850(void* object, std::uint32_t value) noexcept;
void store_u8_45b870(void* object, std::uint32_t value) noexcept;
void store_u8_45b890(void* object, std::uint32_t value) noexcept;
void store_u8_45b8b0(void* object, std::uint32_t value) noexcept;
void store_u8_45b8d0(void* object, std::uint32_t value) noexcept;
void store_u8_45b8f0(void* object, std::uint32_t value) noexcept;
std::uint32_t initialize_three_461448(void* object, std::uint32_t first,
                                     std::uint32_t second,
                                     std::uint32_t third) noexcept;
void* initialize_three_4624a4(void* object, std::uint32_t first,
                             std::uint32_t second) noexcept;

void store_u16_42aa60(void* object, std::uint32_t value) noexcept;
void store_u16_42ac10(void* object, std::uint32_t value) noexcept;
void store_u16_42ac30(void* object, std::uint32_t value) noexcept;
void store_u16_42ac70(void* object, std::uint32_t value) noexcept;
void store_u16_42acb0(void* object, std::uint32_t value) noexcept;
void store_u16_42acd0(void* object, std::uint32_t value) noexcept;
void store_u16_42ad30(void* object, std::uint32_t value) noexcept;
void store_u16_42ad50(void* object, std::uint32_t value) noexcept;
void store_u16_42aef0(void* object, std::uint32_t value) noexcept;
void store_u16_42af10(void* object, std::uint32_t value) noexcept;
void store_u16_42af30(void* object, std::uint32_t value) noexcept;
void store_u16_42af50(void* object, std::uint32_t value) noexcept;

std::uint32_t field_u32_44f920(const void* object) noexcept;
std::uint8_t field_u8_451eb9(const void* object) noexcept;

std::uint32_t product_fields(const void* object) noexcept;
std::uint32_t record_divisor(std::uint32_t record_address) noexcept;
std::uint32_t measure_action_cost(const void* object) noexcept;
std::uint8_t byte_from_object_pointer(const void* object,
                                             std::uint32_t index) noexcept;
std::uint8_t* copy_three(const void* object, std::uint8_t* output,
                                std::uint32_t index) noexcept;
void increment_byte(void* object) noexcept;

void* clear_word_42a970(void* object) noexcept;
void* set_word_ffff(void* object) noexcept;
void* initialize_selector_word(void* object) noexcept;
void clear_word_42abf0(void* object) noexcept;
void* clear_byte(void* object) noexcept;

std::uint8_t indexed_byte_443070(const void* object,
                                 std::uint32_t index) noexcept;
std::uint8_t indexed_byte_443090(const void* object,
                                 std::uint32_t index) noexcept;
void clear_u32(void* object) noexcept;
std::uint8_t field_u8_44f900(const void* object) noexcept;
void set_byte_ff_451cd8(void* object) noexcept;
void set_byte_ff_451dab(void* object) noexcept;
void* initialize_u32_pair_ffff(void* object) noexcept;
std::uint16_t* copy_word(const void* object,
                                std::uint16_t* output) noexcept;

std::uint32_t record_stride(std::uint32_t value) noexcept;
void store_u32_45f650(void* object, std::uint32_t value) noexcept;
std::uint8_t indexed_byte_45f790(const void* object,
                                 std::uint32_t index) noexcept;
std::uint32_t indexed_u32(const void* object,
                                 std::uint32_t index) noexcept;
void store_indexed_u32_45f810(void* object, std::uint32_t index,
                              std::uint32_t value) noexcept;
std::uint32_t u32_from_object_pointer(const void* object,
                                             std::uint32_t index) noexcept;

void copy_u32_5_from(void* object,
                            const std::uint32_t* source) noexcept;
void copy_u32_5_to(const void* object,
                          std::uint32_t* output) noexcept;
void store_word_pair_426759(void* object, std::uint32_t first,
                            std::uint32_t second) noexcept;
void store_word_pair_42ae60(void* object, std::uint32_t first,
                            std::uint32_t second) noexcept;
void copy_word_pair_42ae90(const void* object, std::uint16_t* first,
                           std::uint16_t* second) noexcept;
void store_word_pair_42aec0(void* object, std::uint32_t first,
                            std::uint32_t second) noexcept;
void copy_word_pair_42b040(void* object) noexcept;
std::uint32_t indexed_u32_nonzero(const void* object,
                                         std::uint32_t index) noexcept;
std::uint32_t byte_is_zero(const void* object) noexcept;
std::uint32_t byte_nonzero_474330(const void* object) noexcept;
std::uint32_t byte_nonzero_41c390(const void* object) noexcept;
std::uint16_t word_divide_by_8(std::uint32_t value) noexcept;
std::uint32_t unsigned_remainder(std::uint32_t value) noexcept;
std::uint32_t saturating_byte_sum(std::uint32_t first,
                                         std::uint32_t second,
                                         std::uint32_t limit) noexcept;
std::uint32_t extended_ascii_range(std::uint32_t value) noexcept;
std::uint32_t argument_is_zero(std::uint32_t value) noexcept;
std::uint32_t signed_saturating_sum(std::uint32_t first,
                                           std::uint32_t second,
                                           std::uint32_t limit) noexcept;
std::uint32_t unsigned_saturating_subtract(
    std::uint32_t first, std::uint32_t second) noexcept;
std::uint8_t byte_saturating_subtract(
    std::uint32_t first, std::uint32_t second) noexcept;
std::uint32_t first_u32_is_zero(const void* object) noexcept;
std::uint32_t field_u32_equals_1(const void* object) noexcept;
std::uint32_t field_u32_equals_3(const void* object) noexcept;
std::uint32_t field_u32_equals_2(const void* object) noexcept;
std::uint32_t field_u32_equals_4(const void* object) noexcept;
std::uint32_t field_u32_equals_5(const void* object) noexcept;
std::uint32_t field_u32_equals_6(const void* object) noexcept;
void store_byte_if_at_most_seven(void* object,
                                        std::uint32_t value) noexcept;
void copy_u32_pair(void* object) noexcept;
std::uint32_t string_length_47fc5a(const char* text) noexcept;
char* string_copy(char* output, const char* source) noexcept;

std::uint8_t indexed_byte_472bd0(const void* object,
                                 std::uint32_t index) noexcept;
std::uint8_t indexed_byte_472bf0(const void* object,
                                 std::uint32_t index) noexcept;
std::uint8_t indexed_byte_472c10(const void* object,
                                 std::uint32_t index) noexcept;
std::uint8_t indexed_byte_472c30(const void* object,
                                 std::uint32_t index) noexcept;
std::uint8_t indexed_byte_472c50(const void* object,
                                 std::uint32_t index) noexcept;
std::uint32_t all_bits() noexcept;
std::uint8_t count_non_ff_entries(const void* object) noexcept;
std::uint8_t count_matching_entries(
    const void* object, std::uint32_t value) noexcept;

std::uint32_t __fastcall state_allows_action_403262(
    const void* object) noexcept;
void* initialize_render_state(void* object) noexcept;
void* initialize_palette_state(void* object) noexcept;
std::uint32_t class_from_state_4077d0(const void* object) noexcept;
void store_indexed_triplet_407d78(
    void* object, std::uint32_t index, std::uint32_t first,
    std::uint32_t second, std::uint32_t third) noexcept;
void store_indexed_triplet_40d4a7(
    void* object, std::uint32_t index, std::uint32_t first,
    std::uint32_t second, std::uint32_t third) noexcept;
void fill_indexed_triplet_ff(
    void* object, std::uint32_t index) noexcept;
std::uint8_t find_indexed_byte_45d2bd(
    const void* object, std::uint32_t value) noexcept;
std::uint8_t find_indexed_byte_45d305(
    const void* object, std::uint32_t value) noexcept;
void* initialize_window_state(void* object) noexcept;
void initialize_rectangle_42fab0(
    void* object, std::uint32_t first, std::uint32_t second,
    std::uint32_t third, std::uint32_t fourth, std::uint32_t fifth,
    std::uint32_t sixth, std::uint32_t seventh) noexcept;
void* initialize_rectangle_42fa70(
    void* object, std::uint32_t first, std::uint32_t second,
    std::uint32_t third, std::uint32_t fourth, std::uint32_t fifth,
    std::uint32_t sixth, std::uint32_t seventh) noexcept;

void* initialize_seven_dwords(void* object) noexcept;
std::uint8_t find_stride_twelve_entry(
    const void* object, std::uint32_t value) noexcept;
std::uint32_t any_nonzero_byte(const void* object) noexcept;
void clear_list_state(void* object) noexcept;
void clear_six_stride_state(void* object) noexcept;
std::uint32_t selector_byte_or_word(
    const void* object, std::uint32_t selector) noexcept;
std::uint8_t doubled_selector_byte(
    const void* object, std::uint32_t selector,
    std::uint32_t double_value) noexcept;
std::uint8_t query_doubled_selector_0(
    const void* object, std::uint32_t double_value) noexcept;
std::uint8_t query_doubled_selector_1(
    const void* object, std::uint32_t double_value) noexcept;
std::uint8_t query_doubled_selector_2(
    const void* object, std::uint32_t double_value) noexcept;
std::uint8_t query_doubled_selector_4(
    const void* object, std::uint32_t double_value) noexcept;
std::uint8_t query_doubled_selector_3(
    const void* object, std::uint32_t double_value) noexcept;
std::uint8_t* copy_nondigits_407757(void* object) noexcept;
void masked_byte_copy(
    std::uint8_t* output, const std::uint8_t* source,
    std::uint32_t width, std::uint32_t rows,
    std::uint32_t replacement) noexcept;
std::uint32_t clamped_progress_4742c0(
    const void* object, std::uint32_t position) noexcept;
std::uint32_t nested_allocation_size(
    const void* object) noexcept;

std::uint8_t grid_byte_45c614(
    const void* object, std::uint32_t x, std::uint32_t y) noexcept;
void append_decimal(char* text, std::uint32_t value) noexcept;
void transform_palette_bytes(
    std::uint8_t* bytes, std::uint32_t width,
    std::uint32_t rows, std::uint32_t mode) noexcept;
std::uint32_t import_short_fields(
    void* object, const std::int16_t* fields) noexcept;
std::uint32_t export_short_fields(
    const void* object, std::uint16_t* fields) noexcept;
void reverse_rows_41ed5c(
    std::uint8_t* bytes, std::uint32_t width,
    std::uint32_t rows) noexcept;
std::uint8_t find_triplet(
    const void* object, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept;
void* initialize_surface_state(void* object) noexcept;
std::uint8_t* copy_record_prefix_4093ef(
    void* object, const std::uint8_t* source) noexcept;
std::uint8_t grid_byte_45c57a(
    const void* object, std::uint32_t x, std::uint32_t y) noexcept;

void initialize_primary_checkerboard(
    void* object, std::uint32_t value) noexcept;
void initialize_secondary_checkerboard(
    void* object, std::uint32_t value) noexcept;

std::uint16_t classify_direction(
    std::int16_t x1, std::int16_t y1,
    std::int16_t x2, std::int16_t y2) noexcept;
std::uint32_t point_in_tile_rectangle(
    const void* object, std::int32_t x, std::int32_t y) noexcept;
std::uint8_t field_tier(const void* object,
                                std::uint32_t index) noexcept;

}  // namespace caocao::native
