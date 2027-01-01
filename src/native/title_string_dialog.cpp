#include <caocao/native/title_string_dialog.hpp>

#include <caocao/native/dialog_support.hpp>
#include <caocao/native/dialog_window.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/input_queue.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/startup_title_text.hpp>
#include <caocao/native/text_formatting.hpp>
#include <caocao/native/text_layout_cursor.hpp>
#include <caocao/native/text_scanning.hpp>
#include <caocao/native/title_list_row.hpp>
#include <caocao/native/trivial_calls.hpp>
#include <caocao/native/window_frame.hpp>
#include <caocao/native/window_scrollbar.hpp>

#include <array>
#include <bit>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kInitialTextFormat = 0x0048C830U;
constexpr std::uint32_t kRedrawTextFormat = 0x0048C834U;
constexpr std::uintptr_t kCursorTracker = 0x00497FB0U;
constexpr std::uintptr_t kResourceContainer = 0x004AE4C8U;
constexpr std::uintptr_t kScratchImages = 0x004AF490U;
constexpr std::uintptr_t kNativeDialogWindow = 0x004B6930U;

alignas(8) std::array<std::uint8_t, 0x79> dialog_window{};
alignas(8) std::array<std::uint8_t, 0x40> cursor_tracker{};
alignas(8) std::array<std::uint8_t, 4> resource_container{};
alignas(8) std::array<std::uint8_t, 0x5000> overlay_default_overlay{};

void* native_pointer(std::uint32_t value) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}

std::int32_t signed_bits(std::uint32_t value) noexcept {
  return std::bit_cast<std::int32_t>(value);
}

void __cdecl default_set_surface_state(std::uint8_t value) noexcept {
  set_text_surface_state(
      fixed_text_layout_cursor().surface, value);
}

void __cdecl default_set_color(std::uint8_t value) noexcept {
  set_text_surface_color(
      fixed_text_layout_cursor().surface, value);
}

void __cdecl default_set_tail_color(std::uint8_t value) noexcept {
  set_text_surface_tail_color(
      fixed_text_layout_cursor().surface, value);
}

void __cdecl default_move_text(std::uint32_t x, std::uint32_t y) noexcept {
  move_text_to(fixed_text_layout_cursor(), x, y);
}

void __cdecl default_draw_formatted_text(
    void* surface, std::uint32_t format, const char* text) noexcept {
  draw_formatted_text(
      surface, reinterpret_cast<const std::uint8_t*>(
                   static_cast<std::uintptr_t>(format)),
      text);
}

std::uint8_t* __fastcall default_overlay(void*, void*) noexcept {
  if (native_image_is_mapped()) {
    return reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
        container_extent_pointer(
            reinterpret_cast<void*>(kScratchImages), 0U, 0U, 4U)));
  }
  return overlay_default_overlay.data();
}

void* title_cursor_tracker() noexcept {
  return native_image_is_mapped()
             ? reinterpret_cast<void*>(kCursorTracker)
             : cursor_tracker.data();
}

void* title_resource_container() noexcept {
  return native_image_is_mapped()
             ? reinterpret_cast<void*>(kResourceContainer)
             : resource_container.data();
}

std::uint8_t* title_dialog_window() noexcept {
  if (native_image_is_mapped()) {
    return reinterpret_cast<std::uint8_t*>(kNativeDialogWindow);
  }
  return dialog_window.data();
}

std::uint32_t __fastcall default_lookup_resource(
    void* object, void*, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  return container_extent_pointer(
      object, offset, first_index, count);
}

void __fastcall destroy_scrollbar(void* object, void*) noexcept {
  empty_thiscall_trivial_object_destructor(object);
}

void __fastcall destroy_title_list(void* object, void*) noexcept {
  destroy_nested_records(object, nullptr);
}

void __fastcall show_cursor(void* tracker) noexcept {
  show_tracker_cursor(tracker);
}

void __fastcall poll_cursor(void* tracker, void*) noexcept {
  poll_scrollbar_cursor(tracker, nullptr);
}

std::uint32_t __fastcall interaction_code(void* tracker, void*) noexcept {
  return scrollbar_interaction_state(tracker, nullptr);
}

std::uint32_t __cdecl cursor_x(const void* tracker) noexcept {
  return field_u32_default_x(tracker);
}

std::uint32_t __cdecl cursor_y(const void* tracker) noexcept {
  return field_u32_default_y(tracker);
}

