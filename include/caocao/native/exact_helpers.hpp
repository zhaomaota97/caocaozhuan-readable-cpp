#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {

std::uint32_t ascii_digit(std::uint32_t value) noexcept;
std::uint8_t uppercase_ascii(std::uint32_t value) noexcept;
std::uint32_t record_table_entry(std::uint32_t index) noexcept;
std::uint32_t small_record_table_entry(std::uint32_t index) noexcept;
std::uint32_t pack_low_two_bits(std::uint32_t value) noexcept;
void fill_byte(std::uint8_t* output, std::uint32_t count,
                      std::uint32_t value) noexcept;
void fill_word(std::uint16_t* output, std::uint32_t count,
                      std::uint32_t value) noexcept;
void fill_u32(std::uint8_t* output, std::uint32_t count,
                     std::uint32_t value) noexcept;
std::int32_t compare_zero_strings(const std::uint8_t* left,
                                         const std::uint8_t* right) noexcept;
std::int32_t compare_native_strings(const std::uint8_t* left,
                                    const std::uint8_t* right) noexcept;
std::uint8_t first_range_is_enabled(std::uint32_t value) noexcept;
std::uint8_t second_range_is_enabled(std::uint32_t value) noexcept;
std::uint8_t third_range_is_enabled(std::uint32_t value) noexcept;
std::uint16_t round_word_down_to_multiple(
    std::uint32_t multiple, std::uint32_t value) noexcept;
std::uint16_t ceil_unsigned_word_div_eight(
    std::uint32_t value) noexcept;
std::uint32_t byte_in_12_16(std::uint32_t value) noexcept;
std::uint8_t byte_above_26_outside_40_43(
    std::uint32_t value) noexcept;
std::uint32_t equal_first_two_bytes(
    const std::uint8_t* left, const std::uint8_t* right) noexcept;
std::uint32_t mapped_value(std::uint32_t value) noexcept;
std::uint32_t adjusted_value(std::uint32_t value,
                                    std::uint32_t class_code) noexcept;
std::uint8_t priority_kind(std::uint32_t value) noexcept;
std::uint32_t kind_flag(std::uint32_t value) noexcept;
std::uint32_t command_is_five_or_six(
    std::uint32_t value) noexcept;
std::uint8_t lookup_input_byte(const std::uint8_t* input,
                                      std::uint16_t* output) noexcept;
std::uintptr_t advance_by_lookup_byte(
    const std::uint8_t* input) noexcept;
std::uint16_t quotient_or_remainder_word(
    std::uint32_t value, std::uint32_t use_remainder) noexcept;
void initialize_six_fields_invoke(
    void* object, std::uint32_t first, std::uint32_t second,
    std::uint32_t third, std::uint32_t fourth,
    std::uint32_t fifth) noexcept;
void* initialize_six_fields_title_string_dialog_dependencies(
    void* object, std::uint32_t first, std::uint32_t second,
    std::uint32_t third, std::uint32_t fourth,
    std::uint32_t fifth) noexcept;
void* initialize_identity_object(void* object) noexcept;
void initialize_unit_record(void* object, std::uint8_t value) noexcept;
std::uint32_t classify_packed_identity(void* object) noexcept;
std::uint32_t threshold_from_remainder(
    std::uint32_t value, std::uint32_t threshold) noexcept;
void reverse_copy_u16(
    const std::uint8_t* source, std::uint8_t* output,
    std::uint32_t count) noexcept;
std::uint32_t bounded_string_length(
    const char* text, std::uint32_t capacity) noexcept;
std::uint8_t* copy_c_string(
    std::uint8_t* destination, const std::uint8_t* source) noexcept;
std::uint32_t parse_digits_advancing(
    const std::uint8_t** cursor) noexcept;
std::uint32_t map_code_page_to_windows_codepage(
    std::uint32_t code_page) noexcept;
std::uintptr_t indexed_member_address(
    std::uintptr_t base, const std::uint8_t* parameters) noexcept;
