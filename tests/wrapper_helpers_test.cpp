#include <caocao/native/game_globals.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <source_location>
#include <utility>

namespace {

template <std::size_t Size>
std::uint32_t load_u32(const std::array<std::uint8_t, Size>& object,
                       std::size_t offset) {
  std::uint32_t value = 0;
  std::memcpy(&value, object.data() + offset, sizeof(value));
  return value;
}

void expect_equal(std::uint32_t actual, std::uint32_t expected,
                  const std::source_location& location =
                      std::source_location::current()) {
  if (actual != expected) {
    std::cerr << location.line() << std::endl << expected << std::endl
              << actual << std::endl;
    std::abort();
  }
}

void expect_byte(const std::array<std::uint8_t, 0x4000>& object,
                 std::size_t offset, std::uint8_t expected,
                 const std::source_location& location =
                     std::source_location::current()) {
  if (object[offset] != expected) {
    std::cerr << location.line() << std::endl << offset << std::endl
              << static_cast<unsigned>(expected) << std::endl
              << static_cast<unsigned>(object[offset]) << std::endl;
    std::abort();
  }
}

std::uint32_t callback_count_main_slot_1 = 0;
std::uint32_t callback_count_main_slot_2 = 0;
std::uint32_t callback_count_main_slot_3 = 0;
std::uint32_t callback_count_main_slot_4 = 0;
std::uint32_t decrement_callback_count = 0;
std::uint32_t decrement_callback_field = 0;
std::uint32_t store_callback_argument = 0;
std::uint32_t store_callback_field = 0;
std::uint32_t forward_special_calls = 0;
std::uint32_t forward_fallback_calls = 0;
std::uint32_t forward_special_argument = 0;
std::uint32_t forward_nested_message = 0;
std::uint32_t forward_nested_wparam = 0;
std::uint32_t forward_nested_lparam = 0;
std::uint32_t forward_fallback_first = 0;
std::uint32_t forward_fallback_second = 0;
std::uint32_t forward_fallback_third = 0;
std::uint32_t forward_special_return = 0;
std::uint32_t forward_fallback_return = 0;
std::uint32_t generic_noargs_value = 0;
std::uint32_t generic_pointer_value = 0;
std::uint32_t generic_word_value = 0;
std::uint32_t direct_word_argument = 0;
std::uint32_t direct_wordx2_first = 0;
std::uint32_t direct_wordx2_second = 0;

void callback_main_slot_1() noexcept { ++callback_count_main_slot_1; }
void callback_main_slot_2() noexcept { ++callback_count_main_slot_2; }
void callback_invoke_slot_2() noexcept { ++callback_count_main_slot_3; }
void callback_main_slot_3() noexcept { ++callback_count_main_slot_4; }
std::uint8_t fold_ascii_main(std::uint8_t value) noexcept {
  return static_cast<std::uint8_t>(
      value >= 0x41U && value <= 0x5aU ? value + 0x20U : value);
}

#if defined(_M_IX86)
__declspec(naked) void store_argument_38() {
  __asm {
    mov eax, dword ptr [esp + 4]
    mov dword ptr [ecx + 0x38], eax
    ret 4
  }
}

__declspec(naked) void record_vtable_04_args3() {
  __asm {
    mov eax, dword ptr [esp + 4]
    add eax, dword ptr [esp + 8]
    add eax, dword ptr [esp + 12]
    mov dword ptr [ecx + 0x40], eax
    ret 12
  }
}

__declspec(naked) void record_vtable_10() {
  __asm {
    mov dword ptr [ecx + 0x3c], 0x11223344
    ret
  }
}

__declspec(naked) void record_vtable_18() {
  __asm {
    mov eax, dword ptr [esp + 4]
    mov dword ptr [ecx + 0x44], eax
    ret 4
  }
}

__declspec(naked) void record_generic_noargs() {
  __asm {
    mov dword ptr [generic_noargs_value], 0x28a8
    ret
  }
}

__declspec(naked) void record_generic_pointer() {
  __asm {
    mov eax, dword ptr [esp + 4]
    mov dword ptr [generic_pointer_value], eax
    ret 4
  }
}

__declspec(naked) void record_generic_word() {
  __asm {
    mov eax, dword ptr [esp + 4]
    mov dword ptr [generic_word_value], eax
    ret 4
  }
}

__declspec(naked) void record_direct_word() {
  __asm {
    mov eax, dword ptr [esp + 4]
    mov dword ptr [direct_word_argument], eax
    ret 4
  }
}

__declspec(naked) void record_direct_wordx2() {
  __asm {
    mov eax, dword ptr [esp + 4]
    mov dword ptr [direct_wordx2_first], eax
    mov eax, dword ptr [esp + 8]
    mov dword ptr [direct_wordx2_second], eax
    ret 8
  }
}

__declspec(naked) void record_decrement_callback() {
  __asm {
    inc dword ptr [decrement_callback_count]
    mov eax, dword ptr [ecx + 0x20]
    mov dword ptr [decrement_callback_field], eax
    mov dword ptr [ecx + 0x20], 0xdeadbeef
    ret
  }
}

__declspec(naked) void record_store_callback() {
  __asm {
    inc dword ptr [decrement_callback_count]
    mov eax, dword ptr [esp + 4]
    mov dword ptr [store_callback_argument], eax
    mov eax, dword ptr [ecx + 0x1c]
    mov dword ptr [store_callback_field], eax
    mov dword ptr [ecx + 0x1c], 0xcafebabe
    ret 4
  }
}

__declspec(naked) std::uint32_t record_forward_special() {
  __asm {
    inc dword ptr [forward_special_calls]
    mov eax, dword ptr [esp + 4]
    mov dword ptr [forward_special_argument], eax
    mov eax, dword ptr [forward_special_return]
    ret 4
  }
}

__declspec(naked) std::uint32_t record_forward_nested() {
  __asm {
    inc dword ptr [forward_special_calls]
    mov eax, dword ptr [esp + 4]
    mov dword ptr [forward_special_argument], eax
    mov eax, dword ptr [esp + 8]
    mov dword ptr [forward_nested_message], eax
    mov eax, dword ptr [esp + 12]
    mov dword ptr [forward_nested_wparam], eax
    mov eax, dword ptr [esp + 16]
    mov dword ptr [forward_nested_lparam], eax
    mov eax, dword ptr [forward_special_return]
    ret 16
  }
}

__declspec(naked) std::uint32_t record_forward_fallback() {
  __asm {
    inc dword ptr [forward_fallback_calls]
    mov eax, dword ptr [esp + 4]
    mov dword ptr [forward_fallback_first], eax
    mov eax, dword ptr [esp + 8]
    mov dword ptr [forward_fallback_second], eax
    mov eax, dword ptr [esp + 12]
    mov dword ptr [forward_fallback_third], eax
    mov eax, dword ptr [forward_fallback_return]
    ret 12
  }
}
#else
void store_argument_38(void* object, std::uint32_t argument) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + 0x38, &argument,
              sizeof(argument));
}