constexpr TitleStringDialogDependencies kDefaultDependencies = {
    &drain_renderer_messages_before_delay,
    &string_length,
    &configuration_byte_is_three,
    &update_game_window_cursor,
    &draw_dialog_window,
    &draw_dialog_window_background,
    &default_lookup_resource,
    &capture_surface_bitmap,
    &initialize_title_string_list,
    &initialize_six_fields_title_string_dialog_dependencies,
    &refresh_window_thumb,
    &redraw_window_frame,
    &draw_title_list_rows,
    &process_title_list_rows,
    &title_list_has_row_state,
    &wait_for_cursor_interaction_end,
    &draw_dialog_window_top_layer,
    &destroy_scrollbar,
    &destroy_title_list,
    &show_cursor,
    &default_set_surface_state,
    &default_set_color,
    &default_set_tail_color,
    &select_surface_draw_base,
    &configure_selected_primary_surface,
    &default_move_text,
    &default_draw_formatted_text,
    &retain_render_frame,
    &release_render_frame,
    &default_overlay,
    &draw_surface_bitmap,
    &fill_dialog_rectangle,
    &poll_cursor,
    &interaction_code,
    &cursor_x,
    &cursor_y,
    &update_scrollbar_pointer,
    &pump_window_message,
};

TitleStringDialogDependencies dependencies = kDefaultDependencies;

}  // namespace

TitleStringDialogDependencies& title_string_dialog_dependencies() noexcept {
  return dependencies;
}

