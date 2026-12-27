#include <caocao/native/wrapper_helpers.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/character_case_mapping.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <atomic>
#include <algorithm>
#include <cstring>

namespace caocao::native {

namespace {

std::array<std::uint8_t, 0x79> fixed_six_stride_state{};
std::array<std::uint8_t, 0x04> state_wrapper_global_snapshot_slot_1{};
std::array<std::uint8_t, 0x04> state_wrapper_global_snapshot_slot_2{};
std::array<std::uint8_t, 0x24> window_state{};
std::array<std::uint8_t, 0x0c> field_state{};
std::array<std::uint8_t, 0x11> zero_state{};
std::array<std::uint8_t, 0x18> string_state{};
std::array<std::uint8_t, 0x40> surface_state_main{};
std::array<std::uint8_t, 0x40> surface_state_wrapper_global_snapshot{};
// 0x004B3D08 extends through 0x004B424F. Several verified helpers address
// fields at +0x508 and +0x50C, so the product state cannot be truncated to the
// twelve-byte differential snapshot window.
std::array<std::uint8_t, 0x548> state_seed_differential_wrapper_global_state{};
OptionalCallback callback = nullptr;

constexpr std::uintptr_t kNativeFixedSixStride = 0x004B6930U;
constexpr std::uintptr_t kNativeWindowState = 0x004B69B8U;
constexpr std::uintptr_t kNativeFieldState = 0x004B6028U;
constexpr std::uintptr_t kNativeZeroState = 0x00496F38U;
constexpr std::uintptr_t kNativeStringState = 0x00497A78U;
constexpr std::uintptr_t kNativeSurfaceStateMain = 0x00497AA0U;
constexpr std::uintptr_t kNativeSurfaceStateSnapshot = 0x00497FB0U;
constexpr std::uintptr_t kNativeWrapperSnapshotSlot1 = 0x004AC538U;
constexpr std::uintptr_t kNativeWrapperSnapshotSlot2 = 0x004AC640U;
constexpr std::uintptr_t kNativeStateSeedState = 0x004B3D08U;
constexpr std::uintptr_t kNativeFixedIdentitySlot1 = 0x004927F0U;
constexpr std::uintptr_t kNativeFixedIdentitySlot2 = 0x00497AF8U;

template <std::size_t Size>
std::array<std::uint8_t, Size>& mapped_storage(
    std::uintptr_t native_address,
    std::array<std::uint8_t, Size>& fallback) noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::array<std::uint8_t, Size>*>(
        native_address);
  }
  return fallback;
}

std::array<std::uint8_t, 0x04>& wrapper_snapshot_slot_1() noexcept {
  return mapped_storage(kNativeWrapperSnapshotSlot1,
                        state_wrapper_global_snapshot_slot_1);
}

std::array<std::uint8_t, 0x04>& wrapper_snapshot_slot_2() noexcept {
  return mapped_storage(kNativeWrapperSnapshotSlot2,
                        state_wrapper_global_snapshot_slot_2);
}

std::array<std::uint8_t, 0x24>& window_storage() noexcept {
  return mapped_storage(kNativeWindowState, window_state);
}

std::array<std::uint8_t, 0x0c>& field_storage() noexcept {
  return mapped_storage(kNativeFieldState, field_state);
}

std::array<std::uint8_t, 0x11>& zero_storage() noexcept {
  return mapped_storage(kNativeZeroState, zero_state);
}

std::array<std::uint8_t, 0x18>& string_storage() noexcept {
  return mapped_storage(kNativeStringState, string_state);
}

std::array<std::uint8_t, 0x40>& surface_main_storage() noexcept {
  return mapped_storage(kNativeSurfaceStateMain, surface_state_main);
}

std::array<std::uint8_t, 0x40>& surface_snapshot_storage() noexcept {
  return mapped_storage(kNativeSurfaceStateSnapshot,
                        surface_state_wrapper_global_snapshot);
}

std::array<std::uint8_t, 0x548>& state_seed_storage() noexcept {
  return mapped_storage(kNativeStateSeedState,
                        state_seed_differential_wrapper_global_state);
}

std::array<std::uint8_t, 0x79>& fixed_six_stride_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::array<std::uint8_t, 0x79>*>(
        kNativeFixedSixStride);
  }
  return fixed_six_stride_state;
}

template <std::size_t Size>
void seed_pattern(std::array<std::uint8_t, Size>& state) noexcept {
  for (std::size_t index = 0; index < state.size(); ++index) {
    state[index] = static_cast<std::uint8_t>(index * 13U + 0x41U);
  }
}

}  // namespace

