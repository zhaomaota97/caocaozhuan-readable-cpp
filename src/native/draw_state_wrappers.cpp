#include <caocao/native/draw_state_wrappers.hpp>

#include <caocao/native/campaign_transition_followup_actions.hpp>
#include <caocao/native/draw_state_lifecycle.hpp>
#include <caocao/native/window_paint_forwarders.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

std::uint32_t __cdecl draw_window_border_adapter(
    std::uint32_t device_context, std::uint32_t window,
    std::uint32_t mode, std::uint32_t rectangle) noexcept {
  draw_window_border_default(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(device_context)),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(window)),
      static_cast<std::int32_t>(mode),
      reinterpret_cast<std::int32_t*>(
          static_cast<std::uintptr_t>(rectangle)));
  return 0U;
}

std::uint32_t __cdecl draw_window_styled_border_adapter(
    std::uint32_t device_context, std::uint32_t window,
    std::uint32_t mode, std::uint32_t rectangle) noexcept {
  draw_window_styled_border_default(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(device_context)),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(window)),
      static_cast<std::int32_t>(mode),
      reinterpret_cast<std::int32_t*>(
          static_cast<std::uintptr_t>(rectangle)));
  return 0U;
}

std::uint32_t __cdecl draw_window_owner_draw_adapter(
    std::uint32_t device_context, std::uint32_t window,
    std::uint32_t mode, std::uint32_t parameters,
    std::uint32_t rectangle) noexcept {
  draw_window_owner_draw_default(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(device_context)),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(window)),
      static_cast<std::int32_t>(mode),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(parameters)),
      reinterpret_cast<std::int32_t*>(
          static_cast<std::uintptr_t>(rectangle)));
  return 0U;
}

std::uint32_t __fastcall default_insert_triplet(
    void* receiver, void* unused_edx, std::uint32_t first,
    std::uint32_t second, std::uint32_t third) noexcept {
  return insert_campaign_transition_request(
      receiver, unused_edx, static_cast<std::uint8_t>(first),
      static_cast<std::uint8_t>(second), static_cast<std::uint8_t>(third));
}

std::uint32_t __fastcall unavailable_cleanup(void*, void*) noexcept {
  return 0;
}

constexpr DrawStateWrapperDependencies kDefaultDependencies = {
    &draw_window_border_adapter,
    &draw_window_styled_border_adapter,
    &draw_window_owner_draw_adapter,
    &default_insert_triplet,
    &cleanup_draw_state,
};

DrawStateWrapperDependencies dependencies = kDefaultDependencies;

void* offset_pointer(void* receiver, std::uintptr_t offset) noexcept {
  return reinterpret_cast<void*>(
      reinterpret_cast<std::uintptr_t>(receiver) + offset);
}

}  // namespace

DrawStateWrapperDependencies&
draw_state_wrapper_dependencies() noexcept {
  return dependencies;
}

void reset_draw_state_wrapper_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall draw_state_run_slot_1(
    void*, void*, std::uint32_t device_context,
    std::uint32_t window) noexcept {
  return draw_state_wrapper_dependencies().draw_draw_state_wrapper_dependencies_slot_1(
      device_context, window, 1U, 0U);
}

std::uint32_t __fastcall draw_state_default_draw_state(
    void*, void*, std::uint32_t device_context,
    std::uint32_t window) noexcept {
  return draw_state_wrapper_dependencies().draw_draw_state_wrapper_dependencies_slot_2(
      device_context, window, 1U, 0U);
}

std::uint32_t __fastcall draw_state_run_slot_2(
    void*, void*, std::uint32_t device_context,
    std::uint32_t window) noexcept {
  return draw_state_wrapper_dependencies().draw_draw_state_wrapper_dependencies_slot_3(
      device_context, window, 1U, 0U, 0U);
}

std::uint32_t __fastcall insert_triplet(
    void* receiver, void*, std::uint32_t packed) noexcept {
  return draw_state_wrapper_dependencies().insert(
      receiver, nullptr, packed & 0xFFU,
      (packed >> 8U) & 0xFFU, (packed >> 16U) & 0xFFU);
}

std::uint32_t __fastcall cleanup_subobject(
    void* receiver, void*) noexcept {
  return draw_state_wrapper_dependencies().cleanup(
      offset_pointer(receiver, 0x0CU), nullptr);
}

}  // namespace caocao::native
