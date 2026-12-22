#include <caocao/native/session_status_panel.hpp>

#include <caocao/native/character_output.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/startup_heap.hpp>
#include <caocao/native/text_formatting.hpp>
#include <caocao/native/text_layout_cursor.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::array<SessionStatusRectangle, 2> kRectangles = {{
    {0x12c, 0x0f4}, {0x184, 0x10a}}};
constexpr std::array<std::uint32_t, 2> kDetailIndices = {1U, 2U};
constexpr std::array<const char*, 4> kDetailLabels = {{
    "\xB5\xC8\xBC\xB6",
    "\xB9\xA5\xBB\xF7\xC1\xA6",
    "\xBE\xAB\xC9\xF1\xC1\xA6",
    "\xB7\xC0\xD3\xF9\xC1\xA6",
}};
constexpr char kStatusCaption[] =
    "\xB2\xBF\xB6\xD3\xCA\xF4\xD0\xD4";
constexpr char kStatusSuffix[] = "\xCB\xB3";
constexpr char kDetailFormat[] = "<%s%s%s>%s";
constexpr char kCaptionFormat[] = "%s%s";
constexpr char kEmpty[] = {0};
constexpr std::uint32_t kRowBytes = 0x58U;
constexpr std::uint32_t kRowHeight = 0x10U;
constexpr std::uint32_t kTemporaryBytes = 0x580U;

std::uint32_t active_order_mode() noexcept {
  return 1U;
}

std::uint32_t __fastcall default_resolve_bitmap(
    void* holder, void*, std::uint32_t offset, std::uint32_t first,
    std::uint32_t count) noexcept {
  return container_extent_pointer(holder, offset, first, count);
}

void __cdecl default_select_surface(std::int32_t surface) noexcept {
  select_surface_draw_base(surface);
}

void __cdecl default_begin_render() noexcept {
  retain_render_frame();
}

void __cdecl default_end_render() noexcept {
  release_render_frame();
}

void __cdecl default_draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  draw_surface_bitmap(x, y, width, height, bitmap);
}

void __cdecl default_capture_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept {
  capture_surface_bitmap(x, y, width, height, bitmap);
}

std::uint32_t __cdecl default_allocate(std::uint32_t size) noexcept {
  return allocate_heap_block_startup_heap_slot_1(size, 1U);
}

void __cdecl default_free(std::uint32_t block) noexcept {
  free_heap_block_default_free_heap_block(block);
}

void __cdecl default_set_text_surface_state(std::uint32_t value) noexcept {
  set_text_surface_state(fixed_text_layout_cursor().surface,
                         static_cast<std::uint8_t>(value));
}

void __cdecl default_set_text_shadow_enabled(std::uint32_t value) noexcept {
  set_text_shadow_enabled(fixed_text_layout_cursor(), value);
}

void __cdecl default_set_text_color(std::uint32_t value) noexcept {
  set_text_surface_color(fixed_text_layout_cursor().surface,
                         static_cast<std::uint8_t>(value));
}

void __cdecl default_set_text_tail_color(std::uint32_t value) noexcept {
  set_text_surface_tail_color(fixed_text_layout_cursor().surface,
                              static_cast<std::uint8_t>(value));
}

void __cdecl default_move_text(std::uint32_t x, std::uint32_t y) noexcept {
  move_text_to(fixed_text_layout_cursor(), x, y);
}

void __cdecl default_draw_text(const void*, const char* text) noexcept {
  draw_formatted_text(nullptr, reinterpret_cast<const std::uint8_t*>(text));
}

const SessionStatusPanelDependencies kDefaultDependencies = {
    &default_select_surface,
    &default_begin_render,
    &default_end_render,
    &default_resolve_bitmap,
    &default_draw_bitmap,
    &default_capture_bitmap,
    &swap_startup_heap_retry_flag,
    &default_allocate,
    &default_free,
    &configure_selected_primary_surface,
    &default_set_text_surface_state,
    &default_set_text_shadow_enabled,
    &default_set_text_color,
    &default_set_text_tail_color,
    &default_move_text,
    &default_draw_text,
    kRectangles.data(),
    kEmpty,
    kStatusCaption,
    kStatusSuffix,
    kDetailLabels.data(),
    kDetailIndices.data(),
    &active_order_mode,
};

SessionStatusPanelDependencies dependencies = kDefaultDependencies;

std::uint8_t* temporary_pointer(std::uint32_t address) noexcept {
  return reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(address));
}

thread_local char* format_output = nullptr;

void emit_formatted_byte(std::uint8_t value) noexcept {
  *format_output++ = static_cast<char>(value);
}

void format_to_buffer(
    char* output, const char* format,
    const std::uint32_t* arguments) noexcept {
  if (format == nullptr) {
    *output = 0;
    return;
  }
  format_output = output;
  (void)format_message(&emit_formatted_byte, format, arguments);
  *format_output = 0;
}

}  // namespace

SessionStatusPanelDependencies&
session_status_panel_dependencies() noexcept {
  return dependencies;
}