#if defined(_M_IX86)
__declspec(naked) void call_thiscall_u32_raw(
    void*, void*, std::uint32_t) {
  __asm {
    mov eax, dword ptr [esp + 4]
    mov ecx, dword ptr [esp + 8]
    push dword ptr [esp + 12]
    call eax
    ret 12
  }
}

__declspec(naked) void call_thiscall_noargs_raw(void*, void*) {
  __asm {
    mov eax, dword ptr [esp + 4]
    mov ecx, dword ptr [esp + 8]
    call eax
    ret 8
  }
}

__declspec(naked) std::uint32_t __stdcall call_thiscall_noargs_return_raw(
    void*, void*) {
  __asm {
    mov eax, dword ptr [esp + 4]
    mov ecx, dword ptr [esp + 8]
    call eax
    ret 8
  }
}

__declspec(naked) void call_thiscall_u32x3_raw(
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t) {
  __asm {
    push dword ptr [esp + 20]
    push dword ptr [esp + 20]
    push dword ptr [esp + 20]
    mov eax, dword ptr [esp + 16]
    mov ecx, dword ptr [esp + 20]
    call eax
    ret 20
  }
}

__declspec(naked) std::uint32_t __stdcall call_thiscall_u32_return_raw(
    void*, void*, std::uint32_t) {
  __asm {
    mov eax, dword ptr [esp + 4]
    mov ecx, dword ptr [esp + 8]
    push dword ptr [esp + 12]
    call eax
    ret 12
  }
}

__declspec(naked) std::uint32_t __stdcall call_thiscall_u32x2_return_raw(
    void*, void*, std::uint32_t, std::uint32_t) {
  __asm {
    push dword ptr [esp + 16]
    push dword ptr [esp + 16]
    mov eax, dword ptr [esp + 12]
    mov ecx, dword ptr [esp + 16]
    call eax
    ret 16
  }
}

__declspec(naked) std::uint32_t __stdcall call_thiscall_u32x3_return_raw(
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t) {
  __asm {
    push dword ptr [esp + 20]
    push dword ptr [esp + 20]
    push dword ptr [esp + 20]
    mov eax, dword ptr [esp + 16]
    mov ecx, dword ptr [esp + 20]
    call eax
    ret 20
  }
}

__declspec(naked) std::uint32_t __stdcall call_thiscall_u32x4_return_raw(
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t) {
  __asm {
    push dword ptr [esp + 24]
    push dword ptr [esp + 24]
    push dword ptr [esp + 24]
    push dword ptr [esp + 24]
    mov eax, dword ptr [esp + 20]
    mov ecx, dword ptr [esp + 24]
    call eax
    ret 24
  }
}
#endif

void* clear_six_stride_and_return(void* object) noexcept {
  clear_six_stride_state(object);
  return object;
}

void* clear_fixed_six_stride_main_slot_2() noexcept {
  return clear_six_stride_and_return(
      fixed_six_stride_storage().data());
}

void clear_fixed_six_stride_main_slot_1() noexcept {
  (void)clear_fixed_six_stride_main_slot_2();
}

void fixed_identity_main_slot_2() noexcept {
  static std::array<std::uint8_t, 0x426> object_fixed_identity_slot_1{};
  auto* const object = native_image_is_mapped()
                           ? reinterpret_cast<void*>(kNativeFixedIdentitySlot1)
                           : object_fixed_identity_slot_1.data();
  (void)identity_offset_425_and_return(object);
}

void fixed_identity_main_slot_1() noexcept {
  fixed_identity_main_slot_2();
}

void fixed_identity_main_slot_4() noexcept {
  static std::array<std::uint8_t, 0x2cc> object_fixed_identity_slot_2{};
  auto* const object = native_image_is_mapped()
                           ? reinterpret_cast<void*>(kNativeFixedIdentitySlot2)
                           : object_fixed_identity_slot_2.data();
  (void)identity_offset_2cb_and_return(object);
}

void fixed_identity_main_slot_3() noexcept {
  fixed_identity_main_slot_4();
}

std::array<std::uint8_t, 0x79> fixed_six_stride_state_snapshot() noexcept {
  return fixed_six_stride_storage();
}

std::array<std::uint8_t, 0x18>& fixed_string_state() noexcept {
  return string_storage();
}

std::array<std::uint8_t, 0x11>& fixed_zero_state() noexcept {
  return zero_storage();
}

