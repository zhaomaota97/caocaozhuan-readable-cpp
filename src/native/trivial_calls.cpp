#include <caocao/native/trivial_calls.hpp>

#include <caocao/native/bitmap_surface.hpp>
#include <caocao/native/dialog_session.hpp>
#include <caocao/native/dialog_text.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/memory_copy.hpp>
#include <caocao/native/native_object.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/object_lifecycle.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstring>

namespace caocao::native {

namespace {

constexpr std::uintptr_t kNativeIdentityGlobal = 0x00497750U;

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
  empty_thiscall_trivial_object_destructor(object);
}

}  // namespace

void empty_thiscall_invoke_slot_1(const void* object, std::uint32_t argument) noexcept {
  (void)object;
  (void)argument;
}

void empty_thiscall_invoke_slot_2(const void* object) noexcept { (void)object; }
void empty_thiscall_trivial_object_destructor(const void* object) noexcept { (void)object; }
void empty_thiscall_invoke_slot_3(const void* object) noexcept { (void)object; }
void empty_thiscall_invoke_slot_4(const void* object) noexcept { (void)object; }
void empty_thiscall_invoke_slot_5(const void* object) noexcept { (void)object; }
void empty_thiscall_load_thread_file(const void* object) noexcept { (void)object; }
void empty_cdecl_invoke_slot_1() noexcept {}
std::uint8_t empty_cdecl_invoke_slot_2() noexcept {
  return read_global_byte_render_status_in_mode_two();
}
// The following native cleanup entries load a fixed object into ECX and call
// an empty thiscall. There are no arguments, return values or state changes.
void empty_cdecl_invoke_slot_3() noexcept {}
void empty_cdecl_invoke_slot_4() noexcept {}
void empty_cdecl_invoke_slot_5() noexcept {}
void empty_cdecl_invoke_default_step_slot_1() noexcept {}
void empty_cdecl_invoke_default_step_slot_2() noexcept {}
void empty_cdecl_invoke_slot_6() noexcept {}
void empty_cdecl_invoke_slot_7() noexcept { empty_cdecl_invoke_slot_9(); }
void empty_cdecl_destroy_default_selector() noexcept {}
void empty_cdecl_invoke_slot_8() noexcept {}
void empty_cdecl_invoke_slot_9() noexcept {}
void empty_cdecl_invoke_slot_10() noexcept { empty_cdecl_invoke_slot_12(); }
void empty_cdecl_invoke_slot_11() noexcept {}
void empty_cdecl_invoke_slot_12() noexcept {}
void empty_cdecl_invoke_slot_13() noexcept {}
void empty_cdecl_invoke_slot_14() noexcept {}
void empty_cdecl_invoke_slot_15() noexcept {}
void empty_cdecl_invoke_slot_16() noexcept {}
void empty_cdecl_invoke_slot_17() noexcept {}
void empty_cdecl_invoke_slot_18() noexcept {}
void empty_cdecl_invoke_slot_19() noexcept {}
void empty_cdecl_invoke_slot_20() noexcept {}
void empty_cdecl_invoke_slot_21() noexcept {}
void empty_cdecl_invoke_slot_22() noexcept { empty_cdecl_invoke_slot_23(); }
void empty_cdecl_invoke_slot_23() noexcept {}
void empty_cdecl_invoke_slot_24() noexcept {}
void empty_cdecl_invoke_slot_25() noexcept {}
void empty_cdecl_invoke_slot_26() noexcept {}
void empty_cdecl_invoke_slot_27() noexcept {}
void clear_global_invoke_slot_1() noexcept { clear_global_game_globals_slot_1(); }
void clear_global_invoke_slot_2() noexcept { clear_global_invoke_slot_1(); }
void clear_global_invoke_default_step_slot_1() noexcept { clear_global_game_globals_slot_2(); }
void clear_global_invoke_default_step_slot_2() noexcept { clear_global_game_globals_slot_3(); }
std::uint16_t discard_word() noexcept {
  return read_global_word();
}
void call_cleanup_invoke_slot_1() noexcept { empty_cdecl_invoke_slot_18(); }
void call_cleanup_invoke_slot_2() noexcept { empty_cdecl_invoke_slot_20(); }
void call_cleanup_invoke_slot_3() noexcept { empty_cdecl_invoke_slot_21(); }
void call_cleanup_invoke_slot_4() noexcept { empty_cdecl_invoke_slot_19(); }
void initialize_global_invoke_default_step() noexcept {
  initialize_global_pair();
}

void identity_global_invoke_slot_1() noexcept {
  identity_global_invoke_slot_2();
}

