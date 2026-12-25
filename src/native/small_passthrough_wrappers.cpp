#include <caocao/native/small_passthrough_wrappers.hpp>

#include <caocao/native/campaign_transition_flow.hpp>
#include <caocao/native/cd_audio_state.hpp>
#include <caocao/native/composite_constructors.hpp>
#include <caocao/native/draw_state_wrappers.hpp>
#include <caocao/native/exit_dispatch.hpp>
#include <caocao/native/micro_wrappers.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/sequence_object_lifecycle.hpp>
#include <caocao/native/startup_window_text.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

std::uint32_t __cdecl render_campaign_transition_adapter() noexcept {
  render_campaign_transition_flow();
  return 0U;
}

std::uint32_t __cdecl render_action_window_text_adapter(
    void* argument) noexcept {
  render_action_window_text(static_cast<char*>(argument));
  return 0U;
}

std::uint32_t __cdecl render_notice_window_text_adapter(
    void* argument) noexcept {
  render_notice_window_text(static_cast<char*>(argument));
  return 0U;
}

std::uint32_t __fastcall destroy_sequence_storage_adapter(
    void* receiver, void* unused_edx) noexcept {
  destroy_sequence_storage(receiver, unused_edx);
  return 0U;
}

std::uint32_t __cdecl exit_process_dispatch_adapter(
    std::uint32_t code, std::uint32_t second,
    std::uint32_t third) noexcept {
  exit_process_dispatch(code, second, third);
  return 0;
}

std::uint32_t __fastcall destroy_windows_object_adapter(
    void* receiver, void*) noexcept {
  destroy_windows_object(receiver);
  return 0;
}

std::uint32_t __fastcall terminate_cd_audio_adapter(
    void* receiver, void*) noexcept {
  return terminate_cd_audio(receiver, nullptr);
}

std::uint32_t __fastcall stop_cd_audio_adapter(
    void* receiver, void*) noexcept {
  return stop_cd_audio(receiver);
}

std::uint32_t __fastcall destroy_window_image_range_adapter(
    void* receiver, void*) noexcept {
  destroy_window_image_range(receiver, nullptr);
  return 0U;
}

constexpr SmallPassthroughWrapperDependencies kDefaultDependencies = {
    &render_campaign_transition_adapter,
    &render_action_window_text_adapter,
    &render_notice_window_text_adapter,
    &exit_process_dispatch_adapter,
    &cleanup_subobject,
    &destroy_sequence_storage_adapter,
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

std::uint32_t __cdecl render_campaign_transition_flow_and_return_one() noexcept {
  (void)small_passthrough_wrapper_dependencies().call_small_passthrough_wrapper_dependencies_slot_1();
  return 1U;
}

std::uint32_t __cdecl invoke_fixed_default_compact_text() noexcept {
  return small_passthrough_wrapper_dependencies().call_small_passthrough_wrapper_dependencies_slot_2(
      fixed_argument(0x004B7514U));
}

std::uint32_t __cdecl invoke_fixed_default_wait() noexcept {
  return small_passthrough_wrapper_dependencies().call_small_passthrough_wrapper_dependencies_slot_3(
      fixed_argument(0x004B7518U));
}

std::uint32_t __cdecl exit_dispatch_run_slot_1(std::uint32_t code) noexcept {
  return small_passthrough_wrapper_dependencies().call_exit_dispatch(code, 0U, 0U);
}

std::uint32_t __cdecl exit_dispatch_run_slot_2(std::uint32_t code) noexcept {
  return small_passthrough_wrapper_dependencies().call_exit_dispatch(code, 1U, 0U);
}

std::uint32_t __fastcall destroy_destroy_lambda_members(
    void* receiver, void* unused_edx) noexcept {
  return small_passthrough_wrapper_dependencies().call_run_slot_1(
      receiver, unused_edx);
}

std::uint32_t __fastcall destroy_run_slot_1(
    void* receiver, void* unused_edx) noexcept {
  return small_passthrough_wrapper_dependencies().call_small_passthrough_wrapper_dependencies_slot_4(
      receiver, unused_edx);
}

std::uint32_t __fastcall destroy_run_slot_2(
    void* receiver, void* unused_edx) noexcept {
  return small_passthrough_wrapper_dependencies().call_small_passthrough_wrapper_dependencies_slot_5(
      receiver, unused_edx);
}

std::uint32_t __fastcall destroy_run_slot_3(
    void* receiver, void* unused_edx) noexcept {
  return small_passthrough_wrapper_dependencies().call_small_passthrough_wrapper_dependencies_slot_6(
      receiver, unused_edx);
}

std::uint32_t __fastcall initialize_test_terminate_default_chain(
    void* receiver, void* unused_edx) noexcept {
  return small_passthrough_wrapper_dependencies().call_small_passthrough_wrapper_dependencies_slot_7(
      receiver, unused_edx);
}

std::uint32_t __fastcall destroy_system_close_audio(
    void* receiver, void* unused_edx) noexcept {
  return small_passthrough_wrapper_dependencies().call_micro_wrapper_dependencies_slot_7(
      receiver, unused_edx);
}

}  // namespace caocao::native