void set_differential_fixed_six_stride_value(
    std::uint32_t address, std::uint32_t value) noexcept {
  constexpr std::uint32_t base = 0x004b6930U;
  if (address < base ||
      address - base > fixed_six_stride_storage().size() - sizeof(value)) {
    return;
  }
  std::memcpy(fixed_six_stride_storage().data() + (address - base),
              &value, sizeof(value));
}

void* identity_and_return(void* object) noexcept {
  (void)pointer_self(object);
  return object;
}

void* clear_first_u32_and_return(void* object) noexcept {
  return clear_first_u32_default_init_holder(object);
}

void* identity_offset_four_and_return(void* object) noexcept {
  (void)pointer_self(
      static_cast<const std::uint8_t*>(object) + 4U);
  return object;
}

void* identity_offset_2cb_and_return(void* object) noexcept {
  (void)pointer_self(
      static_cast<const std::uint8_t*>(object) + 0x2cbU);
  return object;
}

void* identity_offset_425_and_return(void* object) noexcept {
  (void)pointer_self(
      static_cast<const std::uint8_t*>(object) + 0x425U);
  return object;
}

void* set_word_ffff_and_clear_byte(void* object) noexcept {
  set_word_ffff(object);
  static_cast<std::uint8_t*>(object)[8] = 0;
  return object;
}

std::uint32_t query_word_bit_default_query_secondary_identity(
    const void* object, std::uint32_t value) noexcept {
  return word_bit_and_value(
      static_cast<const std::uint8_t*>(object) + 0x3d08U, value);
}

std::uint32_t query_word_bit_default_query_unit_identity(
    const void* object, std::uint32_t value) noexcept {
  return word_bit_and_value(
      static_cast<const std::uint8_t*>(object) + 0x3d04U, value);
}

std::uint32_t small_record_entry(
    std::uint32_t index) noexcept {
  return index < 0x68U ? 0x004a1140U + index * 0x19U : 0U;
}

void clear_fixed_u32_invoke_default_step_slot_1() noexcept {
  (void)clear_first_u32_and_return(wrapper_snapshot_slot_1().data());
}

void clear_fixed_u32_invoke_default_step_slot_2() noexcept {
  (void)clear_first_u32_and_return(wrapper_snapshot_slot_2().data());
}

void __cdecl decode_fixed_unit_resource(
    std::uint32_t index, std::uint8_t* output) noexcept {
  if (index < 0x73U) {
    (void)decompress_lzss_resource(
        wrapper_snapshot_slot_2().data(), static_cast<std::int32_t>(index), output);
  }
}

void __cdecl decode_fixed_ui_resource(
    std::uint32_t index, std::uint8_t* output) noexcept {
  (void)decompress_lzss_resource(
      wrapper_snapshot_slot_1().data(), static_cast<std::int32_t>(index), output);
}

void destroy_fixed_handle_invoke_slot_1() noexcept {
  (void)destroy_action_record(
      reinterpret_cast<std::uint32_t*>(wrapper_snapshot_slot_1().data()));
}

void destroy_fixed_handle_invoke_slot_2() noexcept {
  (void)destroy_action_record(
      reinterpret_cast<std::uint32_t*>(wrapper_snapshot_slot_2().data()));
}

void destroy_fixed_handle_invoke_slot_3() noexcept {
  (void)release_owned_handle(fixed_owned_handle());
}

void initialize_fixed_window() noexcept {
  (void)initialize_window_state(window_storage().data());
}

void initialize_fixed_fields() noexcept {
  (void)initialize_three_fields(field_storage().data());
}

void exchange_u32(void* object, std::uint32_t value) noexcept {
  auto& destination = *static_cast<std::uint32_t*>(object);
  (void)std::atomic_ref<std::uint32_t>(destination).exchange(
      value, std::memory_order_seq_cst);
}

void dispatch_vtable_38(
    void* object, std::uint32_t argument) noexcept {
  const auto table_address = *static_cast<const std::uintptr_t*>(object);
  std::uintptr_t method_address = 0;
  std::memcpy(&method_address,
              reinterpret_cast<const void*>(table_address + 0x38U),
              sizeof(method_address));
#if defined(_M_IX86)
  call_thiscall_u32_raw(
      reinterpret_cast<void*>(method_address), object, argument);
#else
  const auto method = reinterpret_cast<void (*)(void*, std::uint32_t)>(
      method_address);
  method(object, argument);
#endif
}

void repeat_callback(std::uint32_t, std::uint32_t,
                            std::int32_t count,
                            RepeatingCallback callback_function) noexcept {
  while (--count >= 0) callback_function();
}

