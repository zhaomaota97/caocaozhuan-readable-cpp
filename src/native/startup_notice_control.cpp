#include <caocao/native/startup_notice_control.hpp>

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

std::uint32_t __fastcall unavailable_transition_event(void*, void*) noexcept {
  return 0;
}

constexpr StartupNoticeControlDependencies kDefaultDependencies = {
    &string_copy_47fc7d,
    &render_action_window_text_47650f,
    &render_notice_window_text_476612,
    &native_title_dispatch,
    &unavailable_transition_event,
};

StartupNoticeControlDependencies dependencies = kDefaultDependencies;
std::array<char, 0x16> action_text{};
std::array<char, 0x16> notice_text{};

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
          native_pointer(0x00492F90U), nullptr);
    }
  }
}

}  // namespace caocao::native
