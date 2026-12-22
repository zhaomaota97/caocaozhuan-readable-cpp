#include <caocao/native/micro_wrappers.hpp>

#include <caocao/native/cd_audio_state.hpp>

#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

std::uint32_t __fastcall unavailable_method(void*, void*) noexcept {
  return 0;
}

std::uint32_t __fastcall unavailable_method1(void*, void*,
                                              std::uint32_t) noexcept {
  return 0;
}

std::uint32_t __fastcall unavailable_method2(void*, void*,
                                              std::uint32_t,
                                              std::uint32_t) noexcept {
  return 0;
}

std::uint32_t __stdcall unavailable_end_dialog(void*, std::uint32_t) noexcept {
  return 0;
}

std::uint32_t __cdecl unavailable_unwind(std::uint32_t,
                                         std::uint32_t) noexcept {
  return 0;
}

std::uint32_t __cdecl unavailable_register(
    void*, std::uint32_t, std::uint32_t, void*) noexcept {
  return 0;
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
    &unavailable_method,
    &unavailable_method2,
    &unavailable_method2,
    &unavailable_method1,
    &unavailable_end_dialog,
    &unavailable_register,
    &unavailable_method2,
    &unavailable_unwind,
    &unavailable_method1,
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
