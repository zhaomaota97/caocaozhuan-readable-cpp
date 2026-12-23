#include <caocao/native/small_map_window_procedure.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/window_object_state.hpp>
#include <caocao/native/window_state.hpp>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kSmallMapObject = 0x004B5F80U;
constexpr std::uintptr_t kMapDragState = 0x004B3D08U;

std::uint32_t __fastcall default_object_marker(void* object, void*) noexcept {
  return field_u32_default_field(object);
}

std::uint32_t __fastcall default_drag_active(void* object, void*) noexcept {
  return field_u32_default_read(object);
}

void __cdecl default_repaint(void* window, std::uintptr_t extra) noexcept {
  (void)extra;
  repaint_window_default_refresh_window(window);
}

std::int32_t __stdcall default_show(void* window, std::int32_t command) noexcept {
  return get_show_window_entry()(window, command);
}

std::uintptr_t __cdecl default_window_proc(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return window_proc_game_window_proc(window, message, wparam, lparam);
}

constexpr SmallMapWindowProcedureDependencies kDefaultDependencies = {
    &default_object_marker,
    &default_drag_active,
    &drag_window_object,
    &capture_window_object_at_point,
    &finish_map_drag,
    &default_repaint,
    &default_show,
    &default_window_proc,
};

SmallMapWindowProcedureDependencies dependencies = kDefaultDependencies;

std::uintptr_t default_result(
    const SmallMapWindowProcedureDependencies& hooks, void* window,
    std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return hooks.default_window_proc(window, message, wparam, lparam);
}

}  // namespace

SmallMapWindowProcedureDependencies&
small_map_window_procedure_dependencies() noexcept {
  return dependencies;
}

void reset_small_map_window_procedure_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uintptr_t __stdcall route_small_map_window_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return route_small_map_window_message_with_hooks(
      window, message, wparam, lparam, dependencies);
}

std::uintptr_t __stdcall route_small_map_window_message_with_hooks(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam,
    const SmallMapWindowProcedureDependencies& hooks) noexcept {
  if (message == 2U || message == 0x10U) {
    (void)hooks.show_window(window, 0);
    return 0;
  }
  if (message == 0x111U) {
    if (static_cast<std::uint32_t>(wparam) == 0x9CBDU) {
      (void)hooks.show_window(window, 0);
    }
    return default_result(hooks, window, message, wparam, lparam);
  }
  if (message == 0x200U) {
    auto* const object = reinterpret_cast<void*>(kSmallMapObject);
    if ((wparam & 1U) != 0U && hooks.read_object_marker(object, nullptr) != 0U) {
      hooks.drag_object(
          object, nullptr, window, static_cast<std::uint32_t>(lparam));
    }
  } else if (message == 0x201U) {
    auto* const object = reinterpret_cast<void*>(kSmallMapObject);
    auto* const drag = reinterpret_cast<void*>(kMapDragState);
    if (hooks.read_drag_active(drag, nullptr) != 0U &&
        hooks.read_object_marker(object, nullptr) != 0U) {
      hooks.capture_object(
          object, nullptr, window, static_cast<std::uint32_t>(lparam));
    }
  } else if (message == 0x202U) {
    hooks.finish_drag(reinterpret_cast<void*>(kSmallMapObject), nullptr);
  } else if (message == 0x311U) {
    hooks.repaint_window(window, wparam);
  }
  return default_result(hooks, window, message, wparam, lparam);
}

}  // namespace caocao::native
