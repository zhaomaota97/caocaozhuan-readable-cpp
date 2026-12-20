#include <caocao/native/trivial_calls.hpp>

#include <caocao/native/bitmap_surface.hpp>
#include <caocao/native/dialog_session.hpp>
#include <caocao/native/dialog_text.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/memory_copy.hpp>
#include <caocao/native/native_object.hpp>
#include <caocao/native/object_lifecycle.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstring>

namespace caocao::native {

namespace {

std::uint32_t load_u32_field(const void* object,
                             std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void store_u32_field(void* object, std::size_t offset,
                     std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

void __fastcall empty_object_destructor(void* object) noexcept {
  empty_thiscall_42b510(object);
}

}  // namespace

void empty_thiscall_40e240(const void* object, std::uint32_t argument) noexcept {
  (void)object;
  (void)argument;
}

void empty_thiscall_41799a(const void* object) noexcept { (void)object; }
void empty_thiscall_42b510(const void* object) noexcept { (void)object; }
void empty_thiscall_451a44(const void* object) noexcept { (void)object; }
void empty_thiscall_46d42f(const void* object) noexcept { (void)object; }
void empty_thiscall_47c29f(const void* object) noexcept { (void)object; }
void empty_thiscall_47c5a9(const void* object) noexcept { (void)object; }
void empty_cdecl_47f96b() noexcept {}
std::uint8_t empty_cdecl_40b913() noexcept {
  return read_global_byte_4ac63c();
}
// The following native cleanup entries load a fixed object into ECX and call
// an empty thiscall. There are no arguments, return values or state changes.
void empty_cdecl_4195a0() noexcept {}
void empty_cdecl_426806() noexcept {}
void empty_cdecl_42b0a0() noexcept {}
void empty_cdecl_42b07f() noexcept {}
void empty_cdecl_42b2c8() noexcept {}
void empty_cdecl_42b2e9() noexcept {}
void empty_cdecl_4327e0() noexcept { empty_cdecl_4327ea(); }
void empty_cdecl_42b4d0() noexcept {}
void empty_cdecl_42c45a() noexcept {}
void empty_cdecl_4327ea() noexcept {}
void empty_cdecl_4431a0() noexcept { empty_cdecl_4431aa(); }
void empty_cdecl_435aa8() noexcept {}
void empty_cdecl_4431aa() noexcept {}
void empty_cdecl_453ffe() noexcept {}
void empty_cdecl_45418a() noexcept {}
void empty_cdecl_4544ce() noexcept {}
void empty_cdecl_449ac0() noexcept {}
void empty_cdecl_44fa10() noexcept {}
void empty_cdecl_43334a() noexcept {}
void empty_cdecl_449ad9() noexcept {}
void empty_cdecl_43515a() noexcept {}
void empty_cdecl_435173() noexcept {}
void empty_cdecl_455fd0() noexcept { empty_cdecl_455fda(); }
void empty_cdecl_455fda() noexcept {}
void empty_cdecl_45f880() noexcept {}
void empty_cdecl_45f8bf() noexcept {}
void empty_cdecl_47c50e() noexcept {}
void empty_cdecl_47c638() noexcept {}
void clear_global_492e20_40b118() noexcept { clear_global_492e20(); }
void clear_global_492e20_40b10e() noexcept { clear_global_492e20_40b118(); }
void clear_global_492e08_40b592() noexcept { clear_global_492e08(); }
void clear_global_4ae4bc_42b47f() noexcept { clear_global_4ae4bc(); }
std::uint16_t discard_word_4b0772_42c88d() noexcept {
  return read_global_word_4b0772();
}
void call_cleanup_43334a_433340() noexcept { empty_cdecl_43334a(); }
void call_cleanup_43515a_435150() noexcept { empty_cdecl_43515a(); }
void call_cleanup_435173_435169() noexcept { empty_cdecl_435173(); }
void call_cleanup_449ad9_449acf() noexcept { empty_cdecl_449ad9(); }
void initialize_global_4b69b0_47439e() noexcept {
  initialize_global_pair_4b69b0();
}

void identity_global_497750_41c4d0() noexcept {
  identity_global_497750_41c4da();
}

void identity_global_497750_41c4da() noexcept {
  static std::uint8_t object_497750 = 0;
  (void)identity_41dd50(&object_497750);
}

void* identity_41dd50(void* object) noexcept { return object; }

void* initialize_byte_10_42b520(void* object) noexcept {
  static_cast<std::uint8_t*>(object)[0x10] = 0;
  return object;
}

void initialize_global_4ae4a8_42b302() noexcept {
  clear_global_byte_4ae4b8_42b302();
}
void initialize_global_4ae4a8_42b2f8() noexcept {
  initialize_global_4ae4a8_42b302();
}
void initialize_global_4aab80_42b31b() noexcept {
  clear_global_byte_4aab90_42b31b();
}
void initialize_global_4aab80_42b311() noexcept {
  initialize_global_4aab80_42b31b();
}
void initialize_global_4aeb38_42b334() noexcept {
  clear_global_byte_4aeb48_42b334();
}
void initialize_global_4aeb38_42b32a() noexcept {
  initialize_global_4aeb38_42b334();
}
void initialize_global_4aab68_42b34d() noexcept {
  clear_global_byte_4aab78_42b34d();
}
void initialize_global_4aab68_42b343() noexcept {
  initialize_global_4aab68_42b34d();
}
void initialize_global_4af4a8_42b366() noexcept {
  clear_global_byte_4af4b8_42b366();
}
void initialize_global_4af4a8_42b35c() noexcept {
  initialize_global_4af4a8_42b366();
}
void initialize_global_4ae4c8_42b37f() noexcept {
  clear_global_byte_4ae4d8_42b37f();
}
void initialize_global_4ae4c8_42b375() noexcept {
  initialize_global_4ae4c8_42b37f();
}
void initialize_global_4af490_42b398() noexcept {
  clear_global_byte_4af4a0_42b398();
}
void initialize_global_4af490_42b38e() noexcept {
  initialize_global_4af490_42b398();
}
void initialize_global_4aeb50_42b3b1() noexcept {
  clear_global_byte_4aeb60_42b3b1();
}
void initialize_global_4aeb50_42b3a7() noexcept {
  initialize_global_4aeb50_42b3b1();
}
void initialize_global_4af478_42b3ca() noexcept {
  clear_global_byte_4af488_42b3ca();
}
void initialize_global_4af478_42b3c0() noexcept {
  initialize_global_4af478_42b3ca();
}
void initialize_global_4a1110_42b3e3() noexcept {
  clear_global_byte_4a1120_42b3e3();
}
void initialize_global_4a1110_42b3d9() noexcept {
  initialize_global_4a1110_42b3e3();
}

std::uint32_t constant_40e3d0(const void* object) noexcept {
  (void)object;
  return 1;
}

std::uint32_t constant_410598(const void* object) noexcept {
  (void)object;
  return 5;
}

std::uint32_t constant_4108e9(const void* object,
                              std::uint32_t argument) noexcept {
  (void)object;
  (void)argument;
  return 1;
}

std::uint32_t constant_4108fb(const void* object) noexcept {
  (void)object;
  return 1;
}

std::uint32_t constant_413ef1() noexcept { return 2; }
std::uint32_t constant_4143a4() noexcept { return 8; }
std::uint32_t select_zero_action_and_return_seven_4143ae() noexcept {
  (void)set_dialog_action_word_42c858(0);
  return 7;
}
std::uint32_t clear_flag_in_mode_three_and_return_one_416dfa() noexcept {
  if (global_byte_4ac63c_equals_3_40b922()) {
    set_flag_word_4b3d10(0U);
  }
  return 1U;
}
std::uint32_t constant_41947e() noexcept { return 1; }
std::uint8_t constant_41c3b0() noexcept { return 5; }

std::uint32_t ignored_return_4758a0(const void* object,
                                    std::uint32_t argument0,
                                    std::uint32_t argument1,
                                    std::uint32_t argument2) noexcept {
  (void)object;
  (void)argument0;
  (void)argument1;
  (void)argument2;
  return 0;
}

std::uint32_t constant_4805c9() noexcept { return 1; }
std::uint32_t constant_480612() noexcept { return 0; }
std::uint32_t constant_48061d() noexcept { return 0; }

std::uint32_t ignored_return_47f96c(std::uint32_t argument0,
                                    std::uint32_t argument1) noexcept {
  (void)argument0;
  (void)argument1;
  return 0;
}

void __fastcall destroy_surface_40b890(void* surface, void*) noexcept {
  destroy_surface_409caa(surface);
}

std::uint32_t __fastcall detach_and_destroy_surface_4096f2(
    void* surface, void*) noexcept {
  const auto detached = load_u32_field(surface, 0x10U);
  store_u32_field(surface, 0x10U, 0U);
  destroy_surface_409caa(surface);
  return detached;
}

void* __fastcall initialize_stride_blocks_40ac82(
    void* object, void*, std::uint32_t width,
    std::uint32_t height) noexcept {
  (void)initialize_seven_dwords_40b830(object);
  store_u32_field(object, 0x24U, width * 0x30U);
  store_u32_field(object, 0x28U, height * 0x30U);
  store_u32_field(object, 0x20U, 0U);
  return object;
}

void __fastcall reset_nested_u32_cursor_40fb78(
    void* object, void*) noexcept {
  const auto result = nested_indexed_u32_40fb50(object);
  store_u32_field(object, 0x08U, 0U);
  store_u32_field(object, 0x0cU,
                  load_u32_field(object, 0x20U) + result);
}

void __fastcall read_sequence_words_40fba9(
    void* object, void*, std::int32_t word_count) noexcept {
  reset_nested_u32_cursor_40fb78(object, nullptr);
  (void)consume_packed_word_40fce2(object, nullptr);
  for (std::int32_t index = 0; index < word_count; ++index) {
    if (load_u32_field(object, 0x34U) != 0U) {
      (void)consume_packed_word_40fce2(object, nullptr);
    }
    add_to_u32_pair_40fc3b(
        object, consume_packed_word_40fce2(object, nullptr));
  }
}

std::uint16_t __fastcall consume_packed_word_40fce2(
    void* object, void*) noexcept {
  const auto low = static_cast<std::uint16_t>(
      increment_state_and_consume_byte_40fcb1(object));
  const auto high = static_cast<std::uint16_t>(
      increment_state_and_consume_byte_40fcb1(object));
  return static_cast<std::uint16_t>(low | static_cast<std::uint16_t>(high << 8U));
}

std::uint16_t __fastcall read_packed_adjacent_bytes_40fd9b(
    const void* object, void*, std::uint32_t index) noexcept {
  const auto high = static_cast<std::uint16_t>(
      byte_from_object_pointer_40fd82(object, index + 1U));
  const auto low = static_cast<std::uint16_t>(
      byte_from_object_pointer_40fd82(object, index));
  return static_cast<std::uint16_t>(low |
                                    static_cast<std::uint16_t>(high << 8U));
}

std::uint32_t __fastcall consume_two_packed_words_40fd1a(
    void* object, void*) noexcept {
  const auto low = static_cast<std::uint32_t>(
      consume_packed_word_40fce2(object, nullptr));
  const auto high = static_cast<std::uint32_t>(
      consume_packed_word_40fce2(object, nullptr));
  return low | (high << 16U);
}

std::uint32_t __fastcall read_two_packed_words_40fdda(
    const void* object, void*) noexcept {
  const auto high = static_cast<std::uint32_t>(
      read_packed_adjacent_bytes_40fd9b(object, nullptr, 1U));
  const auto low = static_cast<std::uint32_t>(
      read_packed_adjacent_bytes_40fd9b(object, nullptr, 0U));
  return low | (high << 16U);
}

std::uint32_t __fastcall select_packed_value_4183f7(
    void* object, void*, std::uint32_t selector) noexcept {
  const auto current = static_cast<std::uint32_t>(
      consume_packed_word_40fce2(object, nullptr));
  if (selector == 1U) return current;

  const bool mismatch = current != selector;
  if (selector == 4U) {
    return mismatch ? 0x80000000U
                    : consume_two_packed_words_40fd1a(object, nullptr);
  }
  if (selector == 5U) {
    if (mismatch) return 0x80000000U;
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
        scan_zero_and_advance_40fd4a(object)));
  }
  if (mismatch) return 0x00008000U;
  return static_cast<std::uint32_t>(
      consume_packed_word_40fce2(object, nullptr));
}

void __fastcall discard_packed_word_418c00(
    const void* object, void*) noexcept {
  (void)read_packed_adjacent_bytes_40fd9b(object, nullptr, 0U);
}

void __fastcall destroy_nested_records_42fa20(void* object, void*) noexcept {
  destroy_object_range_reverse_4814e0(
      static_cast<std::uint8_t*>(object) + 0x08U, 0x18U, 0x0c,
      &empty_object_destructor);
}

void __fastcall initialize_zero_rectangle_42fa40(void* object, void*) noexcept {
  (void)initialize_rectangle_42fa70(object, 0U, 0U, 0U, 0U, 0U, 0U, 0U);
}

void* __fastcall identity_nested_objects_451a07(void* object, void*) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(object);
  (void)pointer_self_45f710(bytes + 0x44U);
  (void)pointer_self_45f710(bytes + 0x46U);
  (void)pointer_self_45f710(bytes + 0x54U);
  (void)pointer_self_45f710(bytes + 0x1b86U);
  return object;
}

