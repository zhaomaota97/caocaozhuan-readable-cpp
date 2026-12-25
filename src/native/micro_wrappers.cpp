#include <caocao/native/micro_wrappers.hpp>

#include <caocao/native/bitmap_surface_cleanup_wrappers.hpp>
#include <caocao/native/cd_audio_state.hpp>
#include <caocao/native/cursor_initialization.hpp>
#include <caocao/native/local_unwind.hpp>
#include <caocao/native/object_lifecycle.hpp>
#include <caocao/native/sequence_storage.hpp>
#include <caocao/native/settings_window_position.hpp>
#include <caocao/native/simple_dialog_forwarders.hpp>

#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

std::uint32_t __fastcall default_initialize_cursor(void* receiver, void*) noexcept {
  (void)initialize_cursor_position(receiver, nullptr);
  return 1U;
}

std::uint32_t __fastcall default_replace_sequence_array(
    void* receiver, void*, std::uint32_t count,
    std::uint32_t block_sizes) noexcept {
  return replace_sequence_pointer_array(
      receiver, nullptr, count,
      reinterpret_cast<const std::uint32_t*>(
          static_cast<std::uintptr_t>(block_sizes)));
}

std::uint32_t __fastcall default_fill_sequence_blocks(
    void* receiver, void*, std::uint32_t count,
    std::uint32_t fill_counts) noexcept {
  return fill_sequence_pointer_blocks(
      receiver, nullptr, count,
      reinterpret_cast<const std::uint32_t*>(
          static_cast<std::uintptr_t>(fill_counts)));
}

std::uint32_t __fastcall default_bind_settings_dialog(
    void* receiver, void*, std::uint32_t dialog) noexcept {
  bind_settings_window_controls(
      receiver, nullptr,
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(dialog)));
  return 1U;
}

std::uint32_t __stdcall default_end_dialog(
    void* window, std::uint32_t result) noexcept {
  return static_cast<std::uint32_t>(::EndDialog(
      static_cast<HWND>(window), static_cast<INT_PTR>(result)));
}

void __fastcall destroy_registered_bitmap_surface(void* object) {
  cleanup_bitmap_surface(object, nullptr);
}

std::uint32_t __cdecl default_register_entry(
    void* object, std::uint32_t size, std::uint32_t flags,
    void* destructor) noexcept {
  (void)destructor;
  destroy_object_range_reverse_default_destroy_action_objects(
      object, size, static_cast<std::int32_t>(flags),
      &destroy_registered_bitmap_surface);
  return 0U;
}

std::uint32_t __cdecl default_unwind(
    std::uint32_t registration, std::uint32_t stop_index) noexcept {
  local_unwind2(
      reinterpret_cast<LocalUnwindRegistration*>(
          static_cast<std::uintptr_t>(registration)),
      static_cast<std::int32_t>(stop_index));
  return 0U;
}

std::uint32_t __fastcall default_close_forwarded_dialog(
    void* receiver, void*, std::uint32_t value) noexcept {
  close_forwarded_dialog(receiver, nullptr, value);
  return 0U;
}

std::uint32_t __fastcall default_select_cd_track(
    void* receiver, void*, std::uint32_t track,
    std::uint32_t parameter) noexcept {
  select_cd_track(receiver, nullptr, track, parameter);
  return 0U;
}

std::uint32_t __stdcall system_terminate_cd_audio() noexcept {
  const HMODULE module = ::GetModuleHandleA("koeicda.dll");
  if (module == nullptr) return 0U;
  using Entry = std::uint32_t(__cdecl*)();
  const auto entry = reinterpret_cast<Entry>(
      ::GetProcAddress(module, "CDAudioTerminate"));
  return entry == nullptr ? 0U : entry();
}

std::uint32_t __fastcall stop_cd_audio_adapter(
    void* receiver, void*) noexcept {
  return stop_cd_audio(receiver);
}

constexpr MicroWrapperDependencies kDefaultDependencies = {
    &default_initialize_cursor,
    &default_replace_sequence_array,
    &default_fill_sequence_blocks,
    &default_bind_settings_dialog,
    &default_end_dialog,
    &default_register_entry,
    &default_select_cd_track,
    &default_unwind,
    &default_close_forwarded_dialog,
    &stop_cd_audio_adapter,
    &system_terminate_cd_audio,
};

MicroWrapperDependencies dependencies = kDefaultDependencies;

std::uint32_t load_u32(const void* address) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, address, sizeof(value));
  return value;
}

void* field_address(void* receiver, std::uintptr_t offset) noexcept {
  return reinterpret_cast<void*>(
      reinterpret_cast<std::uintptr_t>(receiver) + offset);
}

void* integer_pointer(std::uint32_t value) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}

}  // namespace

MicroWrapperDependencies& micro_wrapper_dependencies() noexcept {
  return dependencies;
}

void reset_micro_wrapper_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall initialize_cursor_and_return_one(
    void* receiver, void*) noexcept {
  (void)micro_wrapper_dependencies().call_micro_wrapper_dependencies_slot_1(receiver, nullptr);
  return 1U;
}

std::uint32_t __fastcall forward_run_slot_1(
    void* receiver, void*) noexcept {
  return micro_wrapper_dependencies().call_micro_wrapper_dependencies_slot_2(
      receiver, nullptr, 8U, 0x004865F0U);
}

std::uint32_t __fastcall forward_run_slot_2(
    void* receiver, void*) noexcept {
  return micro_wrapper_dependencies().call_micro_wrapper_dependencies_slot_3(
      receiver, nullptr, 8U, 0x004865F0U);
}

std::uint32_t __fastcall forward_run_slot_3(
    void* receiver, void*) noexcept {
  return micro_wrapper_dependencies().call_micro_wrapper_dependencies_slot_4(
      receiver, nullptr, load_u32(field_address(receiver, 4U)));
}

std::uint32_t __fastcall end_dialog_two(
    void* receiver, void*) noexcept {
  return micro_wrapper_dependencies().end_dialog(
      integer_pointer(load_u32(field_address(receiver, 4U))), 2U);
}

std::uint32_t __cdecl register_fixed_object() noexcept {
  return micro_wrapper_dependencies().register_entry(
      integer_pointer(0x004B66A8U), 0x10CU, 2U,
      integer_pointer(0x0040ACBCU));
}

std::uint32_t __fastcall forward_default_forward_audio(
    void* receiver, void*, std::uint32_t argument) noexcept {
  return micro_wrapper_dependencies().call_micro_wrapper_dependencies_slot_5(
      receiver, nullptr, argument, 1U);
}

std::uint32_t __cdecl local_unwind_run(void* descriptor) noexcept {
  const auto first = load_u32(field_address(descriptor, 0x18U));
  const auto second = load_u32(field_address(descriptor, 0x1CU));
  return micro_wrapper_dependencies().local_unwind_micro_wrapper_dependencies(first, second);
}

std::uint32_t __fastcall forward_run_slot_4(
    void* receiver, void*) noexcept {
  return micro_wrapper_dependencies().call_micro_wrapper_dependencies_slot_6(
      field_address(receiver, 0x24U), nullptr, 0xFFU);
}

std::uint32_t __fastcall terminate_cd_audio(
    void* receiver, void*) noexcept {
  (void)micro_wrapper_dependencies().call_micro_wrapper_dependencies_slot_7(receiver, nullptr);
  return micro_wrapper_dependencies().terminate_cd_audio();
}

}  // namespace caocao::native