void invoke_startup_callback_range(
    const StartupCallback* begin,
    const StartupCallback* end) noexcept {
  auto cursor = reinterpret_cast<std::uintptr_t>(begin);
  const auto limit = reinterpret_cast<std::uintptr_t>(end);
  while (cursor < limit) {
    StartupCallback entry = nullptr;
    std::memcpy(&entry, reinterpret_cast<const void*>(cursor),
                sizeof(entry));
    if (entry != nullptr) entry();
    cursor += sizeof(StartupCallback);
  }
}

void invoke_startup_initializers(
    StartupCallbackTable& state) noexcept {
  if (state.optional != nullptr) state.optional();
  invoke_startup_callback_range(
      state.initializers_invoke_startup_initializers_slot_2.data(),
      state.initializers_invoke_startup_initializers_slot_2.data() +
          state.initializers_invoke_startup_initializers_slot_2.size());
  invoke_startup_callback_range(
      state.initializers_invoke_startup_initializers_slot_1.data(),
      state.initializers_invoke_startup_initializers_slot_1.data() +
          state.initializers_invoke_startup_initializers_slot_1.size());
}

std::int32_t compare_case_insensitive(
    const std::uint8_t* left, const std::uint8_t* right,
    CaseFold case_fold) noexcept {
  for (;;) {
    const auto left_value = *left++;
    const auto right_value = *right++;
    if (left_value == right_value) {
      if (right_value == 0U) return 0;
      continue;
    }
    const auto fold = [case_fold](std::uint8_t value) noexcept {
      return case_fold == nullptr
          ? static_cast<std::uint8_t>(lowercase_narrow_character(value))
          : case_fold(value);
    };
    const auto folded_left = fold(left_value);
    const auto folded_right = fold(right_value);
    if (folded_left == folded_right) {
      if (folded_right == 0U) return 0;
      continue;
    }
    return folded_left < folded_right ? -1 : 1;
  }
}

void dispatch_vtable_04_args3(
    void* object, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  const auto table_address = *static_cast<const std::uintptr_t*>(object);
  std::uintptr_t method_address = 0;
  std::memcpy(&method_address,
              reinterpret_cast<const void*>(table_address + 0x04U),
              sizeof(method_address));
#if defined(_M_IX86)
  call_thiscall_u32x3_raw(
      reinterpret_cast<void*>(method_address), object, first, second, third);
#else
  const auto method = reinterpret_cast<void (*)(
      void*, std::uint32_t, std::uint32_t, std::uint32_t)>(method_address);
  method(object, first, second, third);
#endif
}

std::uint32_t dispatch_vtable_10(void* object) noexcept {
  static_cast<std::uint32_t*>(object)[0x0eU] = 1U;
  const auto table_address = *static_cast<const std::uintptr_t*>(object);
  std::uintptr_t method_address = 0;
  std::memcpy(&method_address,
              reinterpret_cast<const void*>(table_address + 0x10U),
              sizeof(method_address));
#if defined(_M_IX86)
  return call_thiscall_noargs_return_raw(
      reinterpret_cast<void*>(method_address), object);
#else
  const auto method = reinterpret_cast<std::uint32_t (*)(void*)>(
      method_address);
  return method(object);
#endif
}

std::uint32_t dispatch_vtable_14_u32(
    void* object, std::uint32_t argument) noexcept {
  const auto table_address = *static_cast<const std::uintptr_t*>(object);
  std::uintptr_t method_address = 0;
  std::memcpy(&method_address,
              reinterpret_cast<const void*>(table_address + 0x14U),
              sizeof(method_address));
#if defined(_M_IX86)
  return call_thiscall_u32_return_raw(
      reinterpret_cast<void*>(method_address), object, argument);
#else
  const auto method = reinterpret_cast<std::uint32_t (*)(
      void*, std::uint32_t)>(method_address);
  return method(object, argument);
#endif
}

void dispatch_vtable_18_pointer(void* object, void* argument) noexcept {
  dispatch_vtable_pointer_at(object, 0x18U, argument);
}

void dispatch_vtable_noargs_at(
    void* object, std::size_t method_offset) noexcept {
  const auto table_address = *static_cast<const std::uintptr_t*>(object);
  std::uintptr_t method_address = 0;
  std::memcpy(&method_address,
              reinterpret_cast<const void*>(table_address + method_offset),
              sizeof(method_address));
#if defined(_M_IX86)
  call_thiscall_noargs_raw(reinterpret_cast<void*>(method_address), object);
#else
  const auto method = reinterpret_cast<void (*)(void*)>(method_address);
  method(object);
#endif
}

