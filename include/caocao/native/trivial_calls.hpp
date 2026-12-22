#pragma once

#include <cstdint>

namespace caocao::native {

void empty_thiscall_invoke_slot_1(const void* object, std::uint32_t argument) noexcept;
void empty_thiscall_invoke_slot_2(const void* object) noexcept;
void empty_thiscall_trivial_object_destructor(const void* object) noexcept;
void empty_thiscall_invoke_slot_3(const void* object) noexcept;
void empty_thiscall_invoke_slot_4(const void* object) noexcept;
void empty_thiscall_invoke_slot_5(const void* object) noexcept;
void empty_thiscall_load_thread_file(const void* object) noexcept;
void empty_cdecl_invoke_slot_1() noexcept;
std::uint8_t empty_cdecl_invoke_slot_2() noexcept;
void empty_cdecl_invoke_slot_3() noexcept;
void empty_cdecl_invoke_slot_4() noexcept;
void empty_cdecl_invoke_slot_5() noexcept;
void empty_cdecl_invoke_default_step_slot_1() noexcept;
void empty_cdecl_invoke_default_step_slot_2() noexcept;
void empty_cdecl_invoke_slot_6() noexcept;
void empty_cdecl_invoke_slot_7() noexcept;
void empty_cdecl_destroy_default_selector() noexcept;
void empty_cdecl_invoke_slot_8() noexcept;
void empty_cdecl_invoke_slot_9() noexcept;
void empty_cdecl_invoke_slot_10() noexcept;
void empty_cdecl_invoke_slot_11() noexcept;
void empty_cdecl_invoke_slot_12() noexcept;
void empty_cdecl_invoke_slot_13() noexcept;
void empty_cdecl_invoke_slot_14() noexcept;
void empty_cdecl_invoke_slot_15() noexcept;
void empty_cdecl_invoke_slot_16() noexcept;
void empty_cdecl_invoke_slot_17() noexcept;
void empty_cdecl_invoke_slot_18() noexcept;
void empty_cdecl_invoke_slot_19() noexcept;
void empty_cdecl_invoke_slot_20() noexcept;
void empty_cdecl_invoke_slot_21() noexcept;
void empty_cdecl_invoke_slot_22() noexcept;
void empty_cdecl_invoke_slot_23() noexcept;
void empty_cdecl_invoke_slot_24() noexcept;
void empty_cdecl_invoke_slot_25() noexcept;
void empty_cdecl_invoke_slot_26() noexcept;
void empty_cdecl_invoke_slot_27() noexcept;
void clear_global_invoke_slot_1() noexcept;
void clear_global_invoke_slot_2() noexcept;
void clear_global_invoke_default_step_slot_1() noexcept;
void clear_global_invoke_default_step_slot_2() noexcept;
std::uint16_t discard_word() noexcept;
void call_cleanup_invoke_slot_1() noexcept;
void call_cleanup_invoke_slot_2() noexcept;
void call_cleanup_invoke_slot_3() noexcept;
void call_cleanup_invoke_slot_4() noexcept;
void initialize_global_invoke_default_step() noexcept;
void identity_global_invoke_slot_1() noexcept;
void identity_global_invoke_slot_2() noexcept;
void* identity_identity_global(void* object) noexcept;
void* initialize_byte_10(void* object) noexcept;
void initialize_global_invoke_slot_1() noexcept;
void initialize_global_invoke_slot_2() noexcept;
void initialize_global_invoke_slot_3() noexcept;
void initialize_global_invoke_slot_4() noexcept;
void initialize_global_invoke_slot_5() noexcept;
void initialize_global_invoke_slot_6() noexcept;
void initialize_global_invoke_slot_7() noexcept;
void initialize_global_invoke_slot_8() noexcept;
void initialize_global_invoke_slot_9() noexcept;
void initialize_global_invoke_slot_10() noexcept;
void initialize_global_invoke_slot_11() noexcept;
void initialize_global_invoke_slot_12() noexcept;
void initialize_global_invoke_slot_13() noexcept;
void initialize_global_invoke_slot_14() noexcept;
void initialize_global_invoke_slot_15() noexcept;
void initialize_global_invoke_slot_16() noexcept;
void initialize_global_invoke_slot_17() noexcept;
void initialize_global_invoke_slot_18() noexcept;
void initialize_global_invoke_slot_19() noexcept;
void initialize_global_invoke_slot_20() noexcept;

std::uint32_t constant_invoke_slot_1(const void* object) noexcept;
std::uint32_t constant_invoke_slot_2(const void* object) noexcept;
std::uint32_t constant_invoke_slot_3(const void* object,
                              std::uint32_t argument) noexcept;
std::uint32_t constant_invoke_slot_4(const void* object) noexcept;
std::uint32_t constant_invoke_slot_5() noexcept;
std::uint32_t constant_invoke_slot_6() noexcept;
std::uint32_t select_zero_action_and_return_seven() noexcept;
std::uint32_t clear_flag_in_mode_three_and_return_one() noexcept;
std::uint32_t constant_invoke_slot_7() noexcept;
std::uint8_t constant_invoke_slot_8() noexcept;
std::uint32_t ignored_return_finalize_dialog_message(const void* object, std::uint32_t argument0,
                                    std::uint32_t argument1,
                                    std::uint32_t argument2) noexcept;
std::uint32_t constant_invoke_slot_9() noexcept;
std::uint32_t constant_block_slice_offset() noexcept;
std::uint32_t constant_invoke_slot_10() noexcept;
std::uint32_t ignored_return_block_slice_offset(std::uint32_t argument0,
                                     std::uint32_t argument1) noexcept;

// Native function 0x0040B890. Forward the fixed ECX receiver to the bitmap
// surface destructor 0x00409CAA without changing its stack or result contract.
void __fastcall destroy_surface_default_destroy_surface_slot_2(void* surface, void*) noexcept;

// Native function 0x004096F2. Detach offset 0x10 before destroying the
// surface, then return the detached 32-bit value.
std::uint32_t __fastcall detach_and_destroy_surface(
    void* surface, void*) noexcept;

// Native function 0x0040AC82. Clear the object's seven leading words and
// store 0x30-scaled dimensions at offsets 0x24 and 0x28.
void* __fastcall initialize_stride_blocks(
    void* object, void*, std::uint32_t width,
    std::uint32_t height) noexcept;

// Native function 0x0040FB78. Reset the sequence cursor using the nested
// indexed word at object offsets 0x20 and 0x04.
void __fastcall reset_nested_u32_cursor(void* object, void*) noexcept;

// Native function 0x0040FBA9. Skip the sequence header, consume the requested
// words (with an optional extra word per entry) and accumulate each value into
// both object cursor fields.
void __fastcall read_sequence_words(
    void* object, void*, std::int32_t word_count) noexcept;

// Native function 0x0040FCE2. Consume two bytes and return the first in the
// low byte and the second in the high byte of a zero-extended word.
std::uint16_t __fastcall consume_packed_word(
    void* object, void*) noexcept;

// Native function 0x0040FD9B. Read two adjacent bytes and return their
// reversed packing as a zero-extended word.
std::uint16_t __fastcall read_packed_adjacent_bytes(
    const void* object, void*, std::uint32_t index) noexcept;

// Native function 0x0040FD1A. Consume two packed words and combine the first
// result as the low half and the second as the high half.
std::uint32_t __fastcall consume_two_packed_words(
    void* object, void*) noexcept;

// Native function 0x0040FDDA. Read words at indices 1 and 0 and combine them
// as high and low halves respectively.
std::uint32_t __fastcall read_two_packed_words(
    const void* object, void*) noexcept;

// Native function 0x004183F7. Validate a packed selector in the object byte
// stream and return the requested word, dword, string pointer or sentinel.
std::uint32_t __fastcall select_packed_value(
    void* object, void*, std::uint32_t selector) noexcept;

// Native function 0x00418C00. Read the index-zero byte pair and discard it.
void __fastcall discard_packed_word(
    const void* object, void*) noexcept;

// Native function 0x0042FA20. Destroy twelve 0x18-byte records beginning at
// object offset 0x08 in reverse order.
void __fastcall destroy_nested_records(void* object, void*) noexcept;

// Native function 0x0042FA40. Initialize the embedded rectangle with seven
// zero-valued constructor arguments.
void __fastcall initialize_zero_rectangle(void* object, void*) noexcept;

// Native function 0x00451A07. Invoke the identity constructor at four fixed
// nested offsets and return the original object.
void* __fastcall identity_nested_objects(void* object, void*) noexcept;

// Native function 0x0047B2B0. Run the layout constructor and install vtable
// 0x00487678 at the object root.
void* __fastcall initialize_layout(void* object, void*) noexcept;

// Native function 0x0041A0C0. Set bits 0 through 3 at object byte 0x10.
void __fastcall set_low_four_bits(void* object, void*) noexcept;

// Native function 0x0041A0F3. Clear bits 0 through 3 at object byte 0x10.
void __fastcall clear_low_four_bits(void* object, void*) noexcept;

// Native function 0x00472D40. Construct text-layout state and apply the
// 0x00487140 vtable plus two fixed fields.
void* __fastcall initialize_text_layout_construct_nested_text_layout_slot_1(void* object, void*) noexcept;

// Native function 0x00472D80. Construct text-layout state and apply the
// 0x00487198 vtable plus two fixed fields.
void* __fastcall initialize_text_layout_construct_nested_text_layout_slot_2(void* object, void*) noexcept;

// Native function 0x0047B3C0. Construct the native base object, install vtable
// 0x004876F0 and clear fields 0x0C and 0x10.
void* __fastcall initialize_native_object_initialize_surface_composite(void* object, void*) noexcept;

// Native function 0x00472E90. Construct the root and +0x0C text composite,
// clear field 0x38 and install vtable 0x00487220.
void* __fastcall initialize_composite(void* object, void*) noexcept;

// Native function 0x0041C3F0. Construct native layout state, install vtable
// 0x00486668 and copy two layout words to their secondary fields.
void* __fastcall initialize_native_layout(void* object, void*) noexcept;

// Native function 0x00407DC4. Store three 0xFF bytes at the selected
// three-byte record.
void __fastcall store_indexed(
    void* object, void*, std::uint8_t index) noexcept;

// Native function 0x0044F9EF. Initialize the fixed 0x004B4250 global object
// through the four-offset identity constructor wrapper.
void initialize_nested_global() noexcept;

// Native function 0x004785E5. Initialize the fixed 0x004B6C78 global object
// through the verified 0x0047B2B0 layout constructor.
void initialize_layout_global() noexcept;

// Native function 0x0041004D. Copy the table-selected source into the supplied
// destination with the verified overlap-safe 0x004807F0 primitive.
void __fastcall copy_indexed_table_value(
    void* object, void*, std::uint32_t index, void* destination,
    std::uint32_t count) noexcept;

// Native function 0x00410077. Copy the supplied source into the table-selected
// destination with the verified overlap-safe 0x004807F0 primitive.
void __fastcall copy_to_indexed_table_value(
    void* object, void*, std::uint32_t index, const void* source,
    std::uint32_t count) noexcept;

// Native function 0x00472A10. Forward the nested object at receiver + 0x24 to
// the verified one-word setter 0x00472A30, then clean the single stack argument.
void __fastcall store_nested_u32(
    void* object, void*, std::uint32_t value) noexcept;

// Native function 0x00472FF0. Initialize the receiver as a 0x26-entry render
// block with zero first, second and third arguments; preserve the returned
// receiver pointer from 0x004613F3.
void* __fastcall initialize_render_block_construct_layout_render_composite(void* object, void*) noexcept;

}  // namespace caocao::native