void reset_title_string_dialog_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint8_t __cdecl run_title_string_dialog(
    std::uint32_t x, std::uint32_t y, const char* const* strings,
    std::uint32_t initial_max_rows, std::uint32_t flags,
    const std::uint8_t* fixed_data, std::uint32_t minimum_width,
    std::uint8_t* selected) noexcept {
  auto& hooks = title_string_dialog_dependencies();
  auto* const tracker = title_cursor_tracker();
  auto* const resources = title_resource_container();
  const auto flags_byte = static_cast<std::uint8_t>(flags);
  const bool scroll_mode = (flags_byte & 0x80U) != 0U;
  const bool plain_background = (flags_byte & 0x40U) != 0U;
  constexpr std::uint8_t row_height = 0x14U;

  std::uint32_t initial_selection = 0U;
  if (selected != nullptr && (flags_byte & 0x20U) != 0U) {
    initial_selection = *selected;
  }

  hooks.drain_input();

  std::uint8_t total_rows = 0U;
  std::uint8_t text_width = static_cast<std::uint8_t>(minimum_width);
  while (strings[total_rows] != nullptr) {
    std::uint8_t length = 0U;
    while (strings[total_rows][length] != '\0') {
      length = static_cast<std::uint8_t>(length + 1U);
    }
    if (text_width < length) text_width = length;
    total_rows = static_cast<std::uint8_t>(total_rows + 1U);
  }
  if (text_width < 9U) text_width = 8U;
  if (scroll_mode) text_width = static_cast<std::uint8_t>(text_width + 2U);

  std::uint8_t visible_rows = static_cast<std::uint8_t>(initial_max_rows);
  bool scrollbar_active = false;
  if (!scroll_mode) {
    if (total_rows <= visible_rows) visible_rows = total_rows;
  } else if (visible_rows < total_rows) {
    scrollbar_active = true;
  } else {
    visible_rows = total_rows;
  }

  alignas(8) std::array<std::uint8_t, 0x134> title_list{};
  alignas(8) std::array<std::uint8_t, 0x18> title_scrollbar{};
  auto& list = title_list;
  hooks.initialize_list_title_string_dialog_dependencies(
      list.data(), nullptr, strings, fixed_data, text_width, visible_rows);

  std::uint32_t dialog_height =
      static_cast<std::uint32_t>(visible_rows) * row_height;
  dialog_height = ((dialog_height + 0x1FU) & 0xFFFFFFF0U) / 0x30U + 1U;
  dialog_height *= 0x30U;

  if (x < 0x10U) x = 0x10U;
  const std::uint32_t horizontal_extent =
      static_cast<std::uint32_t>(text_width) * 8U + 0x30U;
  if (x + horizontal_extent >= 0x278U) {
    x = 0x278U - horizontal_extent;
  }
  if (y < 0x30U) y = 0x30U;

  (void)hooks.editor_mode();
  hooks.update_cursor_write_state_stream(0);

  const std::uint32_t dialog_width =
      (static_cast<std::uint32_t>(text_width) * 8U + 0x10U) / 0x30U + 1U;
  const std::uint32_t dialog_width_pixels = dialog_width * 0x30U;
  if (!plain_background) {
    hooks.draw_window(
        title_dialog_window(), nullptr, x, y, dialog_width_pixels,
        dialog_height, 0U);
    const auto bitmap = hooks.lookup_resource(
        resources, nullptr, 0U, 0U, 4U);
    hooks.capture_bitmap(
        signed_bits(x + 8U), signed_bits(y + 8U),
        static_cast<std::uint32_t>(text_width) * 8U,
        signed_bits(static_cast<std::uint32_t>(visible_rows) * row_height),
        reinterpret_cast<std::uint8_t*>(
            static_cast<std::uintptr_t>(bitmap)));
  } else {
    hooks.draw_background(
        title_dialog_window(), nullptr, x, y, dialog_width_pixels,
        dialog_height, 0U, 0U);
  }

  std::uint32_t text_origin_y =
      ((dialog_height - 0x10U -
        static_cast<std::uint32_t>(visible_rows) * row_height) >> 1U) +
      8U;
  const std::uint32_t scrollbar_x =
      x + static_cast<std::uint32_t>(text_width) * 8U + 0x10U;

  auto& scrollbar = title_scrollbar;
  hooks.initialize_six_fields_title_string_dialog_dependencies(
      scrollbar.data(), scrollbar_x >> 3U, y + text_origin_y,
      static_cast<std::uint32_t>(visible_rows) * row_height, visible_rows,
      total_rows);

  if (scrollbar_active) {
    if (selected != nullptr && (flags_byte & 0x20U) != 0U) {
      hooks.refresh_thumb(
          scrollbar.data(), nullptr,
          static_cast<std::int32_t>(initial_selection));
    }
    hooks.redraw_frame(scrollbar.data(), nullptr);
  }

  if (!scroll_mode) {
    hooks.draw_rows(
        list.data(), nullptr, static_cast<std::int32_t>((x >> 3U) + 1U),
        signed_bits(y + text_origin_y), 0x14U, 0U);
  } else {
    hooks.set_surface_state(4U);
    hooks.set_color(0xACU);
    hooks.set_tail_color(0U);
    std::uint8_t row = 0U;
    while (row < visible_rows) {
      const auto length = hooks.string_length(
          strings[initial_selection + row]);
      hooks.move_text(
          (x >> 3U) + 1U +
              ((static_cast<std::uint32_t>(text_width) - length) >> 1U),
          y + static_cast<std::uint32_t>(row) * row_height +
              (row_height - 0x10U) / 2U + text_origin_y);
      hooks.draw_formatted_text(
          native_pointer(0x00492F38U), kInitialTextFormat,
          strings[initial_selection + row]);
      row = static_cast<std::uint8_t>(row + 1U);
    }
  }

  hooks.show_cursor(tracker);
  hooks.wait_for_interaction_end();

  std::uint32_t result = 0xFFFEU;
  std::uint32_t previous_hover = 0xFFFEU;
  bool scroll_redraw = false;
  bool running = true;
  while (running) {
    hooks.pump_message();
    if (!scroll_mode) {
      hooks.update_cursor_write_state_stream(0);
      if (hooks.interaction_code_run_title_string_dialog(
              tracker, nullptr) == 1U) {
        result = hooks.process_rows(list.data(), nullptr);
        if (result != 0xFFU) break;
        if (hooks.has_row_state(list.data(), nullptr) == 0U &&
            (flags_byte & 1U) == 0U) {
          result = 0xFFFEU;
          break;
        }
      }
    } else {
      hooks.poll_cursor(tracker, nullptr);
      const auto pointer_x = hooks.cursor_x(
          tracker);
      const auto pointer_y = hooks.cursor_y(
          tracker);
      bool over_scrollbar = false;
      const std::uint32_t list_bottom =
          y + text_origin_y +
          static_cast<std::uint32_t>(visible_rows) * row_height;
      if (pointer_x < x || pointer_x >= scrollbar_x ||
          pointer_y < y + text_origin_y || pointer_y >= list_bottom) {
        result = 0xFFFEU;
        if (scrollbar_x <= pointer_x && pointer_x < scrollbar_x + 0x10U &&
            pointer_y >= y + text_origin_y && pointer_y < list_bottom) {
          over_scrollbar = true;
        }
      } else {
        result = (pointer_y - y - text_origin_y) / row_height;
      }

      if (previous_hover != result) {
        if (previous_hover != 0xFFFEU) {
          if (scroll_redraw) {
            scroll_redraw = false;
          } else {
            hooks.select_surface(0);
            const auto bitmap = hooks.overlay_process_title_row_interaction(
                native_pointer(0x004AF490U), nullptr);
            hooks.draw_bitmap_draw_map_viewport_border(
                signed_bits(x + 8U),
                signed_bits(y + text_origin_y +
                            previous_hover * row_height),
                static_cast<std::uint32_t>(text_width) * 8U, row_height,
                bitmap);
          }
        }
        if (result != 0xFFFEU) {
          const auto bitmap = hooks.overlay_process_title_row_interaction(
              native_pointer(0x004AF490U), nullptr);
          hooks.capture_bitmap(
              signed_bits(x + 8U),
              signed_bits(y + text_origin_y + result * row_height),
              static_cast<std::uint32_t>(text_width) * 8U, row_height,
              bitmap);
          hooks.fill_rectangle(
              signed_bits(x + 0x0CU),
              signed_bits(y + text_origin_y + result * row_height),
              static_cast<std::int32_t>(
                  static_cast<std::uint32_t>(text_width) * 8U - 8U),
              row_height, 1, 0x3AU);
        }
        hooks.show_cursor(tracker);
        previous_hover = result;
      }

      if (hooks.interaction_code_run_title_string_dialog(
              tracker, nullptr) == 1U) {
        scroll_redraw = false;
        if (scrollbar_active) {
          const auto position = hooks.update_scrollbar(
              scrollbar.data(), nullptr);
          if (position != initial_selection) {
            initial_selection = position;
            scroll_redraw = true;
          }
        }

        hooks.poll_cursor(tracker, nullptr);
        const auto click_x = hooks.cursor_x(
            tracker);
        const auto click_y = hooks.cursor_y(
            tracker);
        const std::uint32_t clicked_list_bottom =
            y + text_origin_y +
            static_cast<std::uint32_t>(visible_rows) * row_height;
        if (click_x < x || click_x >= scrollbar_x ||
            click_y < y + text_origin_y || click_y >= clicked_list_bottom) {
          result = 0xFFU;
        }

        if (scroll_redraw) {
          scroll_redraw = true;
          previous_hover = 0xFFU;
          result = 0xFFU;
          hooks.retain_frame();
          const auto bitmap = hooks.lookup_resource(
              resources, nullptr, 0U, 0U, 4U);
          hooks.draw_bitmap_draw_map_viewport_border(
              signed_bits(x + 8U), signed_bits(y + text_origin_y),
              static_cast<std::uint32_t>(text_width) * 8U,
              static_cast<std::int32_t>(
                  static_cast<std::uint32_t>(visible_rows) * row_height),
              reinterpret_cast<const std::uint8_t*>(
                  static_cast<std::uintptr_t>(bitmap)));
          hooks.set_color(0xACU);
          std::uint8_t row = 0U;
          while (row < visible_rows) {
            const auto length = hooks.string_length(
                strings[initial_selection + row]);
            hooks.move_text(
                (x >> 3U) + 1U +
                    ((static_cast<std::uint32_t>(text_width) - length) >>
                     1U),
                y + text_origin_y +
                    static_cast<std::uint32_t>(row) * row_height +
                    (row_height - 0x10U) / 2U);
            hooks.draw_formatted_text(
                native_pointer(0x00492F38U), kRedrawTextFormat,
                strings[initial_selection + row]);
            row = static_cast<std::uint8_t>(row + 1U);
          }
          hooks.release_frame();
          hooks.show_cursor(tracker);
          hooks.wait_for_interaction_end();
        }

        if (((result != 0xFFFEU && result != 0xFFU) && !scroll_redraw) ||
            !over_scrollbar) {
          break;
        }
      }
    }

    if (hooks.interaction_code_run_title_string_dialog(
            tracker, nullptr) == 2U &&
        (flags_byte & 1U) == 0U) {
      result = 0xFFFEU;
      break;
    }
  }

  hooks.wait_for_interaction_end();
  if (!plain_background) {
    hooks.pop_window(title_dialog_window(), nullptr);
  }
  if (selected != nullptr && (flags_byte & 0x20U) != 0U) {
    *selected = static_cast<std::uint8_t>(initial_selection);
  }

  const auto return_value = result == 0xFFFEU
                                ? static_cast<std::uint8_t>(0xFFU)
                                : static_cast<std::uint8_t>(
                                      initial_selection + result);
  hooks.destroy_scrollbar(scrollbar.data(), nullptr);
  hooks.destroy_list(list.data(), nullptr);
  return return_value;
}

}  // namespace caocao::native