void record_vtable_04_args3(
    void* object, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  const auto value = first + second + third;
  std::memcpy(static_cast<std::uint8_t*>(object) + 0x40, &value,
              sizeof(value));
}

void record_vtable_10(void* object) noexcept {
  constexpr std::uint32_t value = 0x11223344U;
  std::memcpy(static_cast<std::uint8_t*>(object) + 0x3c, &value,
              sizeof(value));
}

void record_vtable_18(void* object, void* argument) noexcept {
  const auto value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(argument));
  std::memcpy(static_cast<std::uint8_t*>(object) + 0x44, &value,
              sizeof(value));
}

void record_generic_noargs(void*) noexcept {
  generic_noargs_value = 0x28a8U;
}

void record_generic_pointer(void*, void* argument) noexcept {
  generic_pointer_value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(argument));
}

void record_generic_word(void*, std::uint32_t argument) noexcept {
  generic_word_value = argument;
}

void record_direct_word(void*, std::uint32_t argument) noexcept {
  direct_word_argument = argument;
}

void record_direct_wordx2(
    void*, std::uint32_t first, std::uint32_t second) noexcept {
  direct_wordx2_first = first;
  direct_wordx2_second = second;
}

void record_decrement_callback(void* object) noexcept {
  ++decrement_callback_count;
  std::memcpy(&decrement_callback_field,
              static_cast<std::uint8_t*>(object) + 0x20,
              sizeof(decrement_callback_field));
  constexpr std::uint32_t value = 0xdeadbeefU;
  std::memcpy(static_cast<std::uint8_t*>(object) + 0x20, &value,
              sizeof(value));
}

void record_store_callback(void* object, std::uint32_t argument) noexcept {
  ++decrement_callback_count;
  store_callback_argument = argument;
  std::memcpy(&store_callback_field,
              static_cast<std::uint8_t*>(object) + 0x1c,
              sizeof(store_callback_field));
  constexpr std::uint32_t value = 0xcafebabeU;
  std::memcpy(static_cast<std::uint8_t*>(object) + 0x1c, &value,
              sizeof(value));
}

