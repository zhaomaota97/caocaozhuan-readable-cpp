#include <caocao/native/complete_action_layout.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::int32_t kSourceControl = 0x434;
constexpr std::uint32_t kDialogAddress = 0x004B7508U;
constexpr std::uint32_t kSourceWindowAddress = 0x004B5FD0U;
constexpr std::uint32_t kSourceWidthAddress = 0x004867F8U;
constexpr std::uint32_t kSourceHeightAddress = 0x004867FCU;

void* __stdcall default_get_dlg_item(
    void* dialog, std::int32_t id) noexcept {
  return static_cast<void*>(::GetDlgItem(static_cast<HWND>(dialog), id));
}

std::uint32_t __cdecl default_window_value(
    std::uint32_t native_address) noexcept {
  return *reinterpret_cast<const volatile std::uint32_t*>(
      static_cast<std::uintptr_t>(native_address));
}

void* __stdcall default_set_parent(void* child, void* parent) noexcept {
  return static_cast<void*>(::SetParent(
      static_cast<HWND>(child), static_cast<HWND>(parent)));
}

std::int32_t __cdecl default_client_rect(
    void* window, CompleteActionLayoutRectangle* rectangle) noexcept {
  return ::GetClientRect(static_cast<HWND>(window),
                         reinterpret_cast<RECT*>(rectangle));
}

std::int32_t __stdcall default_set_window_pos(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept {
  return ::SetWindowPos(static_cast<HWND>(window),
                        static_cast<HWND>(insert_after), x, y, width, height,
                        flags);
}

std::int32_t __stdcall default_move_window(
    void* window, std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t repaint) noexcept {
  return ::MoveWindow(static_cast<HWND>(window), x, y, width, height,
                      repaint);
}

std::int32_t __stdcall default_show_window(
    void* window, std::int32_t command) noexcept {
  return ::ShowWindow(static_cast<HWND>(window), command);
}

constexpr CompleteActionLayoutDependencies kDefaultDependencies = {
    &default_get_dlg_item,
    &default_window_value,
    &default_set_parent,
    &default_client_rect,
    &default_set_window_pos,
    &default_move_window,
    &default_show_window,
};

CompleteActionLayoutDependencies dependencies = kDefaultDependencies;

std::int32_t centered_coordinate(
    std::int32_t first, std::int32_t second,
    std::uint32_t child_extent) noexcept {
  const auto sum = static_cast<std::uint32_t>(first) - 2U +
                   static_cast<std::uint32_t>(second) - child_extent;
  return static_cast<std::int32_t>(sum) / 2;
}

}  // namespace

CompleteActionLayoutDependencies&
complete_action_layout_dependencies() noexcept {
  return dependencies;
}

void reset_complete_action_layout_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl complete_action_layout() noexcept {
  auto& hooks = complete_action_layout_dependencies();
  auto* const dialog = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(hooks.window_value(kDialogAddress)));
  auto* const source_window = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(hooks.window_value(kSourceWindowAddress)));

  auto* const control = hooks.get_dlg_item(dialog, kSourceControl);
  (void)hooks.set_parent(source_window, control);

  CompleteActionLayoutRectangle rectangle{};
  (void)hooks.client_rect(
      hooks.get_dlg_item(dialog, kSourceControl), &rectangle);
  const auto width = hooks.window_value(kSourceWidthAddress);
  const auto height = hooks.window_value(kSourceHeightAddress);
  const auto child_width = static_cast<std::int32_t>(width);
  const auto child_height = static_cast<std::int32_t>(height);
  const auto x = centered_coordinate(rectangle.left, rectangle.right, width);
  const auto y = centered_coordinate(rectangle.top, rectangle.bottom, height);
  (void)hooks.set_window_pos(
      hooks.get_dlg_item(dialog, kSourceControl), nullptr, x, y,
      static_cast<std::int32_t>(width + 2U),
      static_cast<std::int32_t>(height + 2U), 0x0CU);
  (void)hooks.move_window(source_window, 0, 0, child_width, child_height, 0);
  (void)hooks.show_window(source_window, 5);
}

}  // namespace caocao::native
