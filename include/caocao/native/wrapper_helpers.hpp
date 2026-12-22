#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {

struct WrapperGlobalSnapshot {
  std::array<std::uint8_t, 0x04> state_4ac538;
  std::array<std::uint8_t, 0x04> state_4ac640;
  std::array<std::uint8_t, 0x24> window_state_4b69b8;
  std::array<std::uint8_t, 0x0c> field_state;
  std::array<std::uint8_t, 0x11> zero_state;
  std::array<std::uint8_t, 0x18> string_state;
  std::array<std::uint8_t, 0x40> surface_state_497aa0;
  std::array<std::uint8_t, 0x40> surface_state_497fb0;
  std::array<std::uint8_t, 0x12> state_4b3d08;
};

void* clear_six_stride_and_return(void* object) noexcept;
void clear_fixed_six_stride_473160() noexcept;
void* clear_fixed_six_stride_47316a() noexcept;
void fixed_identity_4927f0_4036e0() noexcept;
void fixed_identity_4927f0_4036ea() noexcept;
void fixed_identity_497af8_41feb0() noexcept;
void fixed_identity_497af8_41feba() noexcept;
std::array<std::uint8_t, 0x79> fixed_six_stride_state_snapshot() noexcept;
std::array<std::uint8_t, 0x18>& fixed_string_state() noexcept;
std::array<std::uint8_t, 0x11>& fixed_zero_state() noexcept;
void set_differential_fixed_six_stride_value(
    std::uint32_t address, std::uint32_t value) noexcept;
void* identity_and_return(void* object) noexcept;
void* clear_first_u32_and_return(void* object) noexcept;
void* identity_offset_four_and_return(void* object) noexcept;
void* identity_offset_2cb_and_return(void* object) noexcept;
void* identity_offset_425_and_return(void* object) noexcept;
void* set_word_ffff_and_clear_byte(void* object) noexcept;
std::uint32_t query_word_bit_44f860(
    const void* object, std::uint32_t value) noexcept;
std::uint32_t query_word_bit_44f7d0(
    const void* object, std::uint32_t value) noexcept;
std::uint32_t small_record_entry(std::uint32_t index) noexcept;
void clear_fixed_u32_4ac538_42b401() noexcept;
void clear_fixed_u32_4ac640_42b440() noexcept;
void __cdecl decode_fixed_unit_resource(
    std::uint32_t index, std::uint8_t* output) noexcept;
void __cdecl decode_fixed_ui_resource(
    std::uint32_t index, std::uint8_t* output) noexcept;
void destroy_fixed_handle_4ac538_42b422() noexcept;
void destroy_fixed_handle_4ac640_42b461() noexcept;
void destroy_fixed_handle_4ae4bc_42b4a0() noexcept;
void initialize_fixed_window() noexcept;
void initialize_fixed_fields() noexcept;
void exchange_u32(void* object, std::uint32_t value) noexcept;
void dispatch_vtable_38(void* object, std::uint32_t argument) noexcept;
std::uint32_t optional_callback() noexcept;
using Callback480580 = void (*)() noexcept;
void set_callback(Callback480580 callback) noexcept;
using Callback403380 = void (*)() noexcept;
void repeat_callback(std::uint32_t ignored_first,
                            std::uint32_t ignored_second,
                            std::int32_t count,
                            Callback403380 callback) noexcept;
using StartupCallback481720 = void (*)() noexcept;
void invoke_startup_callback_range(
    const StartupCallback481720* begin,
    const StartupCallback481720* end) noexcept;
struct StartupCallbackTable481600 {
  StartupCallback481720 optional_4bd894{};
  std::array<StartupCallback481720, 72> initializers_48b000{};
  std::array<StartupCallback481720, 3> initializers_48b120{};
};
void invoke_startup_initializers(
    StartupCallbackTable481600& state) noexcept;
using CaseFold481750 = std::uint8_t (*)(std::uint8_t) noexcept;
std::int32_t compare_case_insensitive(
    const std::uint8_t* left, const std::uint8_t* right,
    CaseFold481750 case_fold) noexcept;
void dispatch_vtable_04_args3(void* object, std::uint32_t first,
                                     std::uint32_t second,
                                     std::uint32_t third) noexcept;
std::uint32_t dispatch_vtable_10_46dbfc(void* object) noexcept;
std::uint32_t dispatch_vtable_14_u32(
    void* object, std::uint32_t argument) noexcept;
void dispatch_vtable_18_pointer(void* object, void* argument) noexcept;
void dispatch_vtable_noargs_at(
    void* object, std::size_t method_offset) noexcept;
std::uint32_t dispatch_vtable_u32_noargs_return_at(
    void* object, std::size_t method_offset) noexcept;
void dispatch_vtable_pointer_at(
    void* object, std::size_t method_offset, void* argument) noexcept;
void dispatch_vtable_u32_at(
    void* object, std::size_t method_offset,
    std::uint32_t argument) noexcept;
std::uint32_t dispatch_vtable_u32_return_at(
    void* object, std::size_t method_offset,
    std::uint32_t argument) noexcept;
std::uint32_t dispatch_vtable_u32x3_return_at(
    void* object, std::size_t method_offset, std::uint32_t first,
    std::uint32_t second, std::uint32_t third) noexcept;
std::uint32_t dispatch_vtable_u32x4_return_at(
    void* object, std::size_t method_offset, std::uint32_t first,
    std::uint32_t second, std::uint32_t third,
    std::uint32_t fourth) noexcept;
void invoke_thiscall_u32_at(
    std::uintptr_t method_address, void* object,
    std::uint32_t argument) noexcept;
void invoke_thiscall_u32x2_at(
    std::uintptr_t method_address, void* object,
    std::uint32_t first, std::uint32_t second) noexcept;
std::uint32_t dispatch_vtable_20_u32(
    void* object, std::uint32_t argument) noexcept;
std::uint32_t forward_window_message(
    void* object, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept;
std::uint32_t forward_nested_message_46ea3d(
    void* object, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept;
std::uint32_t forward_nested_message_46eb1a(
    void* object, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept;
std::uint32_t forward_nested_message_46ee94(
    void* object, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept;
std::int32_t compare_via_context(
    std::uint32_t first, std::uint32_t second,
    const std::uint32_t* context) noexcept;
std::int32_t compare_via_vtable_54(
    void* object, std::uint32_t first, std::uint32_t second,
    std::uint32_t selector) noexcept;
void decrement_and_dispatch(void* object) noexcept;
void store_and_dispatch(
    void* object, std::uint32_t value, std::uint32_t preserve_value) noexcept;
void seed_differential_wrapper_global_state(
    std::uint32_t function_address) noexcept;
WrapperGlobalSnapshot wrapper_global_state_snapshot() noexcept;
void initialize_fixed_zero_state() noexcept;
void initialize_fixed_string_state() noexcept;
void initialize_fixed_surface_497aa0_41ef8e() noexcept;
void initialize_fixed_surface_497fb0_425b7f() noexcept;
void* identity_object_418aa0(void* object) noexcept;
void match_fixed_string_state(std::uint32_t first,
                                     std::uint32_t second) noexcept;
void conditionally_store_seven() noexcept;
std::uint8_t* fixed_condition_state() noexcept;
void set_differential_fixed_condition_value(
    std::uint32_t address, std::uint32_t value) noexcept;

}  // namespace caocao::native