void identity_global_invoke_slot_2() noexcept {
  static std::uint8_t object_identity_global = 0;
  auto* const object = native_image_is_mapped()
                           ? reinterpret_cast<void*>(kNativeIdentityGlobal)
                           : &object_identity_global;
  (void)identity_identity_global(object);
}

void* identity_identity_global(void* object) noexcept { return object; }

void* initialize_byte_10(void* object) noexcept {
  static_cast<std::uint8_t*>(object)[0x10] = 0;
  return object;
}

void initialize_global_invoke_slot_1() noexcept {
  clear_global_byte_initialize_global_slot_1();
}
void initialize_global_invoke_slot_2() noexcept {
  initialize_global_invoke_slot_1();
}
void initialize_global_invoke_slot_3() noexcept {
  clear_global_byte_initialize_global_slot_2();
}
void initialize_global_invoke_slot_4() noexcept {
  initialize_global_invoke_slot_3();
}
void initialize_global_invoke_slot_5() noexcept {
  clear_global_byte_initialize_global_slot_3();
}
void initialize_global_invoke_slot_6() noexcept {
  initialize_global_invoke_slot_5();
}
void initialize_global_invoke_slot_7() noexcept {
  clear_global_byte_initialize_global_slot_4();
}
void initialize_global_invoke_slot_8() noexcept {
  initialize_global_invoke_slot_7();
}
void initialize_global_invoke_slot_9() noexcept {
  clear_global_byte_initialize_global_slot_5();
}
void initialize_global_invoke_slot_10() noexcept {
  initialize_global_invoke_slot_9();
}
void initialize_global_invoke_slot_11() noexcept {
  clear_global_byte_initialize_global_slot_6();
}
void initialize_global_invoke_slot_12() noexcept {
  initialize_global_invoke_slot_11();
}
void initialize_global_invoke_slot_13() noexcept {
  clear_global_byte_initialize_global_slot_7();
}
void initialize_global_invoke_slot_14() noexcept {
  initialize_global_invoke_slot_13();
}
void initialize_global_invoke_slot_15() noexcept {
  clear_global_byte_initialize_global_slot_8();
}
void initialize_global_invoke_slot_16() noexcept {
  initialize_global_invoke_slot_15();
}
void initialize_global_invoke_slot_17() noexcept {
  clear_global_byte_initialize_global_slot_9();
}
void initialize_global_invoke_slot_18() noexcept {
  initialize_global_invoke_slot_17();
}
void initialize_global_invoke_slot_19() noexcept {
  clear_global_byte_initialize_global_slot_10();
}
void initialize_global_invoke_slot_20() noexcept {
  initialize_global_invoke_slot_19();
}

std::uint32_t constant_invoke_slot_1(const void* object) noexcept {
  (void)object;
  return 1;
}

std::uint32_t constant_invoke_slot_2(const void* object) noexcept {
  (void)object;
  return 5;
}

std::uint32_t constant_invoke_slot_3(const void* object,
                              std::uint32_t argument) noexcept {
  (void)object;
  (void)argument;
  return 1;
}

std::uint32_t constant_invoke_slot_4(const void* object) noexcept {
  (void)object;
  return 1;
}

std::uint32_t constant_invoke_slot_5() noexcept { return 2; }
std::uint32_t constant_invoke_slot_6() noexcept { return 8; }
std::uint32_t select_zero_action_and_return_seven() noexcept {
  (void)set_dialog_action_word(0);
  return 7;
}
std::uint32_t clear_flag_in_mode_three_and_return_one() noexcept {
  if (configuration_byte_is_three()) {
    set_flag_word(0U);
  }
  return 1U;
}
std::uint32_t constant_invoke_slot_7() noexcept { return 1; }
std::uint8_t constant_invoke_slot_8() noexcept { return 5; }

std::uint32_t ignored_return_finalize_dialog_message(const void* object,
                                    std::uint32_t argument0,
                                    std::uint32_t argument1,
                                    std::uint32_t argument2) noexcept {
  (void)object;
  (void)argument0;
  (void)argument1;
  (void)argument2;
  return 0;
}

std::uint32_t constant_invoke_slot_9() noexcept { return 1; }
std::uint32_t constant_block_slice_offset() noexcept { return 0; }
std::uint32_t constant_invoke_slot_10() noexcept { return 0; }

std::uint32_t ignored_return_block_slice_offset(std::uint32_t argument0,
                                    std::uint32_t argument1) noexcept {
  (void)argument0;
  (void)argument1;
  return 0;
}

void __fastcall destroy_surface_default_destroy_surface_slot_2(void* surface, void*) noexcept {
  destroy_surface_default_destroy_surface_slot_1(surface);
}