std::uint32_t record_forward_special(
    void*, std::uint32_t argument) noexcept {
  ++forward_special_calls;
  forward_special_argument = argument;
  return forward_special_return;
}

std::uint32_t record_forward_nested(
    void*, std::uint32_t target, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept {
  ++forward_special_calls;
  forward_special_argument = target;
  forward_nested_message = message;
  forward_nested_wparam = wparam;
  forward_nested_lparam = lparam;
  return forward_special_return;
}

std::uint32_t record_forward_fallback(
    void*, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  ++forward_fallback_calls;
  forward_fallback_first = first;
  forward_fallback_second = second;
  forward_fallback_third = third;
  return forward_fallback_return;
}
#endif

}  // namespace

int main() {
  using namespace caocao::native;

  set_native_image_mapped(false);
  auto* owned_handle = fixed_owned_handle();
  if (reinterpret_cast<std::uintptr_t>(owned_handle) == 0x004AE4BCU) {
    std::abort();
  }
  *owned_handle = 0x11223344U;
  clear_global_game_globals_slot_3();
  expect_equal(*owned_handle, 0U);
  clear_global_game_globals_slot_1();
  clear_global_game_globals_slot_2();
  const auto cleared_globals = global_state_snapshot();
  expect_equal(cleared_globals.value_system_global_predicate, 0U);
  expect_equal(cleared_globals.value_global_state_snapshot_slot_10, 0U);
  expect_equal(cleared_globals.value_global_state_snapshot_slot_11, 0U);
  clear_global_byte_initialize_global_slot_1();
  clear_global_byte_initialize_global_slot_2();
  clear_global_byte_initialize_global_slot_3();
  clear_global_byte_initialize_global_slot_4();
  clear_global_byte_initialize_global_slot_5();
  clear_global_byte_initialize_global_slot_6();
  clear_global_byte_initialize_global_slot_7();
  clear_global_byte_initialize_global_slot_8();
  clear_global_byte_initialize_global_slot_9();
  clear_global_byte_initialize_global_slot_10();
  const auto initialized_globals = global_state_snapshot();
  expect_equal(initialized_globals.value_global_state_snapshot_slot_16, 0U);
  expect_equal(initialized_globals.value_global_state_snapshot_slot_17, 0U);
  expect_equal(initialized_globals.value_global_state_snapshot_slot_19, 0U);
  expect_equal(initialized_globals.value_global_state_snapshot_slot_20, 0U);
  expect_equal(initialized_globals.value_global_state_snapshot_slot_21, 0U);
  expect_equal(initialized_globals.value_global_state_snapshot_slot_22, 0U);
  expect_equal(initialized_globals.value_global_state_snapshot_slot_23, 0U);
  expect_equal(initialized_globals.value_global_state_snapshot_slot_24, 0U);
  expect_equal(initialized_globals.value_global_state_snapshot_slot_25, 0U);
  expect_equal(initialized_globals.value_global_state_snapshot_slot_26, 0U);

#if !defined(_M_IX86)
  auto* native_handle_page = static_cast<std::uint8_t*>(::VirtualAlloc(
      reinterpret_cast<void*>(0x004AE000U), 0x1000U,
      MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE));
  if (native_handle_page == nullptr) std::abort();
  set_native_image_mapped(true);
  owned_handle = fixed_owned_handle();
  expect_equal(static_cast<std::uint32_t>(
                   reinterpret_cast<std::uintptr_t>(owned_handle)),
               0x004AE4BCU);
  *owned_handle = 0x55667788U;
  clear_global_game_globals_slot_3();
  expect_equal(*owned_handle, 0U);
  set_native_image_mapped(false);
  if (::VirtualFree(native_handle_page, 0, MEM_RELEASE) == 0) {
    std::abort();
  }
#endif

  alignas(4) std::array<std::uint8_t, 0x4000> object{};

  object.fill(0xcc);
  if (clear_six_stride_and_return(object.data()) != object.data()) {
    std::abort();
  }
  expect_equal(load_u32(object, 0x00), 0);
  expect_equal(load_u32(object, 0x18), 0);
  expect_equal(load_u32(object, 0x30), 0);
  expect_equal(load_u32(object, 0x48), 0);
  expect_equal(load_u32(object, 0x60), 0);
  expect_byte(object, 0x78, 0);
  expect_byte(object, 0x79, 0xcc);

  set_differential_fixed_six_stride_value(0x004b6930U, 0x11223344U);
  clear_fixed_six_stride_main_slot_1();
  for (const std::uint8_t byte : fixed_six_stride_state_snapshot()) {
    if (byte != 0) std::abort();
  }

  set_differential_fixed_six_stride_value(0x004b6990U, 0x55667788U);
  (void)clear_fixed_six_stride_main_slot_2();
  for (const std::uint8_t byte : fixed_six_stride_state_snapshot()) {
    if (byte != 0) std::abort();
  }

  object.fill(0xcc);
  if (identity_and_return(object.data()) != object.data()) {
    std::abort();
  }
  expect_byte(object, 0, 0xcc);
  expect_byte(object, 0x3fff, 0xcc);

  object.fill(0xcc);
  if (clear_first_u32_and_return(object.data()) != object.data()) {
    std::abort();
  }
  expect_equal(load_u32(object, 0), 0);
  expect_equal(load_u32(object, 4), 0xccccccccU);

  object.fill(0xcc);
  if (identity_offset_four_and_return(object.data()) != object.data()) {
    std::abort();
  }
  expect_byte(object, 0, 0xcc);
  expect_byte(object, 4, 0xcc);

  object.fill(0xcc);
  if (identity_offset_2cb_and_return(object.data()) != object.data()) {
    std::abort();
  }
  expect_byte(object, 0x2cb, 0xcc);

  object.fill(0xcc);
  if (identity_offset_425_and_return(object.data()) != object.data()) {
    std::abort();
  }
  expect_byte(object, 0x425, 0xcc);

  object.fill(0xcc);
  fixed_identity_main_slot_1();
  fixed_identity_main_slot_2();
  fixed_identity_main_slot_3();
  fixed_identity_main_slot_4();
  expect_byte(object, 0, 0xcc);
  expect_byte(object, 0x3fff, 0xcc);

  object.fill(0xcc);
  if (set_word_ffff_and_clear_byte(object.data()) != object.data()) {
    std::abort();
  }
  expect_byte(object, 0, 0xff);
  expect_byte(object, 1, 0xff);
  expect_byte(object, 2, 0xcc);
  expect_byte(object, 8, 0);
  expect_byte(object, 9, 0xcc);

  object.fill(0xcc);
  expect_equal(query_word_bit_default_query_secondary_identity(object.data(), 0x1234), 0U);
  expect_equal(query_word_bit_default_query_unit_identity(object.data(), 0x5678), 0U);
  expect_byte(object, 0x3d04, 0xcc);
  expect_byte(object, 0x3d08, 0xcc);

  expect_equal(small_record_entry(0), 0x004a1140U);
  expect_equal(small_record_entry(0x67), 0x004a1140U + 0x67U * 0x19U);
  expect_equal(small_record_entry(0x68), 0);
  expect_equal(small_record_entry(0x167), 0);

  seed_differential_wrapper_global_state(0x0042b401U);
  clear_fixed_u32_invoke_default_step_slot_1();
  auto globals = wrapper_global_state_snapshot();
  for (const std::uint8_t byte : globals.state_wrapper_global_snapshot_slot_1) expect_equal(byte, 0);

  seed_differential_wrapper_global_state(0x0042b440U);
  clear_fixed_u32_invoke_default_step_slot_2();
  globals = wrapper_global_state_snapshot();
  for (const std::uint8_t byte : globals.state_wrapper_global_snapshot_slot_2) expect_equal(byte, 0);

  seed_differential_wrapper_global_state(0x0047435fU);
  initialize_fixed_window();
  globals = wrapper_global_state_snapshot();
  expect_equal(load_u32(globals.window_state, 0x00), 1);
  expect_equal(load_u32(globals.window_state, 0x04), 0xffffffffU);
  expect_equal(globals.window_state[0x08], 0x44);
  expect_equal(globals.window_state[0x09],
               static_cast<std::uint8_t>(9U * 13U + 0x41U));
  expect_equal(load_u32(globals.window_state, 0x0c), 0);
  expect_equal(load_u32(globals.window_state, 0x10), 0);
  expect_equal(load_u32(globals.window_state, 0x20), 0xffffU);
  expect_equal(globals.window_state[0x22], 0);
  expect_equal(globals.window_state[0x23], 0);

  seed_differential_wrapper_global_state(0x0045f89eU);
  initialize_fixed_fields();
  globals = wrapper_global_state_snapshot();
  expect_equal(load_u32(globals.field_state, 0x00), 0);
  expect_equal(load_u32(globals.field_state, 0x04), 0);
  expect_equal(load_u32(globals.field_state, 0x08), 1);

  object.fill(0);
  const std::uint32_t initial_value = 0xaabbccddU;
  std::memcpy(object.data(), &initial_value, sizeof(initial_value));
  exchange_u32(object.data(), 0x11223344U);
  expect_equal(load_u32(object, 0), 0x11223344U);

  alignas(4) std::array<std::uint8_t, 0x40> vtable{};
  const auto method = reinterpret_cast<std::uintptr_t>(&store_argument_38);
  std::memcpy(vtable.data() + 0x38, &method, sizeof(method));
  const auto vtable_address = reinterpret_cast<std::uintptr_t>(vtable.data());
  std::memcpy(object.data(), &vtable_address, sizeof(vtable_address));
  dispatch_vtable_38(object.data(), 0x89abcdefU);
  expect_equal(load_u32(object, 0x38), 0x89abcdefU);

  const auto method04 = reinterpret_cast<std::uintptr_t>(
      &record_vtable_04_args3);
  std::memcpy(vtable.data() + 0x04, &method04, sizeof(method04));
  dispatch_vtable_04_args3(
      object.data(), 0x11223344U, 0x01020304U, 0x00000005U);
  expect_equal(load_u32(object, 0x40), 0x1224364dU);

  const auto method10 = reinterpret_cast<std::uintptr_t>(&record_vtable_10);
  std::memcpy(vtable.data() + 0x10, &method10, sizeof(method10));
  dispatch_vtable_10(object.data());
  expect_equal(load_u32(object, 0x38), 1U);
  expect_equal(load_u32(object, 0x3c), 0x11223344U);

  const auto method18 = reinterpret_cast<std::uintptr_t>(&record_vtable_18);
  std::memcpy(vtable.data() + 0x18, &method18, sizeof(method18));
  void* const argument = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(0xaabbccddU));
  dispatch_vtable_18_pointer(object.data(), argument);
  expect_equal(load_u32(object, 0x44), 0xaabbccddU);

  const auto method28 = reinterpret_cast<std::uintptr_t>(
      &record_generic_noargs);
  const auto method2c = reinterpret_cast<std::uintptr_t>(
      &record_generic_pointer);
  const auto method30 = reinterpret_cast<std::uintptr_t>(
      &record_generic_word);
  std::memcpy(vtable.data() + 0x28, &method28, sizeof(method28));
  std::memcpy(vtable.data() + 0x2c, &method2c, sizeof(method2c));
  std::memcpy(vtable.data() + 0x30, &method30, sizeof(method30));
  dispatch_vtable_noargs_at(object.data(), 0x28U);
  expect_equal(generic_noargs_value, 0x28a8U);
  dispatch_vtable_pointer_at(object.data(), 0x2cU, argument);
  expect_equal(generic_pointer_value, 0xaabbccddU);
  dispatch_vtable_u32_at(object.data(), 0x30U, 0x55667788U);
  expect_equal(generic_word_value, 0x55667788U);

  invoke_thiscall_u32_at(
      reinterpret_cast<std::uintptr_t>(&record_direct_word), object.data(),
      0x13579bdfU);
  expect_equal(direct_word_argument, 0x13579bdfU);
  invoke_thiscall_u32x2_at(
      reinterpret_cast<std::uintptr_t>(&record_direct_wordx2), object.data(),
      0x2468ace0U, 0x0f1e2d3cU);
  expect_equal(direct_wordx2_first, 0x2468ace0U);
  expect_equal(direct_wordx2_second, 0x0f1e2d3cU);

  const auto forward_special_method = reinterpret_cast<std::uintptr_t>(
      &record_forward_special);
  const auto forward_fallback_method = reinterpret_cast<std::uintptr_t>(
      &record_forward_fallback);
  std::memcpy(vtable.data() + 0x08, &forward_special_method,
              sizeof(forward_special_method));
  std::memcpy(vtable.data() + 0x04, &forward_fallback_method,
              sizeof(forward_fallback_method));
  const auto forward_table = reinterpret_cast<std::uintptr_t>(vtable.data());
  std::memcpy(object.data(), &forward_table, sizeof(forward_table));

  forward_special_calls = 0;
  forward_fallback_calls = 0;
  forward_special_return = 0x11223344U;
  forward_fallback_return = 0x55667788U;
  expect_equal(forward_window_message(
                   object.data(), 0x14U, 0xaabbccddU, 0x01020304U),
               0x11223344U);
  expect_equal(forward_special_calls, 1U);
  expect_equal(forward_fallback_calls, 0U);
  expect_equal(forward_special_argument, 0xaabbccddU);

  forward_special_calls = 0;
  forward_fallback_calls = 0;
  forward_special_return = 0;
  forward_fallback_return = 0x55667788U;
  expect_equal(forward_window_message(
                   object.data(), 0x14U, 0xaabbccddU, 0x01020304U),
               0x55667788U);
  expect_equal(forward_special_calls, 1U);
  expect_equal(forward_fallback_calls, 1U);
  expect_equal(forward_fallback_first, 0x14U);
  expect_equal(forward_fallback_second, 0xaabbccddU);
  expect_equal(forward_fallback_third, 0x01020304U);

  forward_special_calls = 0;
  forward_fallback_calls = 0;
  forward_special_return = 0xffffffffU;
  forward_fallback_return = 0x99aabbccU;
  expect_equal(forward_window_message(
                   object.data(), 0x20U, 0x12345678U, 0x9abcdef0U),
               0x99aabbccU);
  expect_equal(forward_special_calls, 0U);
  expect_equal(forward_fallback_calls, 1U);
  expect_equal(forward_fallback_first, 0x20U);
  expect_equal(forward_fallback_second, 0x12345678U);
  expect_equal(forward_fallback_third, 0x9abcdef0U);

  alignas(4) std::array<std::uint8_t, 0x40> nested_vtable{};
  const auto nested_method = reinterpret_cast<std::uintptr_t>(
      &record_forward_nested);
  std::memcpy(nested_vtable.data() + 0x24, &nested_method,
              sizeof(nested_method));
  const auto nested_table = reinterpret_cast<std::uintptr_t>(
      nested_vtable.data());
  using NestedForward = std::uint32_t (*)(
      void*, std::uint32_t, std::uint32_t, std::uint32_t) noexcept;
  const std::array<std::pair<std::size_t, NestedForward>, 3> nested_forwards = {{
      {0x24U, &forward_nested_message_main_slot_1},
      {0x24U, &forward_nested_message_main_slot_2},
      {0x0cU, &forward_nested_message_main_slot_3},
  }};
  for (const auto& [nested_offset, forward] : nested_forwards) {
    object.fill(0);
    std::memcpy(object.data(), &forward_table, sizeof(forward_table));
    const auto self = reinterpret_cast<std::uintptr_t>(object.data());
    std::memcpy(object.data() + 4U, &self, sizeof(self));
    std::memcpy(object.data() + nested_offset, &nested_table,
                sizeof(nested_table));

    forward_special_calls = 0;
    forward_fallback_calls = 0;
    forward_special_return = 0x11223344U;
    forward_fallback_return = 0x55667788U;
    expect_equal(forward(object.data(), 0x20U, 0xaabbccddU,
                         0x01020304U),
                 1U);
    expect_equal(forward_special_calls, 1U);
    expect_equal(forward_fallback_calls, 0U);
    expect_equal(forward_special_argument,
                 static_cast<std::uint32_t>(self));
    expect_equal(forward_nested_message, 0x20U);
    expect_equal(forward_nested_wparam, 0xaabbccddU);
    expect_equal(forward_nested_lparam, 0x01020304U);

    forward_special_calls = 0;
    forward_fallback_calls = 0;
    forward_special_return = 0U;
    forward_fallback_return = 0x55667788U;
    expect_equal(forward(object.data(), 0x20U, 0xaabbccddU,
                         0x01020304U),
                 0x55667788U);
    expect_equal(forward_special_calls, 1U);
    expect_equal(forward_fallback_calls, 1U);
    expect_equal(forward_fallback_first, 0x20U);
    expect_equal(forward_fallback_second, 0xaabbccddU);
    expect_equal(forward_fallback_third, 0x01020304U);
  }

  object.fill(0);
  std::memcpy(vtable.data() + 0x1c, &forward_fallback_method,
              sizeof(forward_fallback_method));
  const auto compare_table = reinterpret_cast<std::uintptr_t>(vtable.data());
  std::memcpy(object.data(), &compare_table, sizeof(compare_table));
  std::array<std::uint32_t, 3> compare_context = {
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(object.data())),
      0U, 0x01020304U};
  forward_fallback_calls = 0;
  forward_fallback_return = 5U;
  expect_equal(static_cast<std::uint32_t>(compare_via_context(
                   0x11223344U, 0x55667788U, compare_context.data())),
               5U);
  expect_equal(forward_fallback_calls, 1U);
  expect_equal(forward_fallback_first, 0x11223344U);
  expect_equal(forward_fallback_second, 0x55667788U);
  expect_equal(forward_fallback_third, 0x01020304U);
  compare_context[1] = 1U;
  expect_equal(static_cast<std::uint32_t>(compare_via_context(
                   0x11223344U, 0x55667788U, compare_context.data())),
               0xfffffffbU);
  forward_fallback_return = 0x80000000U;
  expect_equal(static_cast<std::uint32_t>(compare_via_context(
                   0x11223344U, 0x55667788U, compare_context.data())),
               0x80000000U);

  object.fill(0);
  const auto decrement_method = reinterpret_cast<std::uintptr_t>(
      &record_decrement_callback);
  std::memcpy(vtable.data() + 0x40, &decrement_method,
              sizeof(decrement_method));
  const auto decrement_table = reinterpret_cast<std::uintptr_t>(vtable.data());
  std::memcpy(object.data(), &decrement_table, sizeof(decrement_table));
  const auto store_field = [&object](std::uint32_t value) {
    std::memcpy(object.data() + 0x20, &value, sizeof(value));
  };
  decrement_callback_count = 0;
  store_field(3U);
  decrement_and_dispatch(object.data());
  expect_equal(load_u32(object, 0x20), 2U);
  expect_equal(decrement_callback_count, 0U);
  store_field(1U);
  decrement_and_dispatch(object.data());
  expect_equal(load_u32(object, 0x20), 0xdeadbeefU);
  expect_equal(decrement_callback_count, 1U);
  expect_equal(decrement_callback_field, 0U);
  store_field(0x80000000U);
  decrement_and_dispatch(object.data());
  expect_equal(load_u32(object, 0x20), 0x7fffffffU);
  expect_equal(decrement_callback_count, 1U);

  object.fill(0);
  const auto store_method = reinterpret_cast<std::uintptr_t>(
      &record_store_callback);
  std::memcpy(vtable.data() + 0x3c, &store_method, sizeof(store_method));
  const auto store_table = reinterpret_cast<std::uintptr_t>(vtable.data());
  std::memcpy(object.data(), &store_table, sizeof(store_table));
  decrement_callback_count = 0;
  store_callback_argument = 0;
  store_callback_field = 0;
  store_and_dispatch(object.data(), 0x11223344U, 0U);
  expect_equal(load_u32(object, 0x1c), 0xcafebabeU);
  expect_equal(decrement_callback_count, 1U);
  expect_equal(store_callback_argument, 0x11223344U);
  expect_equal(store_callback_field, 0xffffffffU);

  callback_count_main_slot_1 = 0;
  set_callback(nullptr);
  expect_equal(optional_callback(), 1);
  expect_equal(callback_count_main_slot_1, 0);
  set_callback(&callback_main_slot_1);
  expect_equal(optional_callback(), 1);
  expect_equal(callback_count_main_slot_1, 1);
  set_callback(nullptr);

  callback_count_main_slot_2 = 0;
  repeat_callback(0x11223344U, 0x55667788U, 0,
                         &callback_main_slot_2);
  expect_equal(callback_count_main_slot_2, 0);
  repeat_callback(0x11223344U, 0x55667788U, 3,
                         &callback_main_slot_2);
  expect_equal(callback_count_main_slot_2, 3);

  const std::array<StartupCallback, 4> startup_callbacks = {
      &callback_invoke_slot_2, nullptr, &callback_invoke_slot_2, &callback_invoke_slot_2};
  callback_count_main_slot_3 = 0;
  invoke_startup_callback_range(
      startup_callbacks.data(), startup_callbacks.data());
  expect_equal(callback_count_main_slot_3, 0);
  callback_count_main_slot_3 = 0;
  invoke_startup_callback_range(
      startup_callbacks.data(), startup_callbacks.data() + 2);
  expect_equal(callback_count_main_slot_3, 1);
  callback_count_main_slot_3 = 0;
  invoke_startup_callback_range(
      startup_callbacks.data(), startup_callbacks.data() + 4);
  expect_equal(callback_count_main_slot_3, 3);

  StartupCallbackTable startup_state;
  startup_state.optional = &callback_main_slot_3;
  startup_state.initializers_invoke_startup_initializers_slot_1[0] = &callback_main_slot_3;
  startup_state.initializers_invoke_startup_initializers_slot_1[2] = &callback_main_slot_3;
  startup_state.initializers_invoke_startup_initializers_slot_1[71] = &callback_main_slot_3;
  startup_state.initializers_invoke_startup_initializers_slot_2[0] = &callback_main_slot_3;
  startup_state.initializers_invoke_startup_initializers_slot_2[2] = &callback_main_slot_3;
  invoke_startup_initializers(startup_state);
  expect_equal(callback_count_main_slot_4, 6);
  startup_state.optional = nullptr;
  callback_count_main_slot_4 = 0;
  invoke_startup_initializers(startup_state);
  expect_equal(callback_count_main_slot_4, 5);

  const std::array<std::uint8_t, 16> left = {'A', 'b', 'C', 0,
                                              'a', 'b', 'c', 0,
                                              'a', 'b', 'd', 0,
                                              'a', 'b', 0, 0};
  expect_equal(static_cast<std::uint32_t>(
                   compare_case_insensitive(
                       left.data(), left.data() + 4, nullptr)),
               0U);
  expect_equal(static_cast<std::uint32_t>(
                   compare_case_insensitive(
                       left.data(), left.data() + 8, nullptr)),
               0xffffffffU);
  expect_equal(static_cast<std::uint32_t>(
                   compare_case_insensitive(
                       left.data() + 8, left.data(), nullptr)),
               1U);
  expect_equal(static_cast<std::uint32_t>(
                   compare_case_insensitive(
                       left.data(), left.data() + 4, &fold_ascii_main)),
               0U);

  seed_differential_wrapper_global_state(0x0041957fU);
  initialize_fixed_zero_state();
  globals = wrapper_global_state_snapshot();
  for (const std::uint8_t byte : globals.zero_state) {
    expect_equal(byte, 0);
  }

  seed_differential_wrapper_global_state(0x0041ef4fU);
  initialize_fixed_string_state();
  globals = wrapper_global_state_snapshot();
  expect_equal(globals.string_state[0x0f],
               static_cast<std::uint8_t>(0x0fU * 13U + 0x41U));
  for (std::size_t offset = 0x10; offset < 0x18; ++offset) {
    expect_equal(globals.string_state[offset], 0);
  }

  seed_differential_wrapper_global_state(0x0041f838U);
  set_differential_global_value(0x00497ae0U, 0x1234U);
  match_fixed_string_state(1, 0x1234U);
  globals = wrapper_global_state_snapshot();
  expect_equal(load_u32(globals.string_state, 0x14), 0);
  seed_differential_wrapper_global_state(0x0041f838U);
  const auto unmatched_globals = wrapper_global_state_snapshot();
  match_fixed_string_state(2, 0x1234U);
  globals = wrapper_global_state_snapshot();
  expect_equal(load_u32(globals.string_state, 0x14),
               load_u32(unmatched_globals.string_state, 0x14));

  seed_differential_wrapper_global_state(0x0041ef8eU);
  initialize_fixed_surface_invoke_default_step_slot_1();
  globals = wrapper_global_state_snapshot();
  expect_equal(load_u32(globals.surface_state_main, 0x10), 0x140U);
  expect_equal(load_u32(globals.surface_state_main, 0x14), 0xf0U);
  expect_equal(load_u32(globals.surface_state_main, 0x18), 0x140U);
  expect_equal(load_u32(globals.surface_state_main, 0x1c), 0xf0U);
  expect_equal(load_u32(globals.surface_state_main, 0x20), 0);
  expect_equal(load_u32(globals.surface_state_main, 0x3c), 0);
  expect_equal(globals.surface_state_main[0x07],
               static_cast<std::uint8_t>(7U * 13U + 0x41U));

  seed_differential_wrapper_global_state(0x00425b7fU);
  initialize_fixed_surface_invoke_default_step_slot_2();
  globals = wrapper_global_state_snapshot();
  expect_equal(load_u32(globals.surface_state_wrapper_global_snapshot, 0x18), 0x140U);
  expect_equal(load_u32(globals.surface_state_wrapper_global_snapshot, 0x1c), 0xf0U);

  object.fill(0xcc);
  if (identity_object(object.data()) != object.data()) std::abort();
  expect_byte(object, 0, 0xcc);
  expect_byte(object, 4, 0xcc);

  seed_differential_wrapper_global_state(0x00449cd2U);
  set_differential_global_value(0x004ac63cU, 3U);
  conditionally_store_seven();
  globals = wrapper_global_state_snapshot();
  expect_equal(globals.state_seed_differential_wrapper_global_state[0],
               static_cast<std::uint8_t>(0x41U));
  expect_equal(globals.state_seed_differential_wrapper_global_state[1], 7U);
  seed_differential_wrapper_global_state(0x00449cd2U);
  set_differential_global_value(0x004ac63cU, 2U);
  conditionally_store_seven();
  globals = wrapper_global_state_snapshot();
  expect_equal(globals.state_seed_differential_wrapper_global_state[1], 0x4eU);
  return 0;
}