std::uint32_t parse_integer(const char* text) noexcept;
void unpack_nibbles(
    std::uint32_t width, std::uint32_t rows,
    const std::uint8_t* source, std::uint8_t* output) noexcept;
void expand_bits(
    std::uint32_t width, std::uint32_t rows,
    const std::uint8_t* source, std::uint8_t* output,
    std::uint32_t foreground, std::uint32_t background) noexcept;

std::uint32_t byte_table_status_record_constructor(std::uint32_t encoded_index) noexcept;
std::uint8_t* differential_byte_table_storage() noexcept;
std::uint8_t byte_table_byte(
    std::uint32_t encoded_index, std::size_t offset) noexcept;
void set_differential_byte_table_byte(
    std::uint32_t encoded_index, std::size_t offset,
    std::uint8_t value) noexcept;
std::uint32_t record_index(std::uint32_t record_address) noexcept;
std::uint32_t high_nibble_status_world_transition_dependencies(std::uint32_t encoded_value) noexcept;
std::uint32_t low_twelve_bits(std::uint32_t encoded_value) noexcept;
std::uint32_t record_address(std::uint32_t encoded_index) noexcept;
std::uint32_t classify_byte(std::uint32_t value) noexcept;
std::uint16_t constant_u16_main_slot_1() noexcept;
std::uint8_t first_byte(const std::uint8_t* object) noexcept;
std::uint32_t constant_pointer_main_slot_1(const void* object) noexcept;
std::uint32_t constant_pointer_main_slot_2(const void* object) noexcept;
std::uint32_t constant_pointer_main_slot_3(const void* object) noexcept;
std::uint16_t constant_u16_main_slot_2(const void* object) noexcept;

std::uint32_t field_u32_reload_sequence_entries_slot_1(const void* object) noexcept;
std::uint32_t field_u32_reload_sequence_entries_slot_2(const void* object) noexcept;
std::uint32_t field_u32_poll_fixed_scene_count_slot_1(const void* object) noexcept;
std::uint32_t field_u32_default_field(const void* object) noexcept;
std::uint8_t field_u8_default_unit_is_friendly(const void* object) noexcept;
std::uint8_t field_u8_default_read_editor_value(const void* object) noexcept;
std::uint8_t field_u8_default_source_target_index(const void* object) noexcept;
std::uint8_t field_u8_default_action_mode(const void* object) noexcept;
std::uint8_t field_u8_default_item_value(const void* object) noexcept;
std::uint8_t field_u8_default_entry_field_16(const void* object) noexcept;
std::uint8_t field_u8_scaled_state_value(const void* object) noexcept;
std::uint8_t field_u8_default_field_18(const void* object) noexcept;
std::uint8_t field_u8_default_field_19(const void* object) noexcept;
std::uint8_t field_u8_default_byte_1a(const void* object) noexcept;
std::uint8_t field_u8_default_byte_1b(const void* object) noexcept;
std::uint8_t field_u8_default_byte_1c(const void* object) noexcept;
std::uint8_t field_u8_default_field_1e(const void* object) noexcept;
std::uint8_t field_u8_default_action_state(const void* object) noexcept;
std::uint8_t field_u8_default_unit_status(const void* object) noexcept;
std::uint8_t field_u8_default_byte_1d(const void* object) noexcept;
std::uint8_t field_u8_default_branch(const void* object) noexcept;
std::uint32_t field_u32_default_x(const void* object) noexcept;
std::uint32_t field_u32_default_y(const void* object) noexcept;
std::uint32_t field_u32_invoke_slot_1(const void* object) noexcept;
std::uint8_t field_u8_create_status_record_with_fallback(const void* object) noexcept;
std::uint16_t field_u16_default_read_word_slot_1(const void* object) noexcept;
std::uint8_t field_u8_sort_action_record_order(const void* object) noexcept;
std::uint8_t field_u8_default_record_byte_29(const void* object) noexcept;
std::uint8_t field_u8_default_state(const void* object) noexcept;
std::uint32_t field_u32_poll_fixed_scene_count_slot_2(const void* object) noexcept;
std::uint8_t field_u8_default_class_table_byte(const void* object) noexcept;
std::uint8_t field_u8_default_action_byte(const void* object) noexcept;
std::uint32_t field_u32_default_camera_x_slot_1(const void* object) noexcept;
std::uint32_t field_u32_default_camera_y_slot_1(const void* object) noexcept;
std::uint8_t field_u8_default_class_byte(const void* object) noexcept;
std::uint32_t read_available_action_value(const void* object) noexcept;
std::uint32_t field_u32_invoke_slot_2(const void* object) noexcept;
std::uint8_t field_u8_refresh_sequence_record(const void* object) noexcept;
std::uint32_t field_u32_invoke_slot_3(const void* object) noexcept;
std::uint32_t field_u32_default_mode(const void* object) noexcept;
std::uint32_t field_u32_add_available_actions(const void* object) noexcept;

