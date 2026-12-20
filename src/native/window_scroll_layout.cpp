#include <caocao/native/window_scroll_layout.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <cstring>

namespace caocao::native {
namespace {

constexpr std::int32_t kItemCount = 0x32;
constexpr std::int32_t kScrollBar = 1;

std::int32_t __stdcall system_get_scroll_position(
    void* window, std::int32_t bar) noexcept {
  return ::GetScrollPos(static_cast<HWND>(window), bar);
}

std::int32_t __stdcall system_set_scroll_position(
    void* window, std::int32_t bar, std::int32_t position,
    std::int32_t redraw) noexcept {
  return ::SetScrollPos(static_cast<HWND>(window), bar, position, redraw);
}

std::int32_t __stdcall system_get_scroll_range(
    void* window, std::int32_t bar, std::int32_t* minimum,
    std::int32_t* maximum) noexcept {
  return ::GetScrollRange(static_cast<HWND>(window), bar, minimum, maximum);
}

std::int32_t __stdcall system_set_scroll_info(
    void* window, std::int32_t bar, NativeScrollInfo* information,
    std::int32_t redraw) noexcept {
  return ::SetScrollInfo(static_cast<HWND>(window), bar,
                         reinterpret_cast<SCROLLINFO*>(information), redraw);
}

std::int32_t __stdcall system_lock_window_update(void* window) noexcept {
  return ::LockWindowUpdate(static_cast<HWND>(window));
}

std::int32_t __stdcall system_get_client_rectangle(
    void* window, NativeLayoutRectangle* rectangle) noexcept {
  return ::GetClientRect(static_cast<HWND>(window),
                         reinterpret_cast<RECT*>(rectangle));
}

std::int32_t __stdcall system_scroll_window_ex(
    void* window, std::int32_t x, std::int32_t y,
    const NativeLayoutRectangle* scroll_rectangle,
    const NativeLayoutRectangle* clip_rectangle, void* update_region,
    NativeLayoutRectangle* update_rectangle,
    std::uint32_t flags) noexcept {
  return ::ScrollWindowEx(
      static_cast<HWND>(window), x, y,
      reinterpret_cast<const RECT*>(scroll_rectangle),
      reinterpret_cast<const RECT*>(clip_rectangle),
      static_cast<HRGN>(update_region),
      reinterpret_cast<RECT*>(update_rectangle), flags);
}

std::int32_t __stdcall system_invalidate_rectangle(
    void* window, const NativeLayoutRectangle* rectangle,
    std::int32_t erase) noexcept {
  return ::InvalidateRect(static_cast<HWND>(window),
                          reinterpret_cast<const RECT*>(rectangle), erase);
}

NativeLayoutSize* __fastcall system_measure_item(
    void* receiver, void*, NativeLayoutSize* size) noexcept {
  return measure_item_470431(receiver, nullptr, size);
}

void __fastcall system_move_item(
    void* receiver, void*, std::int32_t x, std::int32_t y) noexcept {
  move_item_4703f5(receiver, nullptr, x, y);
}

const WindowScrollLayoutDependencies kDefaultDependencies{
    &system_measure_item,
    &system_move_item,
    &system_get_scroll_position,
    &system_set_scroll_position,
    &system_get_scroll_range,
    &system_set_scroll_info,
    &system_lock_window_update,
    &system_get_client_rectangle,
    &system_scroll_window_ex,
    &system_invalidate_rectangle,
};

WindowScrollLayoutDependencies dependencies = kDefaultDependencies;

std::int32_t read_i32(const void* receiver, std::uintptr_t offset) noexcept {
  std::int32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(receiver) + offset,
              sizeof(value));
  return value;
}

void write_i32(void* receiver, std::uintptr_t offset,
               std::int32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(receiver) + offset, &value,
              sizeof(value));
}

void* read_pointer(const void* receiver, std::uintptr_t offset) noexcept {
  void* value = nullptr;
  std::memcpy(&value, static_cast<const std::uint8_t*>(receiver) + offset,
              sizeof(value));
  return value;
}

std::int32_t add_i32(std::int32_t left, std::int32_t right) noexcept {
  return static_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) + static_cast<std::uint32_t>(right));
}

std::int32_t subtract_i32(std::int32_t left, std::int32_t right) noexcept {
  return static_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) - static_cast<std::uint32_t>(right));
}

std::int32_t multiply_i32(std::int32_t left, std::int32_t right) noexcept {
  return static_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) * static_cast<std::uint32_t>(right));
}

std::int32_t negate_i32(std::int32_t value) noexcept {
  return static_cast<std::int32_t>(0U - static_cast<std::uint32_t>(value));
}

std::int32_t low_word(std::int32_t value) noexcept {
  return static_cast<std::int32_t>(static_cast<std::uint32_t>(value) & 0xffffU);
}

void move_item(void* base, std::int32_t x, std::int32_t y) noexcept {
  dependencies.move_item(base, nullptr, x, y);
}

}  // namespace

WindowScrollLayoutDependencies& window_scroll_layout_dependencies() noexcept {
  return dependencies;
}