std::uint32_t dispatch_vtable_u32_noargs_return_at(
    void* object, std::size_t method_offset) noexcept {
  const auto table_address = *static_cast<const std::uintptr_t*>(object);
  std::uintptr_t method_address = 0;
  std::memcpy(&method_address,
              reinterpret_cast<const void*>(table_address + method_offset),
              sizeof(method_address));
#if defined(_M_IX86)
  return call_thiscall_noargs_return_raw(
      reinterpret_cast<void*>(method_address), object);
#else
  const auto method = reinterpret_cast<std::uint32_t (*)(void*)>(
      method_address);
  return method(object);
#endif
}

void dispatch_vtable_pointer_at(
    void* object, std::size_t method_offset, void* argument) noexcept {
  const auto table_address = *static_cast<const std::uintptr_t*>(object);
  std::uintptr_t method_address = 0;
  std::memcpy(&method_address,
              reinterpret_cast<const void*>(table_address + method_offset),
              sizeof(method_address));
#if defined(_M_IX86)
  call_thiscall_u32_raw(
      reinterpret_cast<void*>(method_address), object,
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(argument)));
#else
  const auto method = reinterpret_cast<void (*)(void*, void*)>(method_address);
  method(object, argument);
#endif
}

void dispatch_vtable_u32_at(
    void* object, std::size_t method_offset,
    std::uint32_t argument) noexcept {
  const auto table_address = *static_cast<const std::uintptr_t*>(object);
  std::uintptr_t method_address = 0;
  std::memcpy(&method_address,
              reinterpret_cast<const void*>(table_address + method_offset),
              sizeof(method_address));
#if defined(_M_IX86)
  call_thiscall_u32_raw(
      reinterpret_cast<void*>(method_address), object, argument);
#else
  const auto method = reinterpret_cast<void (*)(void*, std::uint32_t)>(
      method_address);
  method(object, argument);
#endif
}

std::uint32_t dispatch_vtable_u32_return_at(
    void* object, std::size_t method_offset,
    std::uint32_t argument) noexcept {
  const auto table_address = *static_cast<const std::uintptr_t*>(object);
  std::uintptr_t method_address = 0;
  std::memcpy(&method_address,
              reinterpret_cast<const void*>(table_address + method_offset),
              sizeof(method_address));
#if defined(_M_IX86)
  return call_thiscall_u32_return_raw(
      reinterpret_cast<void*>(method_address), object, argument);
#else
  const auto method = reinterpret_cast<std::uint32_t (*)(
      void*, std::uint32_t)>(method_address);
  return method(object, argument);
#endif
}

std::uint32_t dispatch_vtable_u32x3_return_at(
    void* object, std::size_t method_offset, std::uint32_t first,
    std::uint32_t second, std::uint32_t third) noexcept {
  const auto table_address = *static_cast<const std::uintptr_t*>(object);
  std::uintptr_t method_address = 0;
  std::memcpy(&method_address,
              reinterpret_cast<const void*>(table_address + method_offset),
              sizeof(method_address));
#if defined(_M_IX86)
  return call_thiscall_u32x3_return_raw(
      reinterpret_cast<void*>(method_address), object, first, second, third);
#else
  const auto method = reinterpret_cast<std::uint32_t (*)(
      void*, std::uint32_t, std::uint32_t,
      std::uint32_t)>(method_address);
  return method(object, first, second, third);
#endif
}

std::uint32_t dispatch_vtable_u32x4_return_at(
    void* object, std::size_t method_offset, std::uint32_t first,
    std::uint32_t second, std::uint32_t third,
    std::uint32_t fourth) noexcept {
  const auto table_address = *static_cast<const std::uintptr_t*>(object);
  std::uintptr_t method_address = 0;
  std::memcpy(&method_address,
              reinterpret_cast<const void*>(table_address + method_offset),
              sizeof(method_address));
#if defined(_M_IX86)
  return call_thiscall_u32x4_return_raw(
      reinterpret_cast<void*>(method_address), object, first, second,
      third, fourth);
#else
  const auto method = reinterpret_cast<std::uint32_t (*)(
      void*, std::uint32_t, std::uint32_t, std::uint32_t,
      std::uint32_t)>(method_address);
  return method(object, first, second, third, fourth);
#endif
}

