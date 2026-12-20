#include <caocao/native/window_client_rectangle.hpp>

#include <windows.h>

namespace caocao::native {
namespace {

void* __stdcall system_get_parent(void* window) noexcept {
  return static_cast<void*>(::GetParent(static_cast<HWND>(window)));
}

std::int32_t __stdcall system_client_to_screen(
    void* window, NativeClientPoint* point) noexcept {
  return ::ClientToScreen(static_cast<HWND>(window),
                          reinterpret_cast<POINT*>(point));
}

std::int32_t __stdcall system_screen_to_client(
    void* window, NativeClientPoint* point) noexcept {
  return ::ScreenToClient(static_cast<HWND>(window),
                          reinterpret_cast<POINT*>(point));
}

std::int32_t __stdcall system_get_client_rectangle(
    void* window, NativeClientRectangle* rectangle) noexcept {
  return ::GetClientRect(static_cast<HWND>(window),
                         reinterpret_cast<RECT*>(rectangle));
}

WindowClientRectangleDependencies dependencies{
    &system_get_parent,
    &system_client_to_screen,
    &system_screen_to_client,
    &system_get_client_rectangle,
};

}  // namespace

WindowClientRectangleDependencies&
window_client_rectangle_dependencies() noexcept {
  return dependencies;
}

void reset_window_client_rectangle_dependencies() noexcept {
  dependencies = {
      &system_get_parent,
      &system_client_to_screen,
      &system_screen_to_client,
      &system_get_client_rectangle,
  };
}

std::int32_t __cdecl get_client_rectangle_in_parent_461b6a(
    void* window, NativeClientRectangle* rectangle) noexcept {
  auto& hooks = window_client_rectangle_dependencies();
  const auto parent = hooks.get_parent(window);
  NativeClientPoint origin{0, 0};
  std::int32_t result = 1;
  result *= hooks.client_to_screen(window, &origin);
  result *= hooks.screen_to_client(parent, &origin);
  result *= hooks.get_client_rectangle(window, rectangle);
  rectangle->left += origin.x;
  rectangle->right += origin.x;
  rectangle->top += origin.y;
  rectangle->bottom += origin.y;
  return result;
}

}  // namespace caocao::native