void store_u32_constrain_window_layout_slot_1(void* object, std::uint32_t value) noexcept;
void store_u32_default_store_origin_x(void* object, std::uint32_t value) noexcept;
void store_u32_default_store_origin_y(void* object, std::uint32_t value) noexcept;
void store_u32_constrain_window_layout_slot_2(void* object, std::uint32_t value) noexcept;
void store_u32_constrain_window_layout_slot_3(void* object, std::uint32_t value) noexcept;
void store_u32_handle_window_size_message_slot_1(void* object, std::uint32_t value) noexcept;
void store_u32_handle_window_size_message_slot_2(void* object, std::uint32_t value) noexcept;
void store_u32_default_set_field_14(void* object, std::uint32_t value) noexcept;
void store_u32_default_set_field_18(void* object, std::uint32_t value) noexcept;
void store_u32_constrain_window_layout_slot_4(void* object, std::uint32_t value) noexcept;
void store_u32_constrain_window_layout_slot_5(void* object, std::uint32_t value) noexcept;
void store_u32_set_window_layout_origin_slot_1(void* object, std::uint32_t value) noexcept;
void store_u32_set_window_layout_origin_slot_2(void* object, std::uint32_t value) noexcept;
void store_u32_constrain_window_layout_slot_6(void* object, std::uint32_t value) noexcept;
void store_u32_constrain_window_layout_slot_7(void* object, std::uint32_t value) noexcept;

void store_u8_system_store_choice(void* object, std::uint32_t value) noexcept;
void store_u8_invoke_slot_1(void* object, std::uint32_t value) noexcept;
void store_u8_invoke_slot_2(void* object, std::uint32_t value) noexcept;
void store_u8_invoke_slot_3(void* object, std::uint32_t value) noexcept;
void store_u8_invoke_slot_4(void* object, std::uint32_t value) noexcept;
void store_u8_invoke_slot_5(void* object, std::uint32_t value) noexcept;
void store_u8_invoke_slot_6(void* object, std::uint32_t value) noexcept;
void store_u8_main_slot_1(void* object, std::uint32_t value) noexcept;
void store_u8_main_slot_2(void* object, std::uint32_t value) noexcept;

std::uint16_t field_u16_default_read_word_slot_2(const void* object) noexcept;
std::uint16_t field_u16_retire_status_record(const void* object) noexcept;
std::uint16_t field_u16_default_read_field_slot_1(const void* object) noexcept;
std::uint16_t field_u16_default_read_field_slot_2(const void* object) noexcept;
void store_u16_initialize_status_record_slot_1(void* object, std::uint32_t value) noexcept;
std::uintptr_t pointer_offset_default_get_scene_title(const void* object) noexcept;
void store_u8_zero(void* object) noexcept;

std::uint32_t constant_pointer_invoke_slot_1(const void* object) noexcept;
std::uint32_t constant_pointer_invoke_slot_2(const void* object) noexcept;
std::uint32_t constant_pointer_invoke_slot_3(const void* object) noexcept;
std::uint32_t constant_pointer_main_slot_4(const void* object) noexcept;
std::uint32_t constant_pointer_invoke_slot_4(const void* object) noexcept;

