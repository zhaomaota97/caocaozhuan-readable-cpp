#include <caocao/native/runtime_bridge_helpers.hpp>

#include <caocao/native/timing_wait.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kEventScene_492788 = 0x00492788U;
constexpr std::uint32_t kTimingObject_4b1b18 = 0x004B1B18U;

void __fastcall native_render_scene_403014(
    void* scene, void* unused_edx, std::int32_t center_x,
    std::int32_t center_y) noexcept {
  using Entry = void (__fastcall*)(void*, void*, std::int32_t, std::int32_t);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x00403014U))(
      scene, unused_edx, center_x, center_y);
}

std::uint32_t __fastcall native_forward_overview_468ebe(
    void* receiver, void* unused_edx, const std::uint8_t* message) noexcept {
  using Entry = std::uint32_t (__fastcall*)(
      void*, void*, const std::uint8_t*);
  return reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x00468EBEU))(
      receiver, unused_edx, message);
}

constexpr RuntimeBridgeHelperDependencies kDefaultDependencies = {
    &native_render_scene_403014,
    &set_timing_deadline_403340,
    &wait_for_timing_42c4e0,
    &native_forward_overview_468ebe,
};

RuntimeBridgeHelperDependencies dependencies = kDefaultDependencies;

template <typename T>
T* fixed_pointer(std::uint32_t address) noexcept {
  return reinterpret_cast<T*>(static_cast<std::uintptr_t>(address));
}

}  // namespace

RuntimeBridgeHelperDependencies& runtime_bridge_helper_dependencies() noexcept {
  return dependencies;
}

void reset_runtime_bridge_helper_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall present_scene_event_421879(
    void* unused_receiver, void* unused_edx, std::int32_t center_x,
    std::int32_t center_y) noexcept {
  (void)unused_receiver;
  (void)unused_edx;
  auto& hooks = runtime_bridge_helper_dependencies();
  hooks.render_scene_403014(
      fixed_pointer<void>(kEventScene_492788), nullptr, center_x, center_y);
  hooks.set_deadline_403340(
      fixed_pointer<void>(kTimingObject_4b1b18), nullptr, 4U);
  hooks.pump_42c4e0();
}

std::uint32_t __fastcall send_overview_message_4698af(
    void* receiver, void* unused_edx) noexcept {
  (void)unused_edx;
  constexpr std::array<std::uint8_t, 8> message = {
      0xFFU, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U,
  };
  return runtime_bridge_helper_dependencies().forward_overview_468ebe(
      receiver, nullptr, message.data());
}

}  // namespace caocao::native
