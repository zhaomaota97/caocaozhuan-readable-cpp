#include <caocao/native/title_string_dialog.hpp>

#include <caocao/native/dialog_support.hpp>
#include <caocao/native/dialog_window.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/input_queue.hpp>
#include <caocao/native/mouse_input.hpp>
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

constexpr std::uint32_t kInitialTextFormat48c830 = 0x0048C830U;
constexpr std::uint32_t kRedrawTextFormat48c834 = 0x0048C834U;

alignas(8) std::array<std::uint8_t, 0x79> dialog_window_4b6930{};
alignas(8) std::array<std::uint8_t, 0x134> title_list_42e4b9{};
alignas(8) std::array<std::uint8_t, 0x18> title_scrollbar_42e4b9{};
alignas(8) std::array<std::uint8_t, 0x40> cursor_tracker_497fb0{};
alignas(8) std::array<std::uint8_t, 4> resource_container_4ae4c8{};
alignas(8) std::array<std::uint8_t, 0x5000> overlay_4af490{};

void* native_pointer(std::uint32_t value) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}

std::int32_t signed_bits(std::uint32_t value) noexcept {
  return std::bit_cast<std::int32_t>(value);
}

void __cdecl default_set_surface_state(std::uint8_t value) noexcept {
  set_text_surface_state_40ed36(
      fixed_text_layout_cursor_492f38().surface, value);
}

void __cdecl default_set_color(std::uint8_t value) noexcept {
  set_text_surface_color_40ec84(
      fixed_text_layout_cursor_492f38().surface, value);
}

void __cdecl default_set_tail_color(std::uint8_t value) noexcept {
  set_text_surface_tail_color_40ecbc(
      fixed_text_layout_cursor_492f38().surface, value);
}

void __cdecl default_move_text(std::uint32_t x, std::uint32_t y) noexcept {
  move_text_to(fixed_text_layout_cursor_492f38(), x, y);
}

void __cdecl default_draw_formatted_text(
    void* surface, std::uint32_t format, const char* text) noexcept {
  draw_formatted_text_40faa0(
      surface, reinterpret_cast<const std::uint8_t*>(
                   static_cast<std::uintptr_t>(format)),
      text);
}

std::uint8_t* __fastcall default_overlay(void*, void*) noexcept {
  return overlay_4af490.data();
}

std::uint32_t __fastcall default_lookup_resource(
    void* object, void*, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  return container_extent_pointer_47fa40(
      object, offset, first_index, count);
}

void __fastcall destroy_scrollbar_42b510(void* object, void*) noexcept {
  empty_thiscall_42b510(object);
}

void __fastcall destroy_title_list_42fa20(void* object, void*) noexcept {
  destroy_nested_records_42fa20(object, nullptr);
}

void __fastcall show_cursor(void* tracker) noexcept {
  show_tracker_cursor_426066(tracker);
}

void __fastcall poll_cursor(void* tracker, void*) noexcept {
  poll_scrollbar_cursor_425bc2(tracker, nullptr);
}

std::uint32_t __fastcall interaction_code(void* tracker, void*) noexcept {
  return scrollbar_interaction_state_425c0d(tracker, nullptr);
}

std::uint32_t __cdecl cursor_x_425c26(const void* tracker) noexcept {
  return field_u32_425c26(tracker);
}

std::uint32_t __cdecl cursor_y_425c37(const void* tracker) noexcept {
  return field_u32_425c37(tracker);
}

constexpr TitleStringDialogDependencies kDefaultDependencies = {
    &drain_renderer_messages_before_delay_42c557,
    &string_length_47fc5a,
    &global_byte_4ac63c_equals_3_40b922,
    &update_game_window_cursor_42b81b,
    &draw_dialog_window_4735bb,
    &draw_dialog_window_background_473202,
    &default_lookup_resource,
    &capture_surface_bitmap_47e251,
    &initialize_title_string_list_42f890,
    &initialize_six_fields_42f810,
    &refresh_window_thumb_473a5b,
    &redraw_window_frame_4736ec,
    &draw_title_list_rows_4740e5,
    &process_title_list_rows_4741df,
    &title_list_has_row_state_474237,
    &wait_for_cursor_interaction_end_42c600,
    &draw_dialog_window_top_layer_473623,
    &destroy_scrollbar_42b510,
    &destroy_title_list_42fa20,
    &show_cursor,
    &default_set_surface_state,
    &default_set_color,
    &default_set_tail_color,
    &select_surface_draw_base_47cae3,
    &configure_selected_primary_surface_47d1f1,
    &default_move_text,
    &default_draw_formatted_text,
    &retain_render_frame_41e5db,
    &release_render_frame_41e5f6,
    &default_overlay,
    &draw_surface_bitmap_47e09b,
    &fill_dialog_rectangle_41e6a3,
    &poll_cursor,
    &interaction_code,
    &cursor_x_425c26,
    &cursor_y_425c37,
    &update_scrollbar_pointer_47371d,
    &pump_window_message_47eac4,
};