void* __fastcall initialize_layout_47b2b0(void* object, void*) noexcept {
  (void)initialize_layout_object_472b40(object);
  store_u32_field(object, 0U, 0x00487678U);
  return object;
}

void __fastcall set_low_four_bits_41a0c0(void* object, void*) noexcept {
  for (std::uint32_t bit = 0; bit < 4U; ++bit) {
    set_object_bit_41a07f(object, bit);
  }
}

void __fastcall clear_low_four_bits_41a0f3(void* object, void*) noexcept {
  for (std::uint32_t bit = 0; bit < 4U; ++bit) {
    clear_object_bit_41a058(object, bit);
  }
}

void* __fastcall initialize_text_layout_472d40(void* object, void*) noexcept {
  (void)initialize_text_layout_object_40e250(object);
  store_u32_field(object, 0x00U, 0x00487140U);
  store_u32_field(object, 0x2cU, 0x01000015U);
  store_u32_field(object, 0x34U, 0U);
  return object;
}

void* __fastcall initialize_text_layout_472d80(void* object, void*) noexcept {
  (void)initialize_text_layout_object_40e250(object);
  store_u32_field(object, 0x00U, 0x00487198U);
  store_u32_field(object, 0x2cU, 0x01000015U);
  store_u32_field(object, 0x34U, 0U);
  return object;
}

