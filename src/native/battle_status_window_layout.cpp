#include <caocao/native/battle_status_window_layout.hpp>

#include <caocao/native/exact_helpers.hpp>

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {

namespace {

constexpr std::uintptr_t kMapStateAddress = 0x004b4250U;
constexpr std::int32_t kDialogControlId = 2;

template <typename T>
T read_field(const void* object, std::size_t offset) noexcept {
  T value{};
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::int32_t wrap_add(std::int32_t left, std::int32_t right) noexcept {
  return static_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) +
      static_cast<std::uint32_t>(right));
}

std::int32_t wrap_subtract(std::int32_t left, std::int32_t right) noexcept {
  return static_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) -
      static_cast<std::uint32_t>(right));
}

std::int32_t wrap_multiply(std::int32_t left, std::int32_t right) noexcept {
  return static_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) *
      static_cast<std::uint32_t>(right));
}

std::intptr_t __stdcall default_send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return ::SendMessageA(static_cast<HWND>(window), message, wparam, lparam);
}

std::int32_t __stdcall default_show_scroll_bar(
    void* window, std::int32_t bar, std::int32_t show) noexcept {
  return ::ShowScrollBar(static_cast<HWND>(window), bar, show);
}

std::int32_t __stdcall default_get_client_rectangle(
    void* window, BattleStatusWindowRectangle* rectangle) noexcept {
  return ::GetClientRect(
      static_cast<HWND>(window),
      reinterpret_cast<RECT*>(rectangle));
}

std::int32_t __stdcall default_get_window_rectangle(
    void* window, BattleStatusWindowRectangle* rectangle) noexcept {
  return ::GetWindowRect(
      static_cast<HWND>(window),
      reinterpret_cast<RECT*>(rectangle));
}

std::int32_t __stdcall default_set_window_position(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept {
  return ::SetWindowPos(
      static_cast<HWND>(window), static_cast<HWND>(insert_after),
      x, y, width, height, flags);
}

void* __stdcall default_get_dialog_item(
    void* dialog, std::int32_t item) noexcept {
  return ::GetDlgItem(static_cast<HWND>(dialog), item);
}

std::int32_t __stdcall default_screen_to_client(
    void* window, BattleStatusWindowPoint* point) noexcept {
  return ::ScreenToClient(
      static_cast<HWND>(window),
      reinterpret_cast<POINT*>(point));
}

std::int32_t __stdcall default_client_to_screen(
    void* window, BattleStatusWindowPoint* point) noexcept {
  return ::ClientToScreen(
      static_cast<HWND>(window),
      reinterpret_cast<POINT*>(point));
}

void* __stdcall default_get_parent(void* window) noexcept {
  return ::GetParent(static_cast<HWND>(window));
}

void* __fastcall default_unit_coordinates(
    const void* record, void*) noexcept {
  return reinterpret_cast<void*>(
      pointer_offset_default_coordinates(record));
}

template <std::size_t Offset>
std::uint32_t __fastcall default_map_field(
    const void*, void*) noexcept {
  return read_field<std::uint32_t>(
      reinterpret_cast<const void*>(kMapStateAddress), Offset);
}

std::uint32_t __fastcall default_map_origin_x(
    const void* object, void* edx) noexcept {
  return default_map_field<0x3cU>(object, edx);
}

std::uint32_t __fastcall default_map_grid_x(
    const void* object, void* edx) noexcept {
  return default_map_field<0x04U>(object, edx);
}

std::uint32_t __fastcall default_map_origin_y(
    const void* object, void* edx) noexcept {
  return default_map_field<0x40U>(object, edx);
}

std::uint32_t __fastcall default_map_grid_y(
    const void* object, void* edx) noexcept {
  return default_map_field<0x08U>(object, edx);
}

std::uint32_t __fastcall default_screen_width(
    const void* object, void* edx) noexcept {
  return default_map_field<0x14U>(object, edx);
}

std::uint32_t __fastcall default_screen_height(
    const void* object, void* edx) noexcept {
  return default_map_field<0x18U>(object, edx);
}

constexpr BattleStatusWindowLayoutDependencies kDefaultDependencies = {
    &default_send_message,
    &default_show_scroll_bar,
    &default_get_client_rectangle,
    &default_get_window_rectangle,
    &default_set_window_position,
    &default_get_dialog_item,
    &default_screen_to_client,
    &default_client_to_screen,
    &default_get_parent,
    &default_unit_coordinates,
    &default_map_origin_x,
    &default_map_grid_x,
    &default_map_origin_y,
    &default_map_grid_y,
    &default_screen_width,
    &default_screen_height,
};

BattleStatusWindowLayoutDependencies dependencies = kDefaultDependencies;

}  // namespace

BattleStatusWindowLayoutDependencies&
battle_status_window_layout_dependencies() noexcept {
  return dependencies;
}

