#include <caocao/native/startup_notice_control.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/input_queue.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/sequence_control_flow.hpp>
#include <caocao/native/startup_attract_loop.hpp>
#include <caocao/native/startup_title_scene.hpp>
#include <caocao/native/startup_window_text.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kFixedSceneStateBase = 0x00492F90U;
constexpr std::uintptr_t kFollowingFixedText = 0x00496CA0U;
static_assert(kFixedSceneStateSize ==
              kFollowingFixedText - kFixedSceneStateBase);

std::uint32_t __cdecl unavailable_dispatch(std::uint32_t) noexcept {
  return 0;
}

std::uint32_t __cdecl native_title_dispatch(
    std::uint32_t mode, std::uint32_t text) noexcept {
  return execute_title_message(
      mode, reinterpret_cast<const void*>(static_cast<std::uintptr_t>(text)));
}

std::uint32_t __fastcall default_transition_event(
    void* receiver, void* unused_edx, std::uint32_t) noexcept {
  return process_sequence_control(receiver, unused_edx);
}

constexpr StartupNoticeControlDependencies kDefaultDependencies = {
    &string_copy,
    &render_action_window_text,
    &render_notice_window_text,
    &native_title_dispatch,
    &default_transition_event,
    &pump_window_message,
};

StartupNoticeControlDependencies dependencies = kDefaultDependencies;
std::array<char, 0x16> action_text{};
std::array<char, 0x16> notice_text{};
std::array<std::uint8_t, kFixedSceneStateSize> fixed_scene_state_storage{};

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

std::array<char, 0x16>& action_text_buffer() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::array<char, 0x16>*>(0x004A1128U);
  }
  return action_text;
}

std::array<char, 0x16>& notice_text_buffer() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::array<char, 0x16>*>(0x004B0758U);
  }
  return notice_text;
}

std::array<std::uint8_t, kFixedSceneStateSize>& fixed_scene_state() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::array<std::uint8_t,
                                         kFixedSceneStateSize>*>(
        kFixedSceneStateBase);
  }
  return fixed_scene_state_storage;
}

void __cdecl route_action_text(const char* text) noexcept {
  auto& access = startup_notice_control_dependencies();
  auto& buffer = action_text_buffer();
  (void)access.copy_action_delta_format_dependencies(buffer.data(), text);
  access.show_action_text(buffer.data());
  (void)access.dispatch_title_action(
      2U, static_cast<std::uint32_t>(
              reinterpret_cast<std::uintptr_t>(text)));
}

void __cdecl route_notice_text(const char* text) noexcept {
  auto& access = startup_notice_control_dependencies();
  auto& buffer = notice_text_buffer();
  (void)access.copy_action_delta_format_dependencies(buffer.data(), text);
  access.show_notice_text(buffer.data());
  (void)access.dispatch_title_action(
      2U, static_cast<std::uint32_t>(
              reinterpret_cast<std::uintptr_t>(text)));
}

void __cdecl wait_for_startup_transition() noexcept {
  auto& access = startup_notice_control_dependencies();
  auto& transition = attract_transition_state();
  while ((transition & 0x6EU) == 0U) {
    if (transition != 2U) {
      (void)access.wait_transition_event(
          native_pointer(0x00492F90U), nullptr, 0U);
    }
  }
}

void __fastcall poll_fixed_scene_count(
    void* receiver, void* unused_edx) noexcept {
  (void)receiver;
  (void)unused_edx;
  auto& access = startup_notice_control_dependencies();
  auto& state = fixed_scene_state();
  const auto count = static_cast<std::int32_t>(field_u32_poll_fixed_scene_count_slot_1(state.data()));
  for (std::int32_t index = 0; index < count; ++index) {
    (void)access.wait_transition_event(
        native_pointer(0x00492F90U), nullptr, 0U);
    access.pump_message();
    if (field_u32_poll_fixed_scene_count_slot_2(state.data()) == 0U) {
      break;
    }
  }
}

}  // namespace caocao::native
