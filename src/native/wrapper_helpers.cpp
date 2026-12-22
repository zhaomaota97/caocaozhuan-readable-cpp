#include <caocao/native/wrapper_helpers.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/session_initialization.hpp>

#include <atomic>
#include <cstring>

namespace caocao::native {

namespace {

std::array<std::uint8_t, 0x79> fixed_six_stride_state_4b6930{};
std::array<std::uint8_t, 0x04> state_4ac538{};
std::array<std::uint8_t, 0x04> state_4ac640{};
std::array<std::uint8_t, 0x24> window_state_4b69b8{};
std::array<std::uint8_t, 0x0c> field_state_4b6028{};
std::array<std::uint8_t, 0x11> zero_state_496f38{};
std::array<std::uint8_t, 0x18> string_state_497a78{};
std::array<std::uint8_t, 0x40> surface_state_497aa0{};
std::array<std::uint8_t, 0x40> surface_state_497fb0{};
std::array<std::uint8_t, 0x12> state_4b3d08{};
Callback480580 callback_4bcbf0 = nullptr;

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

void* clear_six_stride_and_return_4731ec(void* object) noexcept {
  clear_six_stride_state_473179(object);
  return object;
}

void* clear_fixed_six_stride_47316a() noexcept {
  return clear_six_stride_and_return_4731ec(
      fixed_six_stride_state_4b6930.data());
}

void clear_fixed_six_stride_473160() noexcept {
  (void)clear_fixed_six_stride_47316a();
}

void fixed_identity_4927f0_4036ea() noexcept {
  static std::array<std::uint8_t, 0x426> object_4927f0{};
  (void)identity_offset_425_and_return_406580(object_4927f0.data());
}

void fixed_identity_4927f0_4036e0() noexcept {
  fixed_identity_4927f0_4036ea();
}

void fixed_identity_497af8_41feba() noexcept {
  static std::array<std::uint8_t, 0x2cc> object_497af8{};
  (void)identity_offset_2cb_and_return_425a90(object_497af8.data());
}

void fixed_identity_497af8_41feb0() noexcept {
  fixed_identity_497af8_41feba();
}

std::array<std::uint8_t, 0x79> fixed_six_stride_state_snapshot() noexcept {
  return fixed_six_stride_state_4b6930;
}

std::array<std::uint8_t, 0x18>& fixed_string_state_497a78() noexcept {
  return string_state_497a78;
}

std::array<std::uint8_t, 0x11>& fixed_zero_state_496f38() noexcept {
  return zero_state_496f38;
}

void set_differential_fixed_six_stride_value(
    std::uint32_t address, std::uint32_t value) noexcept {
  constexpr std::uint32_t base = 0x004b6930U;
  if (address < base ||
      address - base > fixed_six_stride_state_4b6930.size() - sizeof(value)) {
    return;
  }
  std::memcpy(fixed_six_stride_state_4b6930.data() + (address - base),
              &value, sizeof(value));
}

void* identity_and_return_44f940(void* object) noexcept {
  (void)pointer_self_45f710(object);
  return object;
}

void* clear_first_u32_and_return_4032b0(void* object) noexcept {
  return clear_first_u32_403320(object);
}

void* identity_offset_four_and_return_418ac0(void* object) noexcept {
  (void)pointer_self_45f710(
      static_cast<const std::uint8_t*>(object) + 4U);
  return object;
}

void* identity_offset_2cb_and_return_425a90(void* object) noexcept {
  (void)pointer_self_45f710(
      static_cast<const std::uint8_t*>(object) + 0x2cbU);
  return object;
}

void* identity_offset_425_and_return_406580(void* object) noexcept {
  (void)pointer_self_45f710(
      static_cast<const std::uint8_t*>(object) + 0x425U);
  return object;
}

void* set_word_ffff_and_clear_byte_42b4b0(void* object) noexcept {
  set_word_ffff_42aab0(object);
  static_cast<std::uint8_t*>(object)[8] = 0;
  return object;
}

std::uint32_t query_word_bit_44f860(
    const void* object, std::uint32_t value) noexcept {
  return word_bit_and_value_44f7f0(
      static_cast<const std::uint8_t*>(object) + 0x3d08U, value);
}

std::uint32_t query_word_bit_44f7d0(
    const void* object, std::uint32_t value) noexcept {
  return word_bit_and_value_44f7f0(
      static_cast<const std::uint8_t*>(object) + 0x3d04U, value);
}

std::uint32_t small_record_entry_40beb8(
    std::uint32_t index) noexcept {
  return index < 0x68U ? 0x004a1140U + index * 0x19U : 0U;
}

void clear_fixed_u32_4ac538_42b401() noexcept {
  (void)clear_first_u32_and_return_4032b0(state_4ac538.data());
}

void clear_fixed_u32_4ac640_42b440() noexcept {
  (void)clear_first_u32_and_return_4032b0(state_4ac640.data());
}

void __cdecl decode_fixed_unit_resource_40bc1a(
    std::uint32_t index, std::uint8_t* output) noexcept {
  if (index < 0x73U) {
    (void)decompress_lzss_resource_41fc89(
        state_4ac640.data(), static_cast<std::int32_t>(index), output);
  }
}

void __cdecl decode_fixed_ui_resource_41e6e2(
    std::uint32_t index, std::uint8_t* output) noexcept {
  (void)decompress_lzss_resource_41fc89(
      state_4ac538.data(), static_cast<std::int32_t>(index), output);
}

void destroy_fixed_handle_4ac538_42b422() noexcept {
  (void)destroy_action_record_4032d0(
      reinterpret_cast<std::uint32_t*>(state_4ac538.data()));
}

void destroy_fixed_handle_4ac640_42b461() noexcept {
  (void)destroy_action_record_4032d0(
      reinterpret_cast<std::uint32_t*>(state_4ac640.data()));
}

void destroy_fixed_handle_4ae4bc_42b4a0() noexcept {
  (void)release_owned_handle_418f49(fixed_owned_handle_4ae4bc());
}

void initialize_fixed_window_47435f() noexcept {
  (void)initialize_window_state_474a70(window_state_4b69b8.data());
}

void initialize_fixed_fields_45f89e() noexcept {
  (void)initialize_three_fields_461c40(field_state_4b6028.data());
}

void exchange_u32_4036a0(void* object, std::uint32_t value) noexcept {
  auto& destination = *static_cast<std::uint32_t*>(object);
  (void)std::atomic_ref<std::uint32_t>(destination).exchange(
      value, std::memory_order_seq_cst);
}

void dispatch_vtable_38_472b60(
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

void repeat_callback_403380(std::uint32_t, std::uint32_t,
                            std::int32_t count,
                            Callback403380 callback) noexcept {
  while (--count >= 0) callback();
}

void invoke_startup_callback_range_481720(
    const StartupCallback481720* begin,
    const StartupCallback481720* end) noexcept {
  auto cursor = reinterpret_cast<std::uintptr_t>(begin);
  const auto limit = reinterpret_cast<std::uintptr_t>(end);
  while (cursor < limit) {
    StartupCallback481720 callback = nullptr;
    std::memcpy(&callback, reinterpret_cast<const void*>(cursor),
                sizeof(callback));
    if (callback != nullptr) callback();
    cursor += sizeof(StartupCallback481720);
  }
}

void invoke_startup_initializers_481600(
    StartupCallbackTable481600& state) noexcept {
  if (state.optional_4bd894 != nullptr) state.optional_4bd894();
  invoke_startup_callback_range_481720(
      state.initializers_48b120.data(),
      state.initializers_48b120.data() + state.initializers_48b120.size());
  invoke_startup_callback_range_481720(
      state.initializers_48b000.data(),
      state.initializers_48b000.data() + state.initializers_48b000.size());
}

std::int32_t compare_case_insensitive_481750(
    const std::uint8_t* left, const std::uint8_t* right,
    CaseFold481750 case_fold) noexcept {
  const auto fold_ascii = [](std::uint8_t value) noexcept {
    return static_cast<std::uint8_t>(
        value >= 0x41U && value <= 0x5aU ? value + 0x20U : value);
  };
  for (;;) {
    const auto left_value = *left++;
    const auto right_value = *right++;
    if (left_value == right_value) {
      if (right_value == 0U) return 0;
      continue;
    }
    const auto folded_left =
        case_fold == nullptr ? fold_ascii(left_value) : case_fold(left_value);
    const auto folded_right =
        case_fold == nullptr ? fold_ascii(right_value) : case_fold(right_value);
    if (folded_left == folded_right) {
      if (folded_right == 0U) return 0;
      continue;
    }
    return folded_left < folded_right ? -1 : 1;
  }
}

void dispatch_vtable_04_args3_40e2c0(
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

std::uint32_t dispatch_vtable_10_46dbfc(void* object) noexcept {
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

std::uint32_t dispatch_vtable_14_u32_4640cd(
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

std::uint32_t forward_window_message_462987(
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

std::uint32_t forward_nested_message_46ea3d(
    void* object, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  return forward_nested_message(object, 0x24U, message, wparam, lparam);
}

std::uint32_t forward_nested_message_46eb1a(
    void* object, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  return forward_nested_message(object, 0x24U, message, wparam, lparam);
}

std::uint32_t forward_nested_message_46ee94(
    void* object, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  return forward_nested_message(object, 0x0cU, message, wparam, lparam);
}

std::int32_t compare_via_context_46cfc3(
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

std::int32_t compare_via_vtable_54_46cb68(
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

void decrement_and_dispatch_463e95(void* object) noexcept {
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

void store_and_dispatch_464d2b(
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

std::uint32_t optional_callback_480580() noexcept {
  if (callback_4bcbf0 != nullptr) callback_4bcbf0();
  return 1U;
}

void set_callback_480580(Callback480580 callback) noexcept {
  callback_4bcbf0 = callback;
}

void seed_differential_wrapper_global_state(
    std::uint32_t function_address) noexcept {
  switch (function_address) {
    case 0x0042b401U:
    case 0x0042b422U: seed_pattern(state_4ac538); break;
    case 0x0042b440U:
    case 0x0042b461U: seed_pattern(state_4ac640); break;
    case 0x0047435fU: seed_pattern(window_state_4b69b8); break;
    case 0x0045f89eU: seed_pattern(field_state_4b6028); break;
    case 0x0041957fU: seed_pattern(zero_state_496f38); break;
    case 0x0041ef4fU:
    case 0x0041f838U: seed_pattern(string_state_497a78); break;
    case 0x0041ef8eU: seed_pattern(surface_state_497aa0); break;
    case 0x00425b7fU: seed_pattern(surface_state_497fb0); break;
    case 0x00449cd2U: seed_pattern(state_4b3d08); break;
    case 0x00414ec4U:
    case 0x00414f03U:
    case 0x00455ffdU:
    case 0x00415795U:
    case 0x00415890U:
    case 0x00415ad7U:
    case 0x00415b0fU:
    case 0x00415c67U: seed_pattern(state_4b3d08); break;
    case 0x00480580U: callback_4bcbf0 = nullptr; break;
    default: break;
  }
}

WrapperGlobalSnapshot wrapper_global_state_snapshot() noexcept {
  return {state_4ac538, state_4ac640, window_state_4b69b8,
          field_state_4b6028, zero_state_496f38, string_state_497a78,
          surface_state_497aa0, surface_state_497fb0, state_4b3d08};
}

void initialize_fixed_zero_state_41957f() noexcept {
  (void)initialize_zero_state_41a130(zero_state_496f38.data());
}

void initialize_fixed_string_state_41ef4f() noexcept {
  (void)clear_u32_pair_41f980(string_state_497a78.data());
}

void initialize_fixed_surface_497aa0_41ef8e() noexcept {
  (void)initialize_surface_state_41f8e0(surface_state_497aa0.data());
}

void initialize_fixed_surface_497fb0_425b7f() noexcept {
  (void)initialize_surface_state_41f8e0(surface_state_497fb0.data());
}

void* identity_object_418aa0(void* object) noexcept {
  return identity_offset_four_and_return_418ac0(object);
}

void match_fixed_string_state_41f838(
    std::uint32_t first, std::uint32_t second) noexcept {
  (void)match_one_and_global_word_41f480(
      string_state_497a78.data(), first, second);
}

void conditionally_store_seven_449cd2() noexcept {
  if (global_byte_4ac63c_equals_3_40b922()) {
    store_u8_40be20(state_4b3d08.data(), 7U);
  }
}

std::uint8_t* fixed_condition_state_4b3d08() noexcept {
  return state_4b3d08.data();
}

void set_differential_fixed_condition_value(
    std::uint32_t address, std::uint32_t value) noexcept {
  constexpr std::uint32_t base = 0x004b3d08U;
  if (address < base ||
      address - base > state_4b3d08.size() - sizeof(value)) {
    return;
  }
  std::memcpy(state_4b3d08.data() + (address - base), &value, sizeof(value));
}

}  // namespace caocao::native
