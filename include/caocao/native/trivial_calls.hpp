#pragma once

#include <cstdint>

namespace caocao::native {

void empty_thiscall_40e240(const void* object, std::uint32_t argument) noexcept;
void empty_thiscall_41799a(const void* object) noexcept;
void empty_thiscall_42b510(const void* object) noexcept;
void empty_thiscall_451a44(const void* object) noexcept;
void empty_thiscall_46d42f(const void* object) noexcept;
void empty_thiscall_47c29f(const void* object) noexcept;
void empty_thiscall_47c5a9(const void* object) noexcept;
void empty_cdecl_47f96b() noexcept;
std::uint8_t empty_cdecl_40b913() noexcept;
void empty_cdecl_4195a0() noexcept;
void empty_cdecl_426806() noexcept;
void empty_cdecl_42b0a0() noexcept;
void empty_cdecl_42b07f() noexcept;
void empty_cdecl_42b2c8() noexcept;
void empty_cdecl_42b2e9() noexcept;
void empty_cdecl_4327e0() noexcept;
void empty_cdecl_42b4d0() noexcept;
void empty_cdecl_42c45a() noexcept;
void empty_cdecl_4327ea() noexcept;
void empty_cdecl_4431a0() noexcept;
void empty_cdecl_435aa8() noexcept;
void empty_cdecl_4431aa() noexcept;
void empty_cdecl_453ffe() noexcept;
void empty_cdecl_45418a() noexcept;
void empty_cdecl_4544ce() noexcept;
void empty_cdecl_449ac0() noexcept;
void empty_cdecl_44fa10() noexcept;
void empty_cdecl_43334a() noexcept;
void empty_cdecl_449ad9() noexcept;
void empty_cdecl_43515a() noexcept;
void empty_cdecl_435173() noexcept;
void empty_cdecl_455fd0() noexcept;
void empty_cdecl_455fda() noexcept;
void empty_cdecl_45f880() noexcept;
void empty_cdecl_45f8bf() noexcept;
void empty_cdecl_47c50e() noexcept;
void empty_cdecl_47c638() noexcept;
void clear_global_492e20_40b118() noexcept;
void clear_global_492e20_40b10e() noexcept;
void clear_global_492e08_40b592() noexcept;
void clear_global_4ae4bc_42b47f() noexcept;
std::uint16_t discard_word_4b0772_42c88d() noexcept;
void call_cleanup_43334a_433340() noexcept;
void call_cleanup_43515a_435150() noexcept;
void call_cleanup_435173_435169() noexcept;
void call_cleanup_449ad9_449acf() noexcept;
void initialize_global_4b69b0_47439e() noexcept;
void identity_global_497750_41c4d0() noexcept;
void identity_global_497750_41c4da() noexcept;
void* identity_41dd50(void* object) noexcept;
void* initialize_byte_10_42b520(void* object) noexcept;
void initialize_global_4ae4a8_42b302() noexcept;
void initialize_global_4ae4a8_42b2f8() noexcept;
void initialize_global_4aab80_42b31b() noexcept;
void initialize_global_4aab80_42b311() noexcept;
void initialize_global_4aeb38_42b334() noexcept;
void initialize_global_4aeb38_42b32a() noexcept;
void initialize_global_4aab68_42b34d() noexcept;
void initialize_global_4aab68_42b343() noexcept;
void initialize_global_4af4a8_42b366() noexcept;
void initialize_global_4af4a8_42b35c() noexcept;
void initialize_global_4ae4c8_42b37f() noexcept;
void initialize_global_4ae4c8_42b375() noexcept;
void initialize_global_4af490_42b398() noexcept;
void initialize_global_4af490_42b38e() noexcept;
void initialize_global_4aeb50_42b3b1() noexcept;
void initialize_global_4aeb50_42b3a7() noexcept;
void initialize_global_4af478_42b3ca() noexcept;
void initialize_global_4af478_42b3c0() noexcept;
void initialize_global_4a1110_42b3e3() noexcept;
void initialize_global_4a1110_42b3d9() noexcept;

std::uint32_t constant_40e3d0(const void* object) noexcept;
std::uint32_t constant_410598(const void* object) noexcept;
std::uint32_t constant_4108e9(const void* object,
                              std::uint32_t argument) noexcept;
std::uint32_t constant_4108fb(const void* object) noexcept;
std::uint32_t constant_413ef1() noexcept;
std::uint32_t constant_4143a4() noexcept;
std::uint32_t select_zero_action_and_return_seven_4143ae() noexcept;
std::uint32_t clear_flag_in_mode_three_and_return_one_416dfa() noexcept;
std::uint32_t constant_41947e() noexcept;
std::uint8_t constant_41c3b0() noexcept;
std::uint32_t ignored_return_4758a0(const void* object, std::uint32_t argument0,
                                    std::uint32_t argument1,
                                    std::uint32_t argument2) noexcept;
std::uint32_t constant_4805c9() noexcept;
std::uint32_t constant_480612() noexcept;
std::uint32_t constant_48061d() noexcept;
std::uint32_t ignored_return_47f96c(std::uint32_t argument0,
                                     std::uint32_t argument1) noexcept;

// Native function 0x0040B890. Forward the fixed ECX receiver to the bitmap
// surface destructor 0x00409CAA without changing its stack or result contract.
void __fastcall destroy_surface_40b890(void* surface, void*) noexcept;

// Native function 0x004096F2. Detach offset 0x10 before destroying the
// surface, then return the detached 32-bit value.
std::uint32_t __fastcall detach_and_destroy_surface_4096f2(
    void* surface, void*) noexcept;

// Native function 0x0040AC82. Clear the object's seven leading words and
// store 0x30-scaled dimensions at offsets 0x24 and 0x28.
void* __fastcall initialize_stride_blocks_40ac82(
    void* object, void*, std::uint32_t width,
    std::uint32_t height) noexcept;

// Native function 0x0040FB78. Reset the sequence cursor using the nested
// indexed word at object offsets 0x20 and 0x04.
void __fastcall reset_nested_u32_cursor_40fb78(void* object, void*) noexcept;

// Native function 0x0040FBA9. Skip the sequence header, consume the requested
// words (with an optional extra word per entry) and accumulate each value into
// both object cursor fields.
void __fastcall read_sequence_words_40fba9(
    void* object, void*, std::int32_t word_count) noexcept;

// Native function 0x0040FCE2. Consume two bytes and return the first in the
// low byte and the second in the high byte of a zero-extended word.
std::uint16_t __fastcall consume_packed_word_40fce2(
    void* object, void*) noexcept;

// Native function 0x0040FD9B. Read two adjacent bytes and return their
// reversed packing as a zero-extended word.
std::uint16_t __fastcall read_packed_adjacent_bytes_40fd9b(
    const void* object, void*, std::uint32_t index) noexcept;

// Native function 0x0040FD1A. Consume two packed words and combine the first
// result as the low half and the second as the high half.
std::uint32_t __fastcall consume_two_packed_words_40fd1a(
    void* object, void*) noexcept;

// Native function 0x0040FDDA. Read words at indices 1 and 0 and combine them
// as high and low halves respectively.
std::uint32_t __fastcall read_two_packed_words_40fdda(
    const void* object, void*) noexcept;

// Native function 0x004183F7. Validate a packed selector in the object byte
// stream and return the requested word, dword, string pointer or sentinel.
std::uint32_t __fastcall select_packed_value_4183f7(
    void* object, void*, std::uint32_t selector) noexcept;

// Native function 0x00418C00. Read the index-zero byte pair and discard it.
void __fastcall discard_packed_word_418c00(
    const void* object, void*) noexcept;

// Native function 0x0042FA20. Destroy twelve 0x18-byte records beginning at
// object offset 0x08 in reverse order.
void __fastcall destroy_nested_records_42fa20(void* object, void*) noexcept;

// Native function 0x0042FA40. Initialize the embedded rectangle with seven
// zero-valued constructor arguments.
void __fastcall initialize_zero_rectangle_42fa40(void* object, void*) noexcept;

// Native function 0x00451A07. Invoke the identity constructor at four fixed
// nested offsets and return the original object.
void* __fastcall identity_nested_objects_451a07(void* object, void*) noexcept;

// Native function 0x0047B2B0. Run the layout constructor and install vtable
// 0x00487678 at the object root.
void* __fastcall initialize_layout_47b2b0(void* object, void*) noexcept;

// Native function 0x0041A0C0. Set bits 0 through 3 at object byte 0x10.
void __fastcall set_low_four_bits_41a0c0(void* object, void*) noexcept;

// Native function 0x0041A0F3. Clear bits 0 through 3 at object byte 0x10.
void __fastcall clear_low_four_bits_41a0f3(void* object, void*) noexcept;

// Native function 0x00472D40. Construct text-layout state and apply the
// 0x00487140 vtable plus two fixed fields.
void* __fastcall initialize_text_layout_472d40(void* object, void*) noexcept;

// Native function 0x00472D80. Construct text-layout state and apply the
// 0x00487198 vtable plus two fixed fields.
void* __fastcall initialize_text_layout_472d80(void* object, void*) noexcept;

// Native function 0x0047B3C0. Construct the native base object, install vtable
// 0x004876F0 and clear fields 0x0C and 0x10.
void* __fastcall initialize_native_object_47b3c0(void* object, void*) noexcept;

// Native function 0x00472E90. Construct the root and +0x0C text composite,
// clear field 0x38 and install vtable 0x00487220.
void* __fastcall initialize_composite_472e90(void* object, void*) noexcept;

// Native function 0x0041C3F0. Construct native layout state, install vtable
// 0x00486668 and copy two layout words to their secondary fields.
void* __fastcall initialize_native_layout_41c3f0(void* object, void*) noexcept;

// Native function 0x00407DC4. Store three 0xFF bytes at the selected
// three-byte record.
void __fastcall store_indexed_ffffff_407dc4(
    void* object, void*, std::uint8_t index) noexcept;

// Native function 0x0044F9EF. Initialize the fixed 0x004B4250 global object
// through the four-offset identity constructor wrapper.
void initialize_nested_global_44f9ef() noexcept;

// Native function 0x004785E5. Initialize the fixed 0x004B6C78 global object
// through the verified 0x0047B2B0 layout constructor.
void initialize_layout_global_4785e5() noexcept;

// Native function 0x0041004D. Copy the table-selected source into the supplied
// destination with the verified overlap-safe 0x004807F0 primitive.
void __fastcall copy_indexed_table_value_41004d(
    void* object, void*, std::uint32_t index, void* destination,
    std::uint32_t count) noexcept;

// Native function 0x00410077. Copy the supplied source into the table-selected
// destination with the verified overlap-safe 0x004807F0 primitive.
void __fastcall copy_to_indexed_table_value_410077(
    void* object, void*, std::uint32_t index, const void* source,
    std::uint32_t count) noexcept;

// Native function 0x00472A10. Forward the nested object at receiver + 0x24 to
// the verified one-word setter 0x00472A30, then clean the single stack argument.
void __fastcall store_nested_u32_472a10(
    void* object, void*, std::uint32_t value) noexcept;

// Native function 0x00472FF0. Initialize the receiver as a 0x26-entry render
// block with zero first, second and third arguments; preserve the returned
// receiver pointer from 0x004613F3.
void* __fastcall initialize_render_block_472ff0(void* object, void*) noexcept;

}  // namespace caocao::native