std::uint32_t __fastcall detach_and_destroy_surface(
    void* surface, void*) noexcept {
  const auto detached = load_u32_field(surface, 0x10U);
  store_u32_field(surface, 0x10U, 0U);
  destroy_surface_default_destroy_surface_slot_1(surface);
  return detached;
}

void* __fastcall initialize_stride_blocks(
    void* object, void*, std::uint32_t width,
    std::uint32_t height) noexcept {
  (void)initialize_seven_dwords(object);
  store_u32_field(object, 0x24U, width * 0x30U);
  store_u32_field(object, 0x28U, height * 0x30U);
  store_u32_field(object, 0x20U, 0U);
  return object;
}

void __fastcall reset_nested_u32_cursor(
    void* object, void*) noexcept {
  const auto result = nested_indexed_u32(object);
  store_u32_field(object, 0x08U, 0U);
  store_u32_field(object, 0x0cU,
                  load_u32_field(object, 0x20U) + result);
}

void __fastcall read_sequence_words(
    void* object, void*, std::int32_t word_count) noexcept {
  reset_nested_u32_cursor(object, nullptr);
  (void)consume_packed_word(object, nullptr);
  for (std::int32_t index = 0; index < word_count; ++index) {
    if (load_u32_field(object, 0x34U) != 0U) {
      (void)consume_packed_word(object, nullptr);
    }
    add_to_u32_pair(
        object, consume_packed_word(object, nullptr));
  }
}

std::uint16_t __fastcall consume_packed_word(
    void* object, void*) noexcept {
  const auto low = static_cast<std::uint16_t>(
      increment_state_and_consume_byte(object));
  const auto high = static_cast<std::uint16_t>(
      increment_state_and_consume_byte(object));
  return static_cast<std::uint16_t>(low | static_cast<std::uint16_t>(high << 8U));
}

std::uint16_t __fastcall read_packed_adjacent_bytes(
    const void* object, void*, std::uint32_t index) noexcept {
  const auto high = static_cast<std::uint16_t>(
      byte_from_object_pointer(object, index + 1U));
  const auto low = static_cast<std::uint16_t>(
      byte_from_object_pointer(object, index));
  return static_cast<std::uint16_t>(low |
                                    static_cast<std::uint16_t>(high << 8U));
}

std::uint32_t __fastcall consume_two_packed_words(
    void* object, void*) noexcept {
  const auto low = static_cast<std::uint32_t>(
      consume_packed_word(object, nullptr));
  const auto high = static_cast<std::uint32_t>(
      consume_packed_word(object, nullptr));
  return low | (high << 16U);
}

std::uint32_t __fastcall read_two_packed_words(
    const void* object, void*) noexcept {
  const auto high = static_cast<std::uint32_t>(
      read_packed_adjacent_bytes(object, nullptr, 1U));
  const auto low = static_cast<std::uint32_t>(
      read_packed_adjacent_bytes(object, nullptr, 0U));
  return low | (high << 16U);
}

std::uint32_t __fastcall select_packed_value(
    void* object, void*, std::uint32_t selector) noexcept {
  const auto current = static_cast<std::uint32_t>(
      consume_packed_word(object, nullptr));
  if (selector == 1U) return current;

  const bool mismatch = current != selector;
  if (selector == 4U) {
    return mismatch ? 0x80000000U
                    : consume_two_packed_words(object, nullptr);
  }
  if (selector == 5U) {
    if (mismatch) return 0x80000000U;
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
        scan_zero_and_advance(object)));
  }
  if (mismatch) return 0x00008000U;
  return static_cast<std::uint32_t>(
      consume_packed_word(object, nullptr));
}

std::uint16_t __fastcall read_first_packed_word(
    const void* object, void*) noexcept {
  return read_packed_adjacent_bytes(object, nullptr, 0U);
}

void __fastcall destroy_nested_records(void* object, void*) noexcept {
  destroy_object_range_reverse_default_destroy_action_objects(
      static_cast<std::uint8_t*>(object) + 0x08U, 0x18U, 0x0c,
      &empty_object_destructor);
}

void __fastcall initialize_zero_rectangle(void* object, void*) noexcept {
  (void)initialize_rectangle_initialize_zero_rectangle(object, 0U, 0U, 0U, 0U, 0U, 0U, 0U);
}

void* __fastcall identity_nested_objects(void* object, void*) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(object);
  (void)pointer_self(bytes + 0x44U);
  (void)pointer_self(bytes + 0x46U);
  (void)pointer_self(bytes + 0x54U);
  (void)pointer_self(bytes + 0x1b86U);
  return object;
}

