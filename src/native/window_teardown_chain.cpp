#include <caocao/native/window_teardown_chain.hpp>

#include <caocao/native/draw_state_lifecycle.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <cstring>

namespace caocao::native {
namespace {

std::uint32_t __fastcall system_destroy_child(
    void* child, void*) noexcept {
  return destroy_child_draw_state_46e77e(child, nullptr);
}

std::uint32_t __stdcall system_unlink_tracker(
    void* map, std::uint32_t key) noexcept {
  return unlink_window_tracker_462696(map, key);
}

std::int32_t __stdcall system_show_window(
    void* window, std::int32_t command) noexcept {
  return ::ShowWindow(static_cast<HWND>(window), command);
}

void* __stdcall system_set_parent(void* window, void* parent) noexcept {
  return static_cast<void*>(::SetParent(
      static_cast<HWND>(window), static_cast<HWND>(parent)));
}

void* __stdcall system_window_4b5ff8() noexcept {
  return *reinterpret_cast<void* const*>(
      static_cast<std::uintptr_t>(0x004b5ff8U));
}

void* __stdcall system_window_4b5ffc() noexcept {
  return *reinterpret_cast<void* const*>(
      static_cast<std::uintptr_t>(0x004b5ffcU));
}

void* __stdcall system_main_window() noexcept {
  return *reinterpret_cast<void* const*>(
      static_cast<std::uintptr_t>(0x004b6a68U));
}

void* __stdcall system_tracker_map() noexcept {
  return *reinterpret_cast<void* const*>(
      static_cast<std::uintptr_t>(0x004b68e8U));
}

void __fastcall system_teardown_chain(void* receiver, void*) noexcept {
  destroy_window_chain_46e9db(receiver);
}

constexpr WindowTeardownDependencies kDefaultDependencies{
    &system_destroy_child,
    &system_unlink_tracker,
    &system_show_window,
    &system_set_parent,
    &system_window_4b5ff8,
    &system_window_4b5ffc,
    &system_main_window,
    &system_tracker_map,
    &system_teardown_chain,
};

WindowTeardownDependencies dependencies = kDefaultDependencies;

std::uint32_t read_u32(const void* object, std::uintptr_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void write_u32(void* object, std::uintptr_t offset, std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

}  // namespace

WindowTeardownDependencies& window_teardown_dependencies() noexcept {
  return dependencies;
}

void reset_window_teardown_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall release_tracked_handle_46d207(void* receiver) noexcept {
  auto& hooks = dependencies;
  const auto tracked_handle = read_u32(receiver, 4U);
  (void)hooks.unlink_tracker(hooks.tracker_map(), tracked_handle);
  write_u32(receiver, 4U, 0U);
}

void __fastcall destroy_window_chain_46e9db(void* receiver) noexcept {
  auto& hooks = dependencies;
  (void)hooks.destroy_child(
      static_cast<std::uint8_t*>(receiver) + 0x0cU, nullptr);
  release_tracked_handle_46d207(receiver);
}

void __fastcall detach_window_pair_470036(void* receiver) noexcept {
  auto& hooks = dependencies;
  const auto first_window = hooks.window_4b5ff8();
  (void)hooks.show_window(first_window, 0);
  const auto second_window = hooks.window_4b5ffc();
  (void)hooks.show_window(second_window, 0);
  const auto main_window = hooks.main_window();
  (void)hooks.set_parent(hooks.window_4b5ff8(), main_window);
  const auto second_parent = hooks.main_window();
  (void)hooks.set_parent(hooks.window_4b5ffc(), second_parent);
  hooks.teardown_chain(receiver, nullptr);
}

}  // namespace caocao::native
