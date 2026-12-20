#include <caocao/native/window_scrollbar.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/input_queue.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/window_frame.hpp>
#include <caocao/native/window_state.hpp>

#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kCursorTracker = 0x00497FB0U;

std::int32_t load_i32(const void* object, std::size_t offset) noexcept {
  std::int32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::int32_t add_i32(std::int32_t first, std::int32_t second) noexcept {
  const std::uint32_t result = static_cast<std::uint32_t>(first) +
                               static_cast<std::uint32_t>(second);
  std::int32_t value = 0;
  std::memcpy(&value, &result, sizeof(value));
  return value;
}

void __fastcall default_poll_cursor(void* tracker, void*) noexcept {
  auto& current = window_scrollbar_dependencies();
  current.pump_message();
  (void)current.cursor_position(
      tracker, reinterpret_cast<void*>(game_window_handle_4b6a68()));
}

std::uint32_t __fastcall default_progress(void* object, void*) noexcept {
  return progress_position_474290(object);
}

std::uint32_t __fastcall default_clamped_progress(
    void* object, void*, std::uint32_t position) noexcept {
  return clamped_progress_4742c0(object, position);
}

std::uint32_t __cdecl default_cursor_x(void* tracker) noexcept {
  return field_u32_425c26(tracker);
}

std::uint32_t __cdecl default_cursor_y(void* tracker) noexcept {
  return field_u32_425c37(tracker);
}

WindowScrollbarDependencies dependencies = {
    &pump_window_message_47eac4,
    &cursor_position_4261dd,
    &cursor_window_state_4263c5,
    &default_poll_cursor,
    &scrollbar_interaction_state_425c0d,
    &default_progress,
    &default_clamped_progress,
    &draw_window_tint_473ae5,
    &refresh_window_thumb_473a5b,
    &show_tracker_cursor_426066,
    &wait_for_cursor_interaction_end_42c600,
    &default_cursor_x,
    &default_cursor_y,
};

std::uint32_t interaction_code() noexcept {
  return window_scrollbar_dependencies().interaction_state(
      reinterpret_cast<void*>(kCursorTracker), nullptr);
}

void poll_cursor() noexcept {
  window_scrollbar_dependencies().poll_cursor(
      reinterpret_cast<void*>(kCursorTracker), nullptr);
}

std::uint32_t cursor_x() noexcept {
  return window_scrollbar_dependencies().cursor_x(
      reinterpret_cast<void*>(kCursorTracker));
}

std::uint32_t cursor_y() noexcept {
  return window_scrollbar_dependencies().cursor_y(
      reinterpret_cast<void*>(kCursorTracker));
}

void show_cursor() noexcept {
  window_scrollbar_dependencies().show_cursor(
      reinterpret_cast<void*>(kCursorTracker));
}

void wait_for_interaction_end() noexcept {
  window_scrollbar_dependencies().wait_for_interaction_end();
}

}  // namespace

WindowScrollbarDependencies& window_scrollbar_dependencies() noexcept {
  return dependencies;
}

void reset_window_scrollbar_dependencies() noexcept {
  dependencies = {
      &pump_window_message_47eac4,
      &cursor_position_4261dd,
      &cursor_window_state_4263c5,
      &default_poll_cursor,
      &scrollbar_interaction_state_425c0d,
      &default_progress,
      &default_clamped_progress,
      &draw_window_tint_473ae5,
      &refresh_window_thumb_473a5b,
      &show_tracker_cursor_426066,
      &wait_for_cursor_interaction_end_42c600,
      &default_cursor_x,
      &default_cursor_y,
  };
}

void __fastcall poll_scrollbar_cursor_425bc2(
    void* tracker, void*) noexcept {
  auto& current = window_scrollbar_dependencies();
  current.pump_message();
  (void)current.cursor_position(
      tracker, reinterpret_cast<void*>(game_window_handle_4b6a68()));
}