void* __fastcall initialize_layout(void* object, void*) noexcept {
  (void)initialize_layout_object_construct_layout_render_composite(object);
  store_u32_field(object, 0U, 0x00487678U);
  return object;
}

void __fastcall set_low_four_bits(void* object, void*) noexcept {
  for (std::uint32_t bit = 0; bit < 4U; ++bit) {
    set_object_bit(object, bit);
  }
}

void __fastcall clear_low_four_bits(void* object, void*) noexcept {
  for (std::uint32_t bit = 0; bit < 4U; ++bit) {
    clear_object_bit(object, bit);
  }
}

void* __fastcall initialize_text_layout_construct_nested_text_layout_slot_1(void* object, void*) noexcept {
  (void)initialize_text_layout_object_initialize_text_layout(object);
  store_u32_field(object, 0x00U, 0x00487140U);
  store_u32_field(object, 0x2cU, 0x01000015U);
  store_u32_field(object, 0x34U, 0U);
  return object;
}

void* __fastcall initialize_text_layout_construct_nested_text_layout_slot_2(void* object, void*) noexcept {
  (void)initialize_text_layout_object_initialize_text_layout(object);
  store_u32_field(object, 0x00U, 0x00487198U);
  store_u32_field(object, 0x2cU, 0x01000015U);
  store_u32_field(object, 0x34U, 0U);
  return object;
}

void* __fastcall initialize_native_object_initialize_surface_composite(void* object, void*) noexcept {
  (void)initialize_native_object_initialize_text_object(object);
  store_u32_field(object, 0x00U, 0x004876f0U);
  store_u32_field(object, 0x0cU, 0U);
  store_u32_field(object, 0x10U, 0U);
  return object;
}

void* __fastcall initialize_composite(void* object, void*) noexcept {
  (void)initialize_vtable_construct_text_layout_pair(object);
  (void)initialize_text_composite_default_construct_text(
      static_cast<std::uint8_t*>(object) + 0x0cU);
  store_u32_field(object, 0x38U, 0U);
  store_u32_field(object, 0x00U, 0x00487220U);
  return object;
}

void* __fastcall initialize_native_layout(void* object, void*) noexcept {
  (void)initialize_native_layout_object(object);
  store_u32_field(object, 0x00U, 0x00486668U);
  store_u32_field(object, 0x2cU, load_u32_field(object, 0x28U));
  store_u32_field(object, 0x34U, load_u32_field(object, 0x30U));
  return object;
}

void __fastcall store_indexed(
    void* object, void*, std::uint8_t index) noexcept {
  store_indexed_triplet_default_store(object, index, 0xffU, 0xffU, 0xffU);
}

void initialize_nested_global() noexcept {
  std::size_t byte_count = 0;
  auto* const object = differential_global_object_default_camera(byte_count);
  if (object != nullptr) {
    (void)identity_nested_objects(object, nullptr);
  }
}

void initialize_layout_global() noexcept {
  std::size_t byte_count = 0;
  auto* const object = differential_global_object_default_refresh_fixed_object(byte_count);
  if (object != nullptr) {
    (void)initialize_layout(object, nullptr);
  }
}

void __fastcall copy_indexed_table_value(
    void* object, void*, std::uint32_t index, void* destination,
    std::uint32_t count) noexcept {
  const auto table =
      static_cast<std::uintptr_t>(load_u32_field(object, 0x1cU));
  const auto source = static_cast<std::uintptr_t>(load_u32_field(
      reinterpret_cast<const void*>(table + index * sizeof(std::uint32_t)),
      0U));
  (void)move_bytes_notice_record_text_dependencies(destination, reinterpret_cast<const void*>(source),
                          count);
}

void __fastcall copy_to_indexed_table_value(
    void* object, void*, std::uint32_t index, const void* source,
    std::uint32_t count) noexcept {
  const auto table =
      static_cast<std::uintptr_t>(load_u32_field(object, 0x1cU));
  const auto destination = static_cast<std::uintptr_t>(load_u32_field(
      reinterpret_cast<const void*>(table + index * sizeof(std::uint32_t)),
      0U));
  (void)move_bytes_notice_record_text_dependencies(reinterpret_cast<void*>(destination), source, count);
}

void __fastcall store_nested_u32(
    void* object, void*, std::uint32_t value) noexcept {
  store_u32_default_store_slot_2(static_cast<std::uint8_t*>(object) + 0x24U, value);
}

void* __fastcall initialize_render_block_construct_layout_render_composite(void* object, void*) noexcept {
  return initialize_render_block_default_initialize_block(
      object, nullptr, 0U, 0U, 0U, 0x26U);
}

}  // namespace caocao::native
