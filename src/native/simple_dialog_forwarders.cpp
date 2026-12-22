#include <caocao/native/simple_dialog_forwarders.hpp>

#include <caocao/native/action_panel_main_render.hpp>
#include <caocao/native/window_state.hpp>

#include <array>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

void __fastcall default_reset_simple_dialog_forwarders(
    void* receiver, void*, std::uint32_t mode, std::uint32_t unit_index,
    std::uint32_t selected_index) noexcept {
  render_action_panel_default_render_slot_1(
      receiver, nullptr, static_cast<std::uint8_t>(mode),
      static_cast<std::uint8_t>(unit_index),
      static_cast<std::uint8_t>(selected_index));
}

void __fastcall unavailable_update(
    void*, void*, std::uint32_t) noexcept {}

int __stdcall unavailable_end_dialog(void*, int) noexcept {
  return 0;
}

void __fastcall unavailable_dispatch_simple_dialog_forwarders_slot_1(
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t) noexcept {}

void __fastcall unavailable_dispatch_simple_dialog_forwarders_slot_2(
    void*, void*, std::uint32_t, const std::uint32_t*) noexcept {}

constexpr SimpleDialogForwarderDependencies kDefaultDependencies = {
    &default_reset_simple_dialog_forwarders,
    &unavailable_update,
    &unavailable_end_dialog,
    &unavailable_dispatch_simple_dialog_forwarders_slot_1,
    &unavailable_dispatch_simple_dialog_forwarders_slot_2,
};

SimpleDialogForwarderDependencies dependencies = kDefaultDependencies;

}  // namespace

SimpleDialogForwarderDependencies&
simple_dialog_forwarder_dependencies() noexcept {
  return dependencies;
}

void reset_simple_dialog_forwarder_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall reset_forwarded_object(
    void* receiver, void* unused_edx) noexcept {
  (void)unused_edx;
  dependencies.reset_simple_dialog_forwarders(receiver, nullptr, 0U, 0xFFU, 0xFFU);
}

void __fastcall close_forwarded_dialog(
    void* receiver, void* unused_edx, std::uint32_t value) noexcept {
  (void)unused_edx;
  dependencies.update_simple_dialog_forwarder_dependencies(receiver, nullptr, value & 0xFFU);

  std::uint32_t window = 0;
  std::memcpy(&window, receiver, sizeof(window));
  (void)dependencies.end_dialog(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(window)), 0);
}

void __fastcall dispatch_byte_pair(
    void* receiver, void* unused_edx, const std::uint8_t* bytes,
    std::uint32_t first, std::uint32_t second) noexcept {
  (void)unused_edx;
  // The original body writes the pair bytes into AL/DL immediately before
  // each push. Only the low byte is replaced, so the upper bits of the pair
  // address and of `second` survive into the callee arguments.
  const std::uint32_t packed_first =
      (static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(bytes)) &
       0xFFFFFF00U) |
      bytes[0];
  const std::uint32_t packed_second = (second & 0xFFFFFF00U) | bytes[1];
  dependencies.dispatch_simple_dialog_forwarder_dependencies_slot_1(
      receiver, nullptr, packed_first, packed_second, first, second);
}

void __fastcall dispatch_main_window_pair(
    void* receiver, void* unused_edx, std::uint32_t first,
    std::uint32_t second) noexcept {
  (void)unused_edx;
  const std::array<std::uint32_t, 2> pair{first, second};
  dependencies.dispatch_simple_dialog_forwarder_dependencies_slot_2(
      receiver, nullptr,
      static_cast<std::uint32_t>(game_window_handle()),
      pair.data());
}

}  // namespace caocao::native