void invoke_thiscall_u32_at(
    std::uintptr_t method_address, void* object,
    std::uint32_t argument) noexcept {
#if defined(_M_IX86)
  call_thiscall_u32_raw(
      reinterpret_cast<void*>(method_address), object, argument);
#else
  const auto method = reinterpret_cast<void (*)(void*, std::uint32_t)>(
      method_address);
  method(object, argument);
#endif
}

void invoke_thiscall_u32x2_at(
    std::uintptr_t method_address, void* object,
    std::uint32_t first, std::uint32_t second) noexcept {
#if defined(_M_IX86)
  (void)call_thiscall_u32x2_return_raw(
      reinterpret_cast<void*>(method_address), object, first, second);
#else
  const auto method = reinterpret_cast<void (*)(
      void*, std::uint32_t, std::uint32_t)>(method_address);
  method(object, first, second);
#endif
}

std::uint32_t dispatch_vtable_20_u32(
    void* object, std::uint32_t argument) noexcept {
  const auto table_address = *static_cast<const std::uintptr_t*>(object);
  std::uintptr_t method_address = 0;
  std::memcpy(&method_address,
              reinterpret_cast<const void*>(table_address + 0x20U),
              sizeof(method_address));
#if defined(_M_IX86)
  return call_thiscall_u32_return_raw(
      reinterpret_cast<void*>(method_address), object, argument);
#else
  const auto method = reinterpret_cast<std::uint32_t (*)(
      void*, std::uint32_t)>(method_address);
  return method(object, argument);
#endif
}

std::uint32_t forward_window_message(
    void* object, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  std::uint32_t result = 0;
  if (message == 0x14U) {
    const auto table_address = *static_cast<const std::uintptr_t*>(object);
    std::uintptr_t method_address = 0;
    std::memcpy(&method_address,
                reinterpret_cast<const void*>(table_address + 0x08U),
                sizeof(method_address));
#if defined(_M_IX86)
    result = call_thiscall_u32_return_raw(
        reinterpret_cast<void*>(method_address), object, wparam);
#else
    const auto method = reinterpret_cast<std::uint32_t (*)(
        void*, std::uint32_t)>(method_address);
    result = method(object, wparam);
#endif
  }
  if (result != 0U) return result;

  const auto table_address = *static_cast<const std::uintptr_t*>(object);
  std::uintptr_t method_address = 0;
  std::memcpy(&method_address,
              reinterpret_cast<const void*>(table_address + 0x04U),
              sizeof(method_address));
#if defined(_M_IX86)
  return call_thiscall_u32x3_return_raw(
      reinterpret_cast<void*>(method_address), object, message, wparam,
      lparam);
#else
  const auto method = reinterpret_cast<std::uint32_t (*)(
      void*, std::uint32_t, std::uint32_t, std::uint32_t)>(method_address);
  return method(object, message, wparam, lparam);
#endif
}

std::uint32_t __fastcall forward_window_message_vtable(
    void* object, void*, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  return forward_window_message(object, message, wparam, lparam);
}

std::uint32_t __fastcall finalize_dialog_message_vtable(
    void* object, void*, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  return ignored_return_finalize_dialog_message(
      object, message, wparam, lparam);
}

namespace {

std::uint32_t forward_nested_message(
    void* object, std::size_t nested_offset, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(object);
  void* const nested = bytes + nested_offset;
  std::uint32_t target = 0;
  std::memcpy(&target, bytes + 4U, sizeof(target));

  const auto nested_table = *static_cast<const std::uintptr_t*>(nested);
  std::uintptr_t nested_method = 0;
  std::memcpy(&nested_method,
              reinterpret_cast<const void*>(nested_table + 0x24U),
              sizeof(nested_method));
#if defined(_M_IX86)
  const auto nested_result = call_thiscall_u32x4_return_raw(
      reinterpret_cast<void*>(nested_method), nested, target, message,
      wparam, lparam);
#else
  const auto nested_call = reinterpret_cast<std::uint32_t (*)(
      void*, std::uint32_t, std::uint32_t, std::uint32_t,
      std::uint32_t)>(nested_method);
  const auto nested_result = nested_call(
      nested, target, message, wparam, lparam);
#endif
  if (nested_result != 0U) return 1U;

  const auto table_address = *static_cast<const std::uintptr_t*>(object);
  std::uintptr_t method_address = 0;
  std::memcpy(&method_address,
              reinterpret_cast<const void*>(table_address + 0x04U),
              sizeof(method_address));
#if defined(_M_IX86)
  return call_thiscall_u32x3_return_raw(
      reinterpret_cast<void*>(method_address), object, message, wparam,
      lparam);
#else
  const auto method = reinterpret_cast<std::uint32_t (*)(
      void*, std::uint32_t, std::uint32_t, std::uint32_t)>(method_address);
  return method(object, message, wparam, lparam);
#endif
}

}  // namespace