std::uint32_t __fastcall scrollbar_interaction_state_425c0d(
    void* tracker, void*) noexcept {
  return window_scrollbar_dependencies().cursor_state(
      tracker, reinterpret_cast<void*>(game_window_handle_4b6a68()));
}

std::uint32_t __fastcall update_scrollbar_pointer_47371d(
    void* object, void*) noexcept {
  auto& current = window_scrollbar_dependencies();
  poll_cursor();
  const auto pointer_x = cursor_x();
  const auto pointer_y = cursor_y();
  auto position = static_cast<std::uint32_t>(load_i32(object, 0x14U));
  const auto x = static_cast<std::uint32_t>(load_i32(object, 0x00U));
  const auto y = static_cast<std::uint32_t>(load_i32(object, 0x04U));
  const auto height = load_i32(object, 0x08U);
  const auto step = load_i32(object, 0x0CU);
  const auto range = load_i32(object, 0x10U);
  const auto span = static_cast<std::uint32_t>(range - step);

  if (pointer_x >= x && pointer_y >= y && pointer_x < x + 0x10U &&
      pointer_y < static_cast<std::uint32_t>(add_i32(
                      static_cast<std::int32_t>(y), height)) &&
      interaction_code() == 1U) {
    if (pointer_y < y || y + 0x10U <= pointer_y) {
      if (pointer_y < y + 0x10U || y + current.progress(object, nullptr) <=
                                       pointer_y) {
        const auto progress = current.progress(object, nullptr);
        if (pointer_y < y + progress || y + 0x10U + progress <= pointer_y) {
          const auto progress_again = current.progress(object, nullptr);
          if (pointer_y < y + 0x10U + progress_again ||
              static_cast<std::uint32_t>(add_i32(
                  add_i32(static_cast<std::int32_t>(y), -0x10), height)) <=
                  pointer_y) {
            if (static_cast<std::uint32_t>(add_i32(
                    add_i32(static_cast<std::int32_t>(y), -0x10), height)) <=
                    pointer_y &&
                pointer_y < static_cast<std::uint32_t>(add_i32(
                                static_cast<std::int32_t>(y), height)) &&
                position < span) {
              ++position;
              current.draw_band(object, nullptr, 4U);
              show_cursor();
              wait_for_interaction_end();
              current.draw_band(object, nullptr, 3U);
            }
          } else {
            position = position + static_cast<std::uint32_t>(step) < span
                           ? position + static_cast<std::uint32_t>(step)
                           : span;
            wait_for_interaction_end();
          }
        } else {
          bool changed = false;
          while (interaction_code() == 1U) {
            poll_cursor();
            const auto next_x = cursor_x();
            const auto next_y = cursor_y();
            if (next_x < x || next_y < y + 0x10U || x + 0x10U <= next_x ||
                static_cast<std::uint32_t>(add_i32(
                    add_i32(static_cast<std::int32_t>(y), -0x10), height)) <=
                    next_y) {
              break;
            }
            position = current.clamped_progress(object, nullptr, next_y);
            if (static_cast<std::uint32_t>(load_i32(object, 0x14U)) !=
                position) {
              changed = true;
            }
            current.refresh_thumb(object, nullptr,
                                  static_cast<std::int32_t>(position));
            if (changed) {
              show_cursor();
              changed = false;
            }
          }
        }
      } else {
        position = position > static_cast<std::uint32_t>(step)
                       ? position - static_cast<std::uint32_t>(step)
                       : 0U;
        wait_for_interaction_end();
      }
    } else if (position != 0U) {
      --position;
      current.draw_band(object, nullptr, 2U);
      show_cursor();
      wait_for_interaction_end();
      current.draw_band(object, nullptr, 1U);
    }
  }

  current.refresh_thumb(object, nullptr, static_cast<std::int32_t>(position));
  return static_cast<std::uint32_t>(load_i32(object, 0x14U));
}

}  // namespace caocao::native