void* __fastcall initialize_native_object_47b3c0(void* object, void*) noexcept {
  (void)initialize_native_object_462765(object);
  store_u32_field(object, 0x00U, 0x004876f0U);
  store_u32_field(object, 0x0cU, 0U);
  store_u32_field(object, 0x10U, 0U);
  return object;
}

void* __fastcall initialize_composite_472e90(void* object, void*) noexcept {
  (void)initialize_vtable_40e3a0(object);
  (void)initialize_text_composite_472ed0(
      static_cast<std::uint8_t*>(object) + 0x0cU);
  store_u32_field(object, 0x38U, 0U);
  store_u32_field(object, 0x00U, 0x00487220U);
  return object;
}

void* __fastcall initialize_native_layout_41c3f0(void* object, void*) noexcept {
  (void)initialize_native_layout_object_463bad(object);
  store_u32_field(object, 0x00U, 0x00486668U);
  store_u32_field(object, 0x2cU, load_u32_field(object, 0x28U));
  store_u32_field(object, 0x34U, load_u32_field(object, 0x30U));
  return object;
}

void __fastcall store_indexed_ffffff_407dc4(
    void* object, void*, std::uint8_t index) noexcept {
  store_indexed_triplet_407d78(object, index, 0xffU, 0xffU, 0xffU);
}