std::uintptr_t pointer_offset_default_coordinates(const void* object) noexcept;
std::uintptr_t pointer_offset_invoke_slot_1(const void* object) noexcept;
std::uintptr_t pointer_offset_invoke_slot_2(const void* object) noexcept;
std::uintptr_t pointer_offset_invoke_slot_3(const void* object) noexcept;

std::uint32_t field_u32_handle_window_size_message_slot_1(const void* object) noexcept;
std::uint32_t field_u32_handle_window_size_message_slot_2(const void* object) noexcept;
std::uint32_t field_u32_invoke_slot_4(const void* object) noexcept;
std::uint32_t field_u32_invoke_slot_5(const void* object) noexcept;
std::uint32_t field_u32_default_width(const void* object) noexcept;
std::uint32_t field_u32_default_height(const void* object) noexcept;
std::uint32_t field_u32_default_get_field_1c(const void* object) noexcept;
std::uint32_t field_u32_default_get_field_20(const void* object) noexcept;
std::uint32_t field_u32_reset_window_layout_slot_1(const void* object) noexcept;
std::uint32_t field_u32_reset_window_layout_slot_2(const void* object) noexcept;
std::uint32_t field_u32_window_frame_bounds_slot_1(const void* object) noexcept;
std::uint32_t field_u32_window_frame_bounds_slot_2(const void* object) noexcept;
std::uint32_t field_u32_initialize_map_render(const void* object) noexcept;
std::uint32_t field_u32_initialize_map_window(const void* object) noexcept;
std::uint32_t field_u32_default_camera_x_slot_2(const void* object) noexcept;
std::uint32_t field_u32_default_camera_y_slot_2(const void* object) noexcept;
std::uint32_t field_u32_main_slot_1(const void* object) noexcept;
std::uint32_t field_u32_refresh_map_state(const void* object) noexcept;
std::uint8_t field_u8_invoke_slot_1(const void* object) noexcept;
std::uint32_t field_u32_default_movement_value(const void* object) noexcept;
std::uint8_t field_u8_default_color_field(const void* object) noexcept;
std::uint32_t field_u32_default_attack_value(const void* object) noexcept;
std::uint32_t read_object_controller_field(const void* object) noexcept;
std::uint32_t field_u32_system_field(const void* object) noexcept;
std::uint32_t field_u32_invoke_slot_6(const void* object) noexcept;
std::uint32_t field_u32_invoke_slot_7(const void* object) noexcept;
std::uint32_t field_u32_invoke_slot_8(const void* object) noexcept;
std::uint16_t field_u16_select_status_objects(const void* object) noexcept;
std::uint16_t field_u16_maintain_status_records(const void* object) noexcept;
std::uint16_t field_u16_invoke_slot_1(const void* object) noexcept;
std::uint16_t field_u16_sort_status_objects_slot_1(const void* object) noexcept;
std::uint16_t field_u16_lookup_status_record(const void* object) noexcept;
std::uint16_t field_u16_default_read_width(const void* object) noexcept;
std::uint16_t field_u16_default_read_height(const void* object) noexcept;
std::uint16_t field_u16_sort_status_objects_slot_2(const void* object) noexcept;
std::uint16_t field_u16_sort_status_objects_slot_3(const void* object) noexcept;
std::uint16_t field_u16_sort_status_objects_slot_4(const void* object) noexcept;

void* initialize_u32_pair_main_slot_1(void* object, std::uint32_t value) noexcept;
std::uint32_t block_slice_offset(
    void* object, std::uint32_t span, std::uint32_t first_index,
    std::uint32_t count) noexcept;
std::uint32_t container_extent_pointer(
    void* object, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept;
std::uint32_t container_initial_probe(void* object) noexcept;
std::uintptr_t pointer_self(const void* object) noexcept;
std::uintptr_t pointer_offset_release_status_source(const void* object) noexcept;
std::uint32_t constant_main() noexcept;

}  // namespace caocao::native