void reset_session_status_panel_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall draw_session_status_row(
    void*, std::uint32_t region, const char* text,
    std::uint8_t text_color, std::uint32_t redraw) noexcept {
  std::uint8_t* first = nullptr;
  std::uint8_t* shifted = nullptr;
  if (redraw != 0U) {
    const auto previous_retry = dependencies.swap_heap_retry(0U);
    first = temporary_pointer(dependencies.allocate(kTemporaryBytes));
    shifted = temporary_pointer(dependencies.allocate(kTemporaryBytes));
    (void)dependencies.swap_heap_retry(previous_retry);
    if (first != nullptr && shifted != nullptr) {
      const auto& rectangle = dependencies.rectangles[region & 0xffU];
      dependencies.capture_bitmap(
          rectangle.x, rectangle.y, kRowBytes,
          static_cast<std::int32_t>(kRowHeight), first);
      dependencies.capture_bitmap(
          rectangle.x + 2, rectangle.y + 4, kRowBytes,
          static_cast<std::int32_t>(kRowHeight), shifted);
      dependencies.draw_bitmap(
          rectangle.x, rectangle.y, kRowBytes,
          static_cast<std::int32_t>(kRowHeight), shifted);
    }
  }

  dependencies.configure_primary_surface(0U, 0x1fU, 0U);
  dependencies.set_text_surface_state(4U);
  dependencies.set_text_shadow_enabled(0U);
  dependencies.set_text_color(text_color);
  const auto& rectangle = dependencies.rectangles[region & 0xffU];
  dependencies.move_text(
      static_cast<std::uint32_t>(rectangle.x + 4) >> 3U,
      static_cast<std::uint32_t>(rectangle.y));
  dependencies.draw_text(nullptr, text);
  dependencies.set_text_color(0x12U);

  if (redraw != 0U && first != nullptr && shifted != nullptr) {
    dependencies.capture_bitmap(
        rectangle.x, rectangle.y, kRowBytes,
        static_cast<std::int32_t>(kRowHeight), shifted);
    dependencies.draw_bitmap(
        rectangle.x, rectangle.y, kRowBytes,
        static_cast<std::int32_t>(kRowHeight), first);
    dependencies.draw_bitmap(
        rectangle.x + 2, rectangle.y + 4, kRowBytes,
        static_cast<std::int32_t>(kRowHeight), shifted);
  }

  if (first != nullptr) {
    dependencies.free(static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(first)));
    dependencies.free(static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(shifted)));
  }
}

void __fastcall paint_session_status_panel(void* object) noexcept {
  dependencies.select_surface(7);
  dependencies.begin_render();

  auto* holder = static_cast<std::uint8_t*>(object) + 0x74U;
  auto bitmap = temporary_pointer(
      dependencies.resolve_bitmap(holder, nullptr, 0U, 0U, 4U));
  dependencies.draw_bitmap(0x12c, 0x0f4, 0x5a, 0x2a, bitmap);

  std::array<char, 0x58> title{};
  constexpr std::uint32_t no_arguments[1] = {0U};
  format_to_buffer(title.data(), dependencies.title_format, no_arguments);

  std::array<char, 0x58> status{};
  const std::uint32_t caption_arguments[2] = {
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          dependencies.status_caption)),
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          dependencies.status_suffix))};
  format_to_buffer(status.data() + 0x0bU, kCaptionFormat, caption_arguments);

  for (std::uint32_t label_index = 2U; label_index < 6U; ++label_index) {
    const char* label = dependencies.detail_labels[label_index - 2U];
    const auto suffix_length = static_cast<std::uint32_t>(
        std::strlen(dependencies.status_suffix));
    const auto label_length = static_cast<std::uint32_t>(std::strlen(label));
    const auto first_padding =
        (10U - suffix_length - label_length - 1U) >> 1U;
    const auto second_padding =
        10U - suffix_length - label_length - 2U - first_padding;
    std::array<char, 10> leading{};
    std::array<char, 10> trailing{};
    std::memset(leading.data(), ' ', leading.size());
    std::memset(trailing.data(), ' ', trailing.size());
    leading[first_padding] = 0;
    trailing[second_padding] = 0;
    const std::uint32_t format_arguments[4] = {
        static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
            leading.data())),
        static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(label)),
        static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
            trailing.data())),
        static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
            dependencies.status_suffix))};
    format_to_buffer(
        status.data() + label_index * 0x0bU, kDetailFormat,
        format_arguments);
  }

  holder = static_cast<std::uint8_t*>(object) + 0x74U;
  bitmap = temporary_pointer(
      dependencies.resolve_bitmap(holder, nullptr, 0U, 0U, 4U));
  dependencies.draw_bitmap(0x12c, 0x0f4, 0x5a, 0x2a, bitmap);
  const auto current_active = dependencies.active_order_mode();
  for (std::uint32_t row = 0U; row < 2U; ++row) {
    const auto status_index = dependencies.detail_indices[row];
    const auto text_color =
        status_index == current_active ? 0x12U : 0x18U;
    const char* text = status.data() + status_index * 0x0bU;
    const auto hovered =
        static_cast<const std::uint8_t*>(object)[0x104] == row;
    if (hovered) {
      draw_session_status_row(
          nullptr, row, text, static_cast<std::uint8_t>(text_color), 1U);
    } else {
      draw_session_status_row(nullptr, row, text, 0x1fU, 1U);
      draw_session_status_row(
          nullptr, row, text, static_cast<std::uint8_t>(text_color), 0U);
    }
  }

  dependencies.end_render();
  dependencies.select_surface(0);
}

}  // namespace caocao::native