TitleStringDialogDependencies dependencies = kDefaultDependencies;

}  // namespace

TitleStringDialogDependencies& title_string_dialog_dependencies() noexcept {
  return dependencies;
}

void reset_title_string_dialog_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint8_t __cdecl run_title_string_dialog_42e4b9(
    std::uint32_t x, std::uint32_t y, const char* const* strings,
    std::uint32_t initial_max_rows, std::uint32_t flags,
    const std::uint8_t* fixed_data, std::uint32_t minimum_width,
    std::uint8_t* selected) noexcept {
  auto& hooks = title_string_dialog_dependencies();
  const auto flags_byte = static_cast<std::uint8_t>(flags);
  const bool scroll_mode = (flags_byte & 0x80U) != 0U;
  const bool plain_background = (flags_byte & 0x40U) != 0U;
  constexpr std::uint8_t row_height = 0x14U;

  std::uint32_t initial_selection = 0U;
  if (selected != nullptr && (flags_byte & 0x20U) != 0U) {
    initial_selection = *selected;
  }

  hooks.drain_input_42c557();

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

  auto& list = title_list_42e4b9;
  hooks.initialize_list_42f890(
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

  (void)hooks.editor_mode_40b922();
  hooks.update_cursor_42b81b(0);

  const std::uint32_t dialog_width =
      (static_cast<std::uint32_t>(text_width) * 8U + 0x10U) / 0x30U + 1U;
  const std::uint32_t dialog_width_pixels = dialog_width * 0x30U;
  if (!plain_background) {
    hooks.draw_window_4735bb(
        dialog_window_4b6930.data(), nullptr, x, y, dialog_width_pixels,
        dialog_height, 0U);
    const auto bitmap = hooks.lookup_resource_47fa40(
        resource_container_4ae4c8.data(), nullptr, 0U, 0U, 4U);
    hooks.capture_bitmap_47e251(
        signed_bits(x + 8U), signed_bits(y + 8U),
        static_cast<std::uint32_t>(text_width) * 8U,
        signed_bits(static_cast<std::uint32_t>(visible_rows) * row_height),
        reinterpret_cast<std::uint8_t*>(
            static_cast<std::uintptr_t>(bitmap)));
  } else {
    hooks.draw_background_473202(
        dialog_window_4b6930.data(), nullptr, x, y, dialog_width_pixels,
        dialog_height, 0U, 0U);
  }

  std::uint32_t text_origin_y =
      ((dialog_height - 0x10U -
        static_cast<std::uint32_t>(visible_rows) * row_height) >> 1U) +
      8U;
  const std::uint32_t scrollbar_x =
      x + static_cast<std::uint32_t>(text_width) * 8U + 0x10U;

  auto& scrollbar = title_scrollbar_42e4b9;
  hooks.initialize_six_fields_42f810(
      scrollbar.data(), scrollbar_x >> 3U, y + text_origin_y,
      static_cast<std::uint32_t>(visible_rows) * row_height, visible_rows,
      total_rows);

  if (scrollbar_active) {
    if (selected != nullptr && (flags_byte & 0x20U) != 0U) {
      hooks.refresh_thumb_473a5b(
          scrollbar.data(), nullptr,
          static_cast<std::int32_t>(initial_selection));
    }
    hooks.redraw_frame_4736ec(scrollbar.data(), nullptr);
  }

  if (!scroll_mode) {
    hooks.draw_rows_4740e5(
        list.data(), nullptr, static_cast<std::int32_t>((x >> 3U) + 1U),
        signed_bits(y + text_origin_y), 0x14U, 0U);
  } else {
    hooks.set_surface_state_40ed36(4U);
    hooks.set_color_40ec84(0xACU);
    hooks.set_tail_color_40ecbc(0U);
    std::uint8_t row = 0U;
    while (row < visible_rows) {
      const auto length = hooks.string_length_47fc5a(
          strings[initial_selection + row]);
      hooks.move_text_40ebd7(
          (x >> 3U) + 1U +
              ((static_cast<std::uint32_t>(text_width) - length) >> 1U),
          y + static_cast<std::uint32_t>(row) * row_height +
              (row_height - 0x10U) / 2U + text_origin_y);
      hooks.draw_formatted_text_40faa0(
          native_pointer(0x00492F38U), kInitialTextFormat48c830,
          strings[initial_selection + row]);
      row = static_cast<std::uint8_t>(row + 1U);
    }
  }

  hooks.show_cursor_426066(cursor_tracker_497fb0.data());
  hooks.wait_for_interaction_end_42c600();

  std::uint32_t result = 0xFFFEU;
  std::uint32_t previous_hover = 0xFFFEU;
  bool scroll_redraw = false;
  bool running = true;
  while (running) {
    hooks.pump_message_47eac4();
    if (!scroll_mode) {
      hooks.update_cursor_42b81b(0);
      if (hooks.interaction_code_425c0d(
              cursor_tracker_497fb0.data(), nullptr) == 1U) {
        result = hooks.process_rows_4741df(list.data(), nullptr);
        if (result != 0xFFU) break;
        if (hooks.has_row_state_474237(list.data(), nullptr) == 0U &&
            (flags_byte & 1U) == 0U) {
          result = 0xFFFEU;
          break;
        }
      }
    } else {
      hooks.poll_cursor_425bc2(cursor_tracker_497fb0.data(), nullptr);
      const auto pointer_x = hooks.cursor_x_425c26(
          cursor_tracker_497fb0.data());
      const auto pointer_y = hooks.cursor_y_425c37(
          cursor_tracker_497fb0.data());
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
            hooks.select_surface_47cae3(0);
            const auto bitmap = hooks.overlay_40e090(
                native_pointer(0x004AF490U), nullptr);
            hooks.draw_bitmap_47e09b(
                signed_bits(x + 8U),
                signed_bits(y + text_origin_y +
                            previous_hover * row_height),
                static_cast<std::uint32_t>(text_width) * 8U, row_height,
                bitmap);
          }
        }
        if (result != 0xFFFEU) {
          const auto bitmap = hooks.overlay_40e090(
              native_pointer(0x004AF490U), nullptr);
          hooks.capture_bitmap_47e251(
              signed_bits(x + 8U),
              signed_bits(y + text_origin_y + result * row_height),
              static_cast<std::uint32_t>(text_width) * 8U, row_height,
              bitmap);
          hooks.fill_rectangle_41e6a3(
              signed_bits(x + 0x0CU),
              signed_bits(y + text_origin_y + result * row_height),
              static_cast<std::int32_t>(
                  static_cast<std::uint32_t>(text_width) * 8U - 8U),
              row_height, 1, 0x3AU);
        }
        hooks.show_cursor_426066(cursor_tracker_497fb0.data());
        previous_hover = result;
      }

      if (hooks.interaction_code_425c0d(
              cursor_tracker_497fb0.data(), nullptr) == 1U) {
        scroll_redraw = false;
        if (scrollbar_active) {
          const auto position = hooks.update_scrollbar_47371d(
              scrollbar.data(), nullptr);
          if (position != initial_selection) {
            initial_selection = position;
            scroll_redraw = true;
          }
        }

        hooks.poll_cursor_425bc2(cursor_tracker_497fb0.data(), nullptr);
        const auto click_x = hooks.cursor_x_425c26(
            cursor_tracker_497fb0.data());
        const auto click_y = hooks.cursor_y_425c37(
            cursor_tracker_497fb0.data());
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
          hooks.retain_frame_41e5db();
          const auto bitmap = hooks.lookup_resource_47fa40(
              resource_container_4ae4c8.data(), nullptr, 0U, 0U, 4U);
          hooks.draw_bitmap_47e09b(
              signed_bits(x + 8U), signed_bits(y + text_origin_y),
              static_cast<std::uint32_t>(text_width) * 8U,
              static_cast<std::int32_t>(
                  static_cast<std::uint32_t>(visible_rows) * row_height),
              reinterpret_cast<const std::uint8_t*>(
                  static_cast<std::uintptr_t>(bitmap)));
          hooks.set_color_40ec84(0xACU);
          std::uint8_t row = 0U;
          while (row < visible_rows) {
            const auto length = hooks.string_length_47fc5a(
                strings[initial_selection + row]);
            hooks.move_text_40ebd7(
                (x >> 3U) + 1U +
                    ((static_cast<std::uint32_t>(text_width) - length) >>
                     1U),
                y + text_origin_y +
                    static_cast<std::uint32_t>(row) * row_height +
                    (row_height - 0x10U) / 2U);
            hooks.draw_formatted_text_40faa0(
                native_pointer(0x00492F38U), kRedrawTextFormat48c834,
                strings[initial_selection + row]);
            row = static_cast<std::uint8_t>(row + 1U);
          }
          hooks.release_frame_41e5f6();
          hooks.show_cursor_426066(cursor_tracker_497fb0.data());
          hooks.wait_for_interaction_end_42c600();
        }

        if (((result != 0xFFFEU && result != 0xFFU) && !scroll_redraw) ||
            !over_scrollbar) {
          break;
        }
      }
    }

    if (hooks.interaction_code_425c0d(
            cursor_tracker_497fb0.data(), nullptr) == 2U &&
        (flags_byte & 1U) == 0U) {
      result = 0xFFFEU;
      break;
    }
  }

  hooks.wait_for_interaction_end_42c600();
  if (!plain_background) {
    hooks.pop_window_473623(dialog_window_4b6930.data(), nullptr);
  }
  if (selected != nullptr && (flags_byte & 0x20U) != 0U) {
    *selected = static_cast<std::uint8_t>(initial_selection);
  }

  const auto return_value = result == 0xFFFEU
                                ? static_cast<std::uint8_t>(0xFFU)
                                : static_cast<std::uint8_t>(
                                      initial_selection + result);
  hooks.destroy_scrollbar_42b510(scrollbar.data(), nullptr);
  hooks.destroy_list_42fa20(list.data(), nullptr);
  return return_value;
}

}  // namespace caocao::native
