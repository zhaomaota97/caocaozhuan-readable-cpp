#pragma once

#include <cstdint>

namespace caocao::native {

void* clear_first_u32_default_init_holder(void* object) noexcept;
void* clear_first_u32_default_initialize_receiver_map(void* object) noexcept;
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
void configure_update_game_window_cursor(void* object, std::uint32_t first,
                      std::uint32_t second) noexcept;
std::uint32_t nested_record_offset(const void* object) noexcept;
std::uint32_t progress_position(const void* object) noexcept;
void saturate_field(void* object) noexcept;
void* initialize_vtable_construct_text_layout_pair(void* object) noexcept;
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
std::uint32_t selector_value(const void* object) noexcept;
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
std::uint32_t byte_mask_is_set(const void* object,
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
void* initialize_u32_pair_initialize_window_image_object(void* object, std::uint32_t first,
                                 std::uint32_t second) noexcept;

void store_u8_invoke_slot_7(void* object, std::uint32_t value) noexcept;
void store_u8_default_store_condition_byte_01(void* object, std::uint32_t value) noexcept;
std::uint32_t field_u32_default_surface_field(const void* object) noexcept;

std::uint16_t field_u16_invoke_slot_2(const void* object) noexcept;
void store_u16_invoke(void* object, std::uint32_t value) noexcept;
std::uint32_t unsigned_byte_half(const void* object) noexcept;
std::uint32_t __fastcall word_mask_nonzero(
    const void* object, void* unused_edx, std::uint32_t mask) noexcept;
void store_u8_default_store_state(void* object, std::uint32_t value) noexcept;
void store_u8_invoke_slot_8(void* object, std::uint32_t value) noexcept;
void store_u8_invoke_slot_9(void* object, std::uint32_t value) noexcept;
void store_u16_initialize_status_record_slot_2(void* object, std::uint32_t value) noexcept;

void store_indexed_u32_default_store_indexed_dword(void* object, std::uint32_t index,
                              std::uint32_t value) noexcept;
void store_u32_main_slot_1(void* object, std::uint32_t value) noexcept;
std::uint32_t field_u32_compare_sequence_command_dword(const void* object) noexcept;
void store_u32_store_sequence_command_dword(void* object, std::uint32_t value) noexcept;
std::uint32_t field_u32_main_slot_2(const void* object) noexcept;
void* clear_u32_pair(void* object) noexcept;
std::uint32_t initialize_fields_main(void* object) noexcept;
void* initialize_fields_initialize_control_window(void* object) noexcept;

std::uint16_t field_u16_compare_session_mode0(const void* object) noexcept;
std::uint32_t high_nibble_create_status_record_with_fallback(const void* object) noexcept;
void store_u16_default_store_slot_1(void* object, std::uint32_t value) noexcept;
void store_u16_default_store_slot_2(void* object, std::uint32_t value) noexcept;
void store_u16_default_store_slot_3(void* object, std::uint32_t value) noexcept;
void store_u16_default_store_slot_4(void* object, std::uint32_t value) noexcept;
void store_u8_invoke_slot_10(void* object, std::uint32_t value) noexcept;
void store_u8_default_store_unit_class(void* object, std::uint32_t value) noexcept;

void store_u32_default_store_slot_1(void* object, std::uint32_t value) noexcept;
void store_u32_default_store_state(void* object, std::uint32_t value) noexcept;
void store_u8_reset_settings_mode_controls(void* object, std::uint32_t value) noexcept;
std::uintptr_t pointer_offset_default_map_dimensions(const void* object) noexcept;
std::uintptr_t pointer_offset_reset_window_object_distance(const void* object) noexcept;

void store_u32_construct_title_window(void* object, std::uint32_t value) noexcept;
void store_u32_invoke_slot_1(void* object, std::uint32_t value) noexcept;
void store_u32_reset_game_status_objects(void* object, std::uint32_t value) noexcept;
void store_u32_default_store_slot_2(void* object, std::uint32_t value) noexcept;
std::uint32_t nonnegative(std::uint32_t value) noexcept;
void store_u32_store(void* object, std::uint32_t value) noexcept;
void store_u32_open_dialog(void* object, std::uint32_t value) noexcept;
void* initialize_eight_records(void* object) noexcept;
void* initialize_u32_pair_main_slot_2(void* object) noexcept;
void store_u32_start_thread_after_exit_slot_1(void* object, std::uint32_t value) noexcept;
void store_u32_invoke_slot_2(void* object, std::uint32_t value) noexcept;
void store_u32_start_thread_after_exit_slot_2(void* object, std::uint32_t value) noexcept;
void* clear_u32_5(void* object) noexcept;

void store_u32_default_store_slot_3(void* object, std::uint32_t value) noexcept;
void store_u32_default_store_dialog_38(void* object, std::uint32_t value) noexcept;
void store_u32_default_store_dialog_40(void* object, std::uint32_t value) noexcept;
void store_u32_invoke_slot_3(void* object, std::uint32_t value) noexcept;
void store_u32_invoke_slot_4(void* object, std::uint32_t value) noexcept;
void store_u32_default_set_map_mode(void* object, std::uint32_t value) noexcept;
void store_u32_main_slot_2(void* object, std::uint32_t value) noexcept;

void store_u8_default_store_record_byte_29(void* object, std::uint32_t value) noexcept;
void store_u8_default_store_record_byte_0c(void* object, std::uint32_t value) noexcept;
void store_u8_invoke_slot_11(void* object, std::uint32_t value) noexcept;
void store_u8_default_store_action(void* object, std::uint32_t value) noexcept;
void store_u8_invoke_slot_12(void* object, std::uint32_t value) noexcept;
void store_u8_main_slot_3(void* object, std::uint32_t value) noexcept;
void store_u8_invoke_slot_13(void* object, std::uint32_t value) noexcept;
void store_u8_apply_action_command_slot_1(void* object, std::uint32_t value) noexcept;
void store_u8_apply_action_command_slot_2(void* object, std::uint32_t value) noexcept;
void store_u8_apply_action_command_slot_3(void* object, std::uint32_t value) noexcept;
void store_u8_apply_action_command_slot_4(void* object, std::uint32_t value) noexcept;
void store_u8_apply_action_command_slot_5(void* object, std::uint32_t value) noexcept;
void store_u8_apply_action_command_slot_6(void* object, std::uint32_t value) noexcept;
std::uint32_t initialize_three_default_configure_block(void* object, std::uint32_t first,
                                     std::uint32_t second,
                                     std::uint32_t third) noexcept;
void* initialize_three_register_window_tracker(void* object, std::uint32_t first,
                             std::uint32_t second) noexcept;

void store_u16_default_store_slot_5(void* object, std::uint32_t value) noexcept;
void store_u16_initialize_status_record_slot_3(void* object, std::uint32_t value) noexcept;
void store_u16_initialize_status_record_slot_4(void* object, std::uint32_t value) noexcept;
void store_u16_create_status_record(void* object, std::uint32_t value) noexcept;
void store_u16_configure_status_record_slot_1(void* object, std::uint32_t value) noexcept;
void store_u16_default_store_slot_6(void* object, std::uint32_t value) noexcept;
void store_u16_initialize_status_record_slot_5(void* object, std::uint32_t value) noexcept;
void store_u16_sort_status_objects(void* object, std::uint32_t value) noexcept;
void store_u16_default_store_slot(void* object, std::uint32_t value) noexcept;
void store_u16_default_store_offset(void* object, std::uint32_t value) noexcept;
void store_u16_configure_status_record_slot_2(void* object, std::uint32_t value) noexcept;
void store_u16_reset_game_status_objects(void* object, std::uint32_t value) noexcept;

std::uint32_t field_u32_default_read(const void* object) noexcept;
std::uint8_t field_u8_main(const void* object) noexcept;

std::uint32_t product_fields(const void* object) noexcept;
std::uint32_t record_divisor(std::uint32_t record_address) noexcept;
std::uint32_t measure_action_cost(const void* object) noexcept;
std::uint8_t byte_from_object_pointer(const void* object,
                                             std::uint32_t index) noexcept;
std::uint8_t* copy_three(const void* object, std::uint8_t* output,
                                std::uint32_t index) noexcept;
void increment_byte(void* object) noexcept;

void* clear_word_selector_entry_constructor(void* object) noexcept;
void* set_word_ffff(void* object) noexcept;
void* initialize_selector_word(void* object) noexcept;
void clear_word_reset_game_status_objects(void* object) noexcept;
void* clear_byte(void* object) noexcept;

std::uint8_t indexed_byte_default_indexed_class_byte(const void* object,
                                 std::uint32_t index) noexcept;
std::uint8_t indexed_byte_unit_chance_stat(const void* object,
                                 std::uint32_t index) noexcept;
void clear_u32(void* object) noexcept;
std::uint8_t field_u8_invoke_slot_2(const void* object) noexcept;
void set_byte_ff_default_clear_checkerboard(void* object) noexcept;
void set_byte_ff_default_replace_camera_marker(void* object) noexcept;
void* initialize_u32_pair_ffff(void* object) noexcept;
std::uint16_t* copy_word(const void* object,
                                std::uint16_t* output) noexcept;

std::uint32_t record_stride(std::uint32_t value) noexcept;
void store_u32_default_store_slot_4(void* object, std::uint32_t value) noexcept;
std::uint8_t indexed_byte_default_read_indexed_byte(const void* object,
                                 std::uint32_t index) noexcept;
std::uint32_t indexed_u32(const void* object,
                                 std::uint32_t index) noexcept;
void store_indexed_u32_main(void* object, std::uint32_t index,
                              std::uint32_t value) noexcept;
std::uint32_t u32_from_object_pointer(const void* object,
                                             std::uint32_t index) noexcept;

void copy_u32_5_from(void* object,
                            const std::uint32_t* source) noexcept;
void copy_u32_5_to(const void* object,
                          std::uint32_t* output) noexcept;
void store_word_pair_main(void* object, std::uint32_t first,
                            std::uint32_t second) noexcept;
void store_word_pair_status_render_dependencies(void* object, std::uint32_t first,
                            std::uint32_t second) noexcept;
void copy_word_pair_status_record_coordinates(const void* object, std::uint16_t* first,
                           std::uint16_t* second) noexcept;
void store_word_pair_initialize_status_record(void* object, std::uint32_t first,
                            std::uint32_t second) noexcept;
void copy_word_pair_status_render_dependencies(void* object) noexcept;
std::uint32_t indexed_u32_nonzero(const void* object,
                                         std::uint32_t index) noexcept;
std::uint32_t byte_is_zero(const void* object) noexcept;
std::uint32_t byte_nonzero_default_title_row_state(const void* object) noexcept;
std::uint32_t byte_nonzero_default_busy(const void* object) noexcept;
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
std::uint32_t string_length(const char* text) noexcept;
char* string_copy(char* output, const char* source) noexcept;

std::uint8_t indexed_byte_invoke_slot_1(const void* object,
                                 std::uint32_t index) noexcept;
std::uint8_t indexed_byte_invoke_slot_2(const void* object,
                                 std::uint32_t index) noexcept;
std::uint8_t indexed_byte_invoke_slot_3(const void* object,
                                 std::uint32_t index) noexcept;
std::uint8_t indexed_byte_main(const void* object,
                                 std::uint32_t index) noexcept;
std::uint8_t indexed_byte_invoke_slot_4(const void* object,
                                 std::uint32_t index) noexcept;
std::uint32_t all_bits() noexcept;
std::uint8_t count_non_ff_entries(const void* object) noexcept;
std::uint8_t count_matching_entries(
    const void* object, std::uint32_t value) noexcept;

std::uint32_t __fastcall state_allows_action(
    const void* object) noexcept;
void* initialize_render_state(void* object) noexcept;
void* initialize_palette_state(void* object) noexcept;
std::uint32_t class_from_state(const void* object) noexcept;
void store_indexed_triplet_default_store(
    void* object, std::uint32_t index, std::uint32_t first,
    std::uint32_t second, std::uint32_t third) noexcept;
void store_indexed_triplet_fill_indexed_triplet_ff(
    void* object, std::uint32_t index, std::uint32_t first,
    std::uint32_t second, std::uint32_t third) noexcept;
void fill_indexed_triplet_ff(
    void* object, std::uint32_t index) noexcept;
std::uint8_t find_indexed_byte_session_item_column(
    const void* object, std::uint32_t value) noexcept;
std::uint8_t find_indexed_byte_main(
    const void* object, std::uint32_t value) noexcept;
void* initialize_window_state(void* object) noexcept;
void initialize_rectangle_initialize_title_row(
    void* object, std::uint32_t first, std::uint32_t second,
    std::uint32_t third, std::uint32_t fourth, std::uint32_t fifth,
    std::uint32_t sixth, std::uint32_t seventh) noexcept;
void* initialize_rectangle_initialize_zero_rectangle(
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
std::uint8_t* copy_nondigits(void* object) noexcept;
void masked_byte_copy(
    std::uint8_t* output, const std::uint8_t* source,
    std::uint32_t width, std::uint32_t rows,
    std::uint32_t replacement) noexcept;
std::uint32_t clamped_progress(
    const void* object, std::uint32_t position) noexcept;
std::uint32_t nested_allocation_size(
    const void* object) noexcept;

std::uint8_t grid_byte_main_slot_1(
    const void* object, std::uint32_t x, std::uint32_t y) noexcept;
void append_decimal(char* text, std::uint32_t value) noexcept;
void transform_palette_bytes(
    std::uint8_t* bytes, std::uint32_t width,
    std::uint32_t rows, std::uint32_t mode) noexcept;
std::uint32_t import_short_fields(
    void* object, const std::int16_t* fields) noexcept;
std::uint32_t export_short_fields(
    const void* object, std::uint16_t* fields) noexcept;
void reverse_rows_default_reverse_vertical(
    std::uint8_t* bytes, std::uint32_t width,
    std::uint32_t rows) noexcept;
std::uint8_t find_triplet(
    const void* object, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept;
void* initialize_surface_state(void* object) noexcept;
std::uint8_t* copy_record_prefix(
    void* object, const std::uint8_t* source) noexcept;
std::uint8_t grid_byte_main_slot_2(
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