void reset_window_scroll_layout_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall layout_scroll_items_470b00(
    void* receiver, void*, std::int32_t width,
    std::int32_t height) noexcept {
  NativeLayoutSize item_size{};
  (void)dependencies.measure_item(
      static_cast<std::uint8_t*>(receiver) + 0x1cU, nullptr, &item_size);
  if (item_size.width == 0 || item_size.height == 0) return;

  auto columns = low_word(width) / item_size.width;
  if (columns < 1) columns = 1;
  const auto old_columns = read_i32(receiver, 0x0cU);
  const auto window = read_pointer(receiver, 0x04U);
  auto scroll = dependencies.get_scroll_position(window, kScrollBar);
  scroll = multiply_i32(scroll, old_columns) / columns;
  write_i32(receiver, 0x0cU, columns);
  const auto pages = low_word(height) / item_size.height;
  write_i32(receiver, 0x10U, pages);
  const auto maximum = 0x31 / columns;
  if (add_i32(subtract_i32(maximum, pages), 1) < scroll) {
    scroll = add_i32(subtract_i32(maximum, pages), 1);
  }

  (void)dependencies.lock_window_update(window);
  for (std::int32_t index = 0; index < kItemCount; ++index) {
    const auto x = multiply_i32(item_size.width, index % columns);
    const auto y = multiply_i32(
        item_size.height, subtract_i32(index / columns, scroll));
    move_item(static_cast<std::uint8_t*>(receiver) + 0x1cU +
                  index * 0x34,
              x, y);
  }
  (void)dependencies.lock_window_update(nullptr);

  NativeScrollInfo information{};
  information.size = 0x1cU;
  information.mask = 7U;
  information.minimum = 0;
  information.maximum = maximum;
  information.page = static_cast<std::uint32_t>(read_i32(receiver, 0x10U));
  information.position = scroll;
  information.track_position = 0;
  (void)dependencies.set_scroll_info(window, kScrollBar, &information, 1);
}

void __fastcall scroll_items_to_470c62(
    void* receiver, void*, std::int32_t position) noexcept {
  const auto window = read_pointer(receiver, 0x04U);
  std::int32_t minimum = 0;
  std::int32_t maximum = 0;
  (void)dependencies.get_scroll_range(window, kScrollBar, &minimum, &maximum);
  if (position < minimum) {
    position = minimum;
  } else if (add_i32(subtract_i32(maximum,
                                  read_i32(receiver, 0x10U)), 1) < position) {
    position = add_i32(subtract_i32(maximum,
                                   read_i32(receiver, 0x10U)), 1);
  }

  NativeLayoutSize item_size{};
  (void)dependencies.measure_item(
      static_cast<std::uint8_t*>(receiver) + 0x1cU, nullptr, &item_size);
  if (item_size.width == 0 || item_size.height == 0) return;

  const auto old_scroll = dependencies.get_scroll_position(window, kScrollBar);
  NativeLayoutRectangle scroll_rectangle{};
  scroll_rectangle.left = 0;
  scroll_rectangle.top = multiply_i32(negate_i32(item_size.height), old_scroll);
  scroll_rectangle.right = multiply_i32(
      item_size.width, read_i32(receiver, 0x0cU));
  scroll_rectangle.bottom = multiply_i32(
      item_size.height,
      add_i32(subtract_i32(kItemCount / read_i32(receiver, 0x0cU),
                           old_scroll), 1));
  NativeLayoutRectangle client_rectangle{};
  (void)dependencies.get_client_rectangle(window, &client_rectangle);
  (void)dependencies.scroll_window_ex(
      window, 0, multiply_i32(item_size.height,
                              subtract_i32(old_scroll, position)),
      &scroll_rectangle, &client_rectangle, nullptr, nullptr, 3U);

  if (add_i32(subtract_i32(maximum, read_i32(receiver, 0x10U)), 1) ==
      position) {
    const auto remainder = kItemCount % read_i32(receiver, 0x0cU);
    if (remainder != 0) {
      scroll_rectangle.top = multiply_i32(
          item_size.height, subtract_i32(read_i32(receiver, 0x10U), 1));
      scroll_rectangle.left = multiply_i32(item_size.width, remainder);
      (void)dependencies.invalidate_rectangle(
          window, &scroll_rectangle, 1);
    }
    client_rectangle.top = multiply_i32(
        item_size.height, read_i32(receiver, 0x10U));
    (void)dependencies.invalidate_rectangle(window, &client_rectangle, 1);
  }
  (void)dependencies.set_scroll_position(
      window, kScrollBar, position, 1);
}

void __fastcall dispatch_scroll_action_470df3(
    void* receiver, void*, std::int32_t action,
    std::int16_t position) noexcept {
  const auto window = read_pointer(receiver, 0x04U);
  auto target = dependencies.get_scroll_position(window, kScrollBar);
  switch (action) {
    case 0:
    case 6:
      target = subtract_i32(target, 1);
      break;
    case 1:
    case 7:
      target = add_i32(target, 1);
      break;
    case 2:
      target = subtract_i32(target, read_i32(receiver, 0x10U));
      break;
    case 3:
      target = add_i32(target, read_i32(receiver, 0x10U));
      break;
    case 5:
      target = position;
      break;
    default:
      return;
  }
  scroll_items_to_470c62(receiver, nullptr, target);
}

}  // namespace caocao::native