std::uint32_t forward_nested_message_main_slot_1(
    void* object, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  return forward_nested_message(object, 0x24U, message, wparam, lparam);
}

std::uint32_t forward_nested_message_main_slot_2(
    void* object, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  return forward_nested_message(object, 0x24U, message, wparam, lparam);
}

std::uint32_t forward_nested_message_main_slot_3(
    void* object, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  return forward_nested_message(object, 0x0cU, message, wparam, lparam);
}

std::int32_t __stdcall compare_via_context(
    std::uint32_t first, std::uint32_t second,
    const std::uint32_t* context) noexcept {
  std::uint32_t object_pointer = 0;
  std::uint32_t reverse = 0;
  std::uint32_t third = 0;
  std::memcpy(&object_pointer, context, sizeof(object_pointer));
  std::memcpy(&reverse, context + 1, sizeof(reverse));
  std::memcpy(&third, context + 2, sizeof(third));
  void* const object = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(object_pointer));

  const auto table_address = *static_cast<const std::uintptr_t*>(object);
  std::uintptr_t method_address = 0;
  std::memcpy(&method_address,
              reinterpret_cast<const void*>(table_address + 0x1cU),
              sizeof(method_address));
#if defined(_M_IX86)
  std::uint32_t result = call_thiscall_u32x3_return_raw(
      reinterpret_cast<void*>(method_address), object, first, second, third);
#else
  const auto method = reinterpret_cast<std::uint32_t (*)(
      void*, std::uint32_t, std::uint32_t, std::uint32_t)>(method_address);
  std::uint32_t result = method(object, first, second, third);
#endif
  if (reverse != 0U) result = 0U - result;
  return static_cast<std::int32_t>(result);
}

std::int32_t compare_via_vtable_54(
    void* object, std::uint32_t first, std::uint32_t second,
    std::uint32_t selector) noexcept {
  std::uint32_t result = 0;
  if (selector == 0xffffffffU) {
    result = first - second;
  } else {
    const auto table_address = *static_cast<const std::uintptr_t*>(object);
    std::uintptr_t method_address = 0;
    std::memcpy(&method_address,
                reinterpret_cast<const void*>(table_address + 0x54U),
                sizeof(method_address));
    const auto second_low = static_cast<std::uint32_t>(
        static_cast<std::uint8_t>(second));
    const auto first_low = static_cast<std::uint32_t>(
        static_cast<std::uint8_t>(first));
    const auto selector_low = static_cast<std::uint32_t>(
        static_cast<std::uint8_t>(selector));
    const auto object_bits = static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(object));
    const auto object_with_selector_low =
        (object_bits & 0xffffff00U) | selector_low;
#if defined(_M_IX86)
    const auto first_result = call_thiscall_u32x2_return_raw(
        reinterpret_cast<void*>(method_address), object, selector,
        second_low);
    const auto first_result_with_first_low =
        (first_result & 0xffffff00U) | first_low;
    const auto second_result = call_thiscall_u32x2_return_raw(
        reinterpret_cast<void*>(method_address), object,
        object_with_selector_low, first_result_with_first_low);
#else
    const auto method = reinterpret_cast<std::uint32_t (*)(
        void*, std::uint32_t, std::uint32_t)>(method_address);
    const auto first_result = method(object, selector, second_low);
    const auto first_result_with_first_low =
        (first_result & 0xffffff00U) | first_low;
    const auto second_result = method(
        object, object_with_selector_low, first_result_with_first_low);
#endif
    result = first_result - second_result;
  }
  return static_cast<std::int32_t>(result);
}

void decrement_and_dispatch(void* object) noexcept {
  auto& counter = *reinterpret_cast<std::uint32_t*>(
      static_cast<std::uint8_t*>(object) + 0x20U);
  counter -= 1U;
  if (static_cast<std::int32_t>(counter) > 0) return;

  counter = 0U;
  const auto table_address = *static_cast<const std::uintptr_t*>(object);
  std::uintptr_t method_address = 0;
  std::memcpy(&method_address,
              reinterpret_cast<const void*>(table_address + 0x40U),
              sizeof(method_address));
#if defined(_M_IX86)
  call_thiscall_noargs_raw(reinterpret_cast<void*>(method_address), object);
#else
  const auto method = reinterpret_cast<void (*)(void*)>(method_address);
  method(object);
#endif
}

