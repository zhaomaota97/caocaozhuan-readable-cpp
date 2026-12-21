#include <caocao/native/startup_notice_control.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/input_queue.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/startup_attract_loop.hpp>
#include <caocao/native/startup_title_scene.hpp>
#include <caocao/native/startup_window_text.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

std::uint32_t __cdecl unavailable_dispatch(std::uint32_t) noexcept {
  return 0;
}

std::uint32_t __cdecl native_title_dispatch(std::uint32_t mode) noexcept {
  return execute_title_menu_action_42f699(mode, nullptr);
}

std::uint32_t __fastcall unavailable_transition_event(
    void*, void*, std::uint32_t) noexcept {
  return 0;
}

constexpr StartupNoticeControlDependencies kDefaultDependencies = {
    &string_copy_47fc7d,
    &render_action_window_text_47650f,
    &render_notice_window_text_476612,
    &native_title_dispatch,
    &unavailable_transition_event,
    &pump_window_message_47eac4,
};

StartupNoticeControlDependencies dependencies = kDefaultDependencies;
std::array<char, 0x16> action_text{};
std::array<char, 0x16> notice_text{};
std::array<std::uint8_t, 0x3D08> fixed_scene_state{};

void* native_pointer(std::uint32_t address) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(address));
}

}  // namespace

StartupNoticeControlDependencies&
startup_notice_control_dependencies() noexcept {
  return dependencies;
}

void reset_startup_notice_control_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::array<char, 0x16>& action_text_buffer_4a1128() noexcept {
  return action_text;
}

std::array<char, 0x16>& notice_text_buffer_4b0758() noexcept {
  return notice_text;
}

std::array<std::uint8_t, 0x3D08>& fixed_scene_state_492f90() noexcept {
  return fixed_scene_state;
}

void __cdecl route_action_text_40bb48(const char* text) noexcept {
  auto& access = startup_notice_control_dependencies();
  (void)access.copy_47fc7d(action_text.data(), text);
  access.show_action_text_47650f(action_text.data());
  (void)access.dispatch_title_action_42f699(2U);
}

void __cdecl route_notice_text_40bb78(const char* text) noexcept {
  auto& access = startup_notice_control_dependencies();
  (void)access.copy_47fc7d(notice_text.data(), text);
  access.show_notice_text_476612(notice_text.data());
  (void)access.dispatch_title_action_42f699(2U);
}

void __cdecl wait_for_startup_transition_40bba8() noexcept {
  auto& access = startup_notice_control_dependencies();
  auto& transition = attract_transition_state_4abf9c();
  while ((transition & 0x6EU) == 0U) {
    if (transition != 2U) {
      (void)access.wait_transition_event_4180c1(
          native_pointer(0x00492F90U), nullptr, 0U);
    }
  }
}

void __fastcall poll_fixed_scene_count_44c601(
    void* receiver, void* unused_edx) noexcept {
  (void)receiver;
  (void)unused_edx;
  auto& access = startup_notice_control_dependencies();
  auto& state = fixed_scene_state_492f90();
  const auto count = static_cast<std::int32_t>(field_u32_410990(state.data()));
  for (std::int32_t index = 0; index < count; ++index) {
    (void)access.wait_transition_event_4180c1(
        native_pointer(0x00492F90U), nullptr, 0U);
    access.pump_message_47eac4();
    if (field_u32_44f7b0(state.data()) == 0U) {
      break;
    }
  }
}

}  // namespace caocao::native