void reset_battle_status_window_layout_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint64_t __cdecl layout_battle_status_window(
    void* unit_record, void* main_window, void* list_window) noexcept {
  auto& hooks = dependencies;
  auto count = static_cast<std::int32_t>(
      hooks.send_message(list_window, 0x1004U, 0U, 0));

  if (count == 0) {
    const std::array<std::uint32_t, 9> item_layout{
        0x0fU, 0U, 0U, 0U, 0U, 0xffffffffU, 0x20U, 0xffffffffU, 0U};
    (void)hooks.send_message(
        list_window, 0x1007U, 0U,
        static_cast<std::intptr_t>(
            reinterpret_cast<std::uintptr_t>(item_layout.data())));
  }

  BattleStatusWindowRectangle item_rectangle{};
  const auto item_rectangle_result = hooks.send_message(
      list_window, 0x100eU, 0U,
      static_cast<std::intptr_t>(reinterpret_cast<std::uintptr_t>(
          &item_rectangle)));

  std::int32_t width_delta = 0;
  std::int32_t height_delta = 0;
  if (item_rectangle_result != 0) {
    const auto row_height = wrap_subtract(
        item_rectangle.bottom, item_rectangle.top);
    auto visible_rows = 400 / row_height;
    (void)hooks.show_scroll_bar(list_window, 3, 0);
    if (visible_rows < count) {
      count = visible_rows;
      (void)hooks.show_scroll_bar(list_window, 1, 1);
    }
    if (count < 5) count = 5;

    BattleStatusWindowRectangle client_rectangle{};
    (void)hooks.get_client_rectangle(list_window, &client_rectangle);
    width_delta = wrap_subtract(
        wrap_subtract(item_rectangle.right, item_rectangle.left),
        wrap_subtract(client_rectangle.right, client_rectangle.left));
    height_delta = wrap_subtract(
        wrap_add(wrap_multiply(count, row_height), item_rectangle.top),
        wrap_subtract(client_rectangle.bottom, client_rectangle.top));

    BattleStatusWindowRectangle rectangle{};
    (void)hooks.get_window_rectangle(main_window, &rectangle);
    (void)hooks.set_window_position(
        main_window, nullptr, 0, 0,
        wrap_add(wrap_subtract(rectangle.right, rectangle.left),
                 width_delta),
        wrap_add(wrap_subtract(rectangle.bottom, rectangle.top),
                 height_delta),
        0x000eU);

    void* child = hooks.get_dialog_item(main_window, kDialogControlId);
    (void)hooks.get_window_rectangle(child, &rectangle);
    BattleStatusWindowPoint child_point{rectangle.left, rectangle.top};
    (void)hooks.screen_to_client(main_window, &child_point);
    child = hooks.get_dialog_item(main_window, kDialogControlId);
    (void)hooks.set_window_position(
        child, nullptr, wrap_add(child_point.x, width_delta),
        wrap_add(child_point.y, height_delta), 0, 0, 0x000dU);

    (void)hooks.get_window_rectangle(list_window, &rectangle);
    (void)hooks.set_window_position(
        list_window, nullptr, 0, 0,
        wrap_add(wrap_subtract(rectangle.right, rectangle.left),
                 width_delta),
        wrap_add(wrap_subtract(rectangle.bottom, rectangle.top),
                 height_delta),
        0x000eU);
  }

  if (count == 0) {
    (void)hooks.send_message(list_window, 0x1008U, 0U, 0);
  }

  const auto coordinates = static_cast<const std::uint8_t*>(
      hooks.unit_coordinates(unit_record, nullptr));
  const auto unit_x = coordinates[0];
  const auto unit_y = coordinates[1];

  const auto origin_x = static_cast<std::int32_t>(
      hooks.map_origin_x(nullptr, nullptr));
  const auto grid_x = static_cast<std::int32_t>(
      hooks.map_grid_x(nullptr, nullptr));
  const auto origin_y = static_cast<std::int32_t>(
      hooks.map_origin_y(nullptr, nullptr));
  const auto grid_y = static_cast<std::int32_t>(
      hooks.map_grid_y(nullptr, nullptr));

  BattleStatusWindowRectangle main_rectangle{};
  (void)hooks.get_window_rectangle(main_window, &main_rectangle);
  const auto screen_width = static_cast<std::int32_t>(
      hooks.screen_width(nullptr, nullptr));

  auto screen_x = wrap_add(
      origin_x,
      wrap_multiply(
          wrap_subtract(static_cast<std::int32_t>(unit_x),
                        grid_x / 0x30),
          0x30));
  if (screen_x < screen_width / 2) {
    screen_x = wrap_add(screen_x, 0x40);
  } else {
    screen_x = wrap_subtract(
        screen_x,
        wrap_add(wrap_subtract(main_rectangle.right, main_rectangle.left),
                 0x10));
  }

  auto screen_y = wrap_add(
      origin_y,
      wrap_multiply(
          wrap_subtract(static_cast<std::int32_t>(unit_y),
                        grid_y / 0x30),
          0x30));
  const auto main_height = wrap_subtract(
      main_rectangle.bottom, main_rectangle.top);
  screen_y = wrap_subtract(
      screen_y, wrap_subtract(main_height, 0x30) / 2);

  const auto screen_height = static_cast<std::int32_t>(
      hooks.screen_height(nullptr, nullptr));
  if (wrap_add(screen_y, main_height) > screen_height) {
    screen_y = wrap_subtract(
        static_cast<std::int32_t>(hooks.screen_height(nullptr, nullptr)),
        main_height);
  }
  if (screen_y < 0) screen_y = 0;

  BattleStatusWindowPoint screen_point{screen_x, screen_y};
  (void)hooks.client_to_screen(
      hooks.get_parent(main_window), &screen_point);
  (void)hooks.set_window_position(
      main_window, nullptr, screen_point.x, screen_point.y, 0, 0, 0x000dU);

  return (static_cast<std::uint64_t>(
              static_cast<std::uint32_t>(height_delta))
          << 32U) |
         static_cast<std::uint32_t>(width_delta);
}

}  // namespace caocao::native