void initialize_nested_global_44f9ef() noexcept {
  std::size_t byte_count = 0;
  auto* const object = differential_global_object_4b4250(byte_count);
  if (object != nullptr) {
    (void)identity_nested_objects_451a07(object, nullptr);
  }
}

void initialize_layout_global_4785e5() noexcept {
  std::size_t byte_count = 0;
  auto* const object = differential_global_object_4b6c78(byte_count);
  if (object != nullptr) {
    (void)initialize_layout_47b2b0(object, nullptr);
  }
}

void __fastcall copy_indexed_table_value_41004d(
    void* object, void*, std::uint32_t index, void* destination,
    std::uint32_t count) noexcept {
  const auto table =
      static_cast<std::uintptr_t>(load_u32_field(object, 0x1cU));
  const auto source = static_cast<std::uintptr_t>(load_u32_field(
      reinterpret_cast<const void*>(table + index * sizeof(std::uint32_t)),
      0U));
  (void)move_bytes_4807f0(destination, reinterpret_cast<const void*>(source),
                          count);
}

void __fastcall copy_to_indexed_table_value_410077(
    void* object, void*, std::uint32_t index, const void* source,
    std::uint32_t count) noexcept {
  const auto table =
      static_cast<std::uintptr_t>(load_u32_field(object, 0x1cU));
  const auto destination = static_cast<std::uintptr_t>(load_u32_field(
      reinterpret_cast<const void*>(table + index * sizeof(std::uint32_t)),
      0U));
  (void)move_bytes_4807f0(reinterpret_cast<void*>(destination), source, count);
}

void __fastcall store_nested_u32_472a10(
    void* object, void*, std::uint32_t value) noexcept {
  store_u32_472a30(static_cast<std::uint8_t*>(object) + 0x24U, value);
}

void* __fastcall initialize_render_block_472ff0(void* object, void*) noexcept {
  return initialize_render_block_4613f3(
      object, nullptr, 0U, 0U, 0U, 0x26U);
}

}  // namespace caocao::native