void store_and_dispatch(
    void* object, std::uint32_t value, std::uint32_t preserve_value) noexcept {
  auto& stored = *reinterpret_cast<std::uint32_t*>(
      static_cast<std::uint8_t*>(object) + 0x1cU);
  stored = preserve_value == 0U ? 0xffffffffU : value;

  const auto table_address = *static_cast<const std::uintptr_t*>(object);
  std::uintptr_t method_address = 0;
  std::memcpy(&method_address,
              reinterpret_cast<const void*>(table_address + 0x3cU),
              sizeof(method_address));
#if defined(_M_IX86)
  call_thiscall_u32_raw(
      reinterpret_cast<void*>(method_address), object, value);
#else
  const auto method = reinterpret_cast<void (*)(void*, std::uint32_t)>(
      method_address);
  method(object, value);
#endif
}

std::uint32_t optional_callback() noexcept {
  if (callback != nullptr) callback();
  return 1U;
}

void set_callback(OptionalCallback value) noexcept {
  callback = value;
}

void seed_differential_wrapper_global_state(
    std::uint32_t function_address) noexcept {
  switch (function_address) {
    case 0x0042b401U:
    case 0x0042b422U: seed_pattern(wrapper_snapshot_slot_1()); break;
    case 0x0042b440U:
    case 0x0042b461U: seed_pattern(wrapper_snapshot_slot_2()); break;
    case 0x0047435fU: seed_pattern(window_storage()); break;
    case 0x0045f89eU: seed_pattern(field_storage()); break;
    case 0x0041957fU: seed_pattern(zero_storage()); break;
    case 0x0041ef4fU:
    case 0x0041f838U: seed_pattern(string_storage()); break;
    case 0x0041ef8eU: seed_pattern(surface_main_storage()); break;
    case 0x00425b7fU: seed_pattern(surface_snapshot_storage()); break;
    case 0x00449cd2U: seed_pattern(state_seed_storage()); break;
    case 0x00414ec4U:
    case 0x00414f03U:
    case 0x00455ffdU:
    case 0x00415795U:
    case 0x00415890U:
    case 0x00415ad7U:
    case 0x00415b0fU:
    case 0x00415c67U: seed_pattern(state_seed_storage()); break;
    case 0x00480580U: callback = nullptr; break;
    default: break;
  }
}

WrapperGlobalSnapshot wrapper_global_state_snapshot() noexcept {
  WrapperGlobalSnapshot snapshot{
      wrapper_snapshot_slot_1(),
      wrapper_snapshot_slot_2(),
      window_storage(),
      field_storage(),
      zero_storage(),
      string_storage(),
      surface_main_storage(),
      surface_snapshot_storage(),
      {}};
  std::copy_n(state_seed_storage().begin(),
              snapshot.state_seed_differential_wrapper_global_state.size(),
              snapshot.state_seed_differential_wrapper_global_state.begin());
  return snapshot;
}

void initialize_fixed_zero_state() noexcept {
  (void)initialize_zero_state(zero_storage().data());
}

void initialize_fixed_string_state() noexcept {
  (void)clear_u32_pair(string_storage().data());
}

void initialize_fixed_surface_invoke_default_step_slot_1() noexcept {
  (void)initialize_surface_state(surface_main_storage().data());
}

void initialize_fixed_surface_invoke_default_step_slot_2() noexcept {
  (void)initialize_surface_state(surface_snapshot_storage().data());
}

void* identity_object(void* object) noexcept {
  return identity_offset_four_and_return(object);
}

void match_fixed_string_state(
    std::uint32_t first, std::uint32_t second) noexcept {
  (void)match_one_and_global_word(
      string_storage().data(), first, second);
}

void conditionally_store_seven() noexcept {
  if (configuration_byte_is_three()) {
    store_u8_default_store_condition_byte_01(state_seed_storage().data(), 7U);
  }
}

std::uint8_t* fixed_condition_state() noexcept {
  return state_seed_storage().data();
}

void set_differential_fixed_condition_value(
    std::uint32_t address, std::uint32_t value) noexcept {
  constexpr std::uint32_t base = 0x004b3d08U;
  if (address < base ||
      address - base > state_seed_storage().size() - sizeof(value)) {
    return;
  }
  std::memcpy(state_seed_storage().data() + (address - base), &value, sizeof(value));
}

}  // namespace caocao::native
