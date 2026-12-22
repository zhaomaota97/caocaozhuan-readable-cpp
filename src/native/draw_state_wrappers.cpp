#include <caocao/native/draw_state_wrappers.hpp>

#include <caocao/native/campaign_transition_followup_actions.hpp>
#include <caocao/native/draw_state_lifecycle.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

std::uint32_t __cdecl unavailable_draw4(
    std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t) noexcept {
  return 0;
}

std::uint32_t __cdecl unavailable_draw5(
    std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t) noexcept {
  return 0;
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
    &unavailable_draw4,
    &unavailable_draw4,
    &unavailable_draw5,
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
