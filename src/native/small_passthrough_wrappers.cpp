#include <caocao/native/small_passthrough_wrappers.hpp>

#include <caocao/native/cd_audio_state.hpp>
#include <caocao/native/composite_constructors.hpp>
#include <caocao/native/draw_state_wrappers.hpp>
#include <caocao/native/micro_wrappers.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

std::uint32_t __fastcall unavailable_method(void*, void*) noexcept {
  return 0;
}

std::uint32_t __cdecl unavailable_no_arg() noexcept {
  return 0;
}

std::uint32_t __cdecl unavailable_pointer(void*) noexcept {
  return 0;
}

std::uint32_t __cdecl unavailable_exit(std::uint32_t, std::uint32_t,
                                       std::uint32_t) noexcept {
  return 0;
}

std::uint32_t __fastcall destroy_windows_object_adapter(
    void* receiver, void*) noexcept {
  destroy_windows_object_475790(receiver);
  return 0;
}

std::uint32_t __fastcall terminate_cd_audio_adapter(
    void* receiver, void*) noexcept {
  return terminate_cd_audio_47443f(receiver, nullptr);
}

std::uint32_t __fastcall stop_cd_audio_adapter(
    void* receiver, void*) noexcept {
  return stop_cd_audio_4744d4(receiver);
}

std::uint32_t __fastcall destroy_window_image_range_adapter(
    void* receiver, void*) noexcept {
  destroy_window_image_range_4726a0(receiver, nullptr);
  return 0U;
}

constexpr SmallPassthroughWrapperDependencies kDefaultDependencies = {
    &unavailable_no_arg,
    &unavailable_pointer,
    &unavailable_pointer,
    &unavailable_exit,
    &cleanup_subobject_40e460,
    &unavailable_method,
    &destroy_windows_object_adapter,
    &destroy_window_image_range_adapter,
    &terminate_cd_audio_adapter,
    &stop_cd_audio_adapter,
};

SmallPassthroughWrapperDependencies dependencies = kDefaultDependencies;

void* fixed_argument(std::uintptr_t address) noexcept {
  return reinterpret_cast<void*>(address);
}

}  // namespace

SmallPassthroughWrapperDependencies&
small_passthrough_wrapper_dependencies() noexcept {
  return dependencies;
}

void reset_small_passthrough_wrapper_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl call_33359_and_return_one_41590d() noexcept {
  (void)small_passthrough_wrapper_dependencies().call_33359();
  return 1U;
}

std::uint32_t __cdecl invoke_fixed_4b7514_476870() noexcept {
  return small_passthrough_wrapper_dependencies().call_7650f(
      fixed_argument(0x004B7514U));
}

std::uint32_t __cdecl invoke_fixed_4b7518_476882() noexcept {
  return small_passthrough_wrapper_dependencies().call_76612(
      fixed_argument(0x004B7518U));
}

std::uint32_t __cdecl exit_dispatch_481630(std::uint32_t code) noexcept {
  return small_passthrough_wrapper_dependencies().call_81670(code, 0U, 0U);
}

std::uint32_t __cdecl exit_dispatch_481650(std::uint32_t code) noexcept {
  return small_passthrough_wrapper_dependencies().call_81670(code, 1U, 0U);
}

std::uint32_t __fastcall destroy_40df90(
    void* receiver, void* unused_edx) noexcept {
  return small_passthrough_wrapper_dependencies().call_40e460(
      receiver, unused_edx);
}

std::uint32_t __fastcall destroy_418a10(
    void* receiver, void* unused_edx) noexcept {
  return small_passthrough_wrapper_dependencies().call_18b40(
      receiver, unused_edx);
}

std::uint32_t __fastcall destroy_472660(
    void* receiver, void* unused_edx) noexcept {
  return small_passthrough_wrapper_dependencies().call_75790(
      receiver, unused_edx);
}

std::uint32_t __fastcall destroy_472680(
    void* receiver, void* unused_edx) noexcept {
  return small_passthrough_wrapper_dependencies().call_726a0(
      receiver, unused_edx);
}

std::uint32_t __fastcall initialize_4743ce(
    void* receiver, void* unused_edx) noexcept {
  return small_passthrough_wrapper_dependencies().call_7443f(
      receiver, unused_edx);
}

std::uint32_t __fastcall destroy_474619(
    void* receiver, void* unused_edx) noexcept {
  return small_passthrough_wrapper_dependencies().call_744d4(
      receiver, unused_edx);
}

}  // namespace caocao::native
