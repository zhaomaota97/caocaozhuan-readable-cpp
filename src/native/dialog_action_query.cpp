#include <caocao/native/dialog_action_query.hpp>

#include <caocao/native/dialog_support.hpp>
#include <caocao/native/dialog_text.hpp>
#include <caocao/native/dialog_window.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/input_queue.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/palette_blend.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/text_layout_cursor.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/window_state.hpp>

#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kMapObject = 0x004B4250U;
constexpr std::uintptr_t kTextObject = 0x00492F38U;
constexpr std::uintptr_t kDialogObject = 0x004B6930U;
constexpr std::uintptr_t kPixelContainer = 0x004AE4C8U;
constexpr std::uintptr_t kDialogResource = 0x004AC538U;
constexpr std::uintptr_t kSpriteContainer = 0x004AEB50U;
constexpr std::uintptr_t kActionRecordBase = 0x004A1B68U;
constexpr std::uintptr_t kCursorTracker = 0x00497FB0U;
constexpr std::uint32_t kActionRecordStride = 0x48U;
constexpr std::uint32_t kPixelSourceOffset = 0x0B100U;
constexpr std::uint32_t kMaskOffset = 0x0C500U;
constexpr std::uint32_t kBlendOffset = 0x0D900U;
constexpr std::uint32_t kTextCaptureOffset = 0x06900U;
constexpr std::uint32_t kTextCaptureStride = 0x01440U;
constexpr std::uint32_t kPanelWidth = 0x120U;
constexpr std::uint32_t kPanelHeight = 0x40U;
constexpr std::uint32_t kRowHeight = 0x12U;
constexpr std::uint32_t kPortraitWidth = 0x40U;
constexpr std::uint32_t kPortraitHeight = 0x50U;
constexpr std::uint8_t kNoSelection = 0xFFU;

std::uint32_t __fastcall default_map_height(
    const void* object, void*) noexcept {
  return field_u32_default_x(object);
}

std::uint32_t __fastcall default_map_width(
    const void* object, void*) noexcept {
  return field_u32_default_width(object);
}

void __cdecl default_drain_messages() noexcept {
  drain_renderer_messages_before_delay();
}

void __fastcall default_set_text_state(
    void*, void*, std::uint32_t value) noexcept {
  set_text_surface_state(fixed_text_layout_cursor().surface,
                         static_cast<std::uint8_t>(value));
}

void __fastcall default_set_text_tail(
    void*, void*, std::uint32_t value) noexcept {
  set_text_surface_tail_color(fixed_text_layout_cursor().surface,
                              static_cast<std::uint8_t>(value));
}

void __cdecl default_retain_frame() noexcept {
  retain_render_frame();
}

void __fastcall default_draw_window(
    void* object, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height,
    std::uint32_t style) noexcept {
  draw_dialog_window(object, nullptr, x, y, width, height, style);
}

void __cdecl default_release_frame() noexcept {
  release_render_frame();
}

void __cdecl default_configure_surface(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  configure_selected_primary_surface(state, color, tail_color);
}

std::uint32_t __fastcall default_container(
    void* object, void*, std::uint32_t offset, std::uint32_t first,
    std::uint32_t count) noexcept {
  return container_extent_pointer(object, offset, first, count);
}

std::int32_t __fastcall default_record_width(
    const void* record, void*) noexcept {
  return dialog_record_width(record, nullptr);
}

std::uint32_t __fastcall default_decode(
    void* resource, void*, std::int32_t index,
    std::uint8_t* output) noexcept {
  return decompress_lzss_resource(resource, index, output);
}

void __cdecl default_capture(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept {
  capture_surface_bitmap(x, y, width, height, bitmap);
}

void __cdecl default_blend(
    std::int32_t width, std::int32_t height,
    const std::uint8_t* source, const std::uint8_t* mask,
    std::uint8_t* output, std::uint8_t frame, std::int32_t mode,
    const std::uint8_t* palette, std::uint8_t palette_mode) noexcept {
  blend_indexed_bitmap(width, height, source, mask, output, frame, mode,
                       palette, palette_mode);
}

void __cdecl default_draw(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  draw_surface_bitmap(x, y, width, height, bitmap);
}

void __cdecl default_fill(
    std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t mode,
    std::uint32_t color) noexcept {
  fill_dialog_rectangle(x, y, width, height, mode, color);
}

void __fastcall default_set_text_color(
    void*, void*, std::uint32_t value) noexcept {
  set_text_surface_color(fixed_text_layout_cursor().surface,
                         static_cast<std::uint8_t>(value));
}

std::int32_t __cdecl default_render_text(
    std::uint32_t x, std::int32_t y, const std::uint8_t* text,
    std::int32_t interactive) noexcept {
  return render_dialog_text(x, y, text, interactive);
}

void* __cdecl default_clear(
    void* memory, std::int32_t value, std::uint32_t count) noexcept {
  return std::memset(memory, value, count);
}

void __cdecl default_send_mouse_move() noexcept {
  (void)get_send_message_entry()(
      reinterpret_cast<void*>(game_window_handle()), 0x0202U, 0U, 0);
}

void __fastcall default_show_cursor(void* object) noexcept {
  show_tracker_cursor(object);
}

void __cdecl default_pump() noexcept {
  pump_window_message();
}

std::uint32_t __fastcall default_cursor_x(
    const void*, void*) noexcept {
  return field_u32_default_x(
      reinterpret_cast<const void*>(kCursorTracker));
}

std::uint32_t __fastcall default_cursor_y(
    const void*, void*) noexcept {
  return field_u32_default_y(
      reinterpret_cast<const void*>(kCursorTracker));
}

std::uint32_t __cdecl default_interaction() noexcept {
  return cursor_interaction_code();
}

void __cdecl default_transform(
    std::uint8_t* bytes, std::uint32_t width, std::uint32_t rows,
    std::uint32_t mode) noexcept {
  transform_palette_bytes(bytes, width, rows, mode);
}

void __fastcall default_set_deadline(
    void* object, void*, std::uint32_t amount) noexcept {
  set_timing_deadline_default_set_deadline(object, nullptr, amount);
}

void __cdecl default_wait() noexcept {
  wait_for_timing();
}

std::uint32_t __fastcall default_draw_top_layer(
    void* object, void*) noexcept {
  draw_dialog_window_top_layer(object, nullptr);
  return 0U;
}

constexpr DialogActionQueryDependencies kDefaultDependencies = {
    &default_map_height,
    &default_map_width,
    &default_drain_messages,
    &default_set_text_state,
    &default_set_text_tail,
    &default_retain_frame,
    &default_draw_window,
    &default_release_frame,
    &default_configure_surface,
    &default_container,
    &default_record_width,
    &default_decode,
    &default_capture,
    &default_blend,
    &default_draw,
    &default_fill,
    &default_set_text_color,
    &default_render_text,
    &default_clear,
    &default_send_mouse_move,
    &default_show_cursor,
    &default_pump,
    &default_cursor_x,
    &default_cursor_y,
    &default_interaction,
    &default_transform,
    &default_set_deadline,
    &default_wait,
    &default_draw_top_layer,
};

DialogActionQueryDependencies dependencies = kDefaultDependencies;

std::uint8_t* pixel_buffer(
    const DialogActionQueryDependencies& hooks,
    std::uint32_t offset) noexcept {
  return reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
      hooks.container(reinterpret_cast<void*>(kPixelContainer), nullptr,
                      offset, 0, 4)));
}

std::uint8_t* sprite_buffer(
    const DialogActionQueryDependencies& hooks,
    std::uint32_t offset) noexcept {
  return reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
      hooks.container(reinterpret_cast<void*>(kSpriteContainer), nullptr,
                      offset, 0, 4)));
}

std::int32_t truncating_divide_by_eight(std::int32_t value) noexcept {
  if (value >= 0) return value / 8;
  return -static_cast<std::int32_t>(
      (static_cast<std::uint32_t>(-static_cast<std::int64_t>(value))) / 8U);
}

}  // namespace

DialogActionQueryDependencies&
dialog_action_query_dependencies() noexcept {
  return dependencies;
}

void reset_dialog_action_query_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint8_t dialog_action_query_hit_test(
    std::uint32_t cursor_x, std::uint32_t cursor_y,
    std::uint32_t panel_x,
    const std::array<std::uint32_t, 3>& row_y,
    std::uint32_t row_count) noexcept {
  if (cursor_x < panel_x || cursor_x >= panel_x + kPanelWidth) {
    return kNoSelection;
  }
  const auto count = std::min<std::uint32_t>(row_count, row_y.size());
  for (std::uint32_t index = 0; index < count; ++index) {
    if (cursor_y >= row_y[index] && cursor_y < row_y[index] + kRowHeight) {
      return static_cast<std::uint8_t>(index);
    }
  }
  return kNoSelection;
}

std::int32_t dialog_action_query_text_column(
    std::uint32_t center_x) noexcept {
  const auto window_x = center_x - 0xD8U;
  const auto text_pixel = window_x + 0x70U;
  return truncating_divide_by_eight(
      std::bit_cast<std::int32_t>(text_pixel));
}

std::uint32_t dialog_action_query_row_y(
    std::uint32_t window_y, std::int32_t row_offset) noexcept {
  return window_y + static_cast<std::uint32_t>(row_offset) - 1U;
}

std::uint32_t __cdecl query_dialog_action(
    const std::uint16_t* text, std::int32_t action_index) noexcept {
  auto& hooks = dependencies;
  const auto map_height = hooks.map_height(
      reinterpret_cast<const void*>(kMapObject), nullptr);
  const auto map_width = hooks.map_width(
      reinterpret_cast<const void*>(kMapObject), nullptr);
  const auto center_x = map_width >> 1U;
  const auto center_y = map_height >> 1U;
  const auto window_x = center_x - 0xD8U;
  const auto window_y = center_y - 0x30U;

  if (readable_runtime_trace_enabled()) {
    std::fprintf(stderr,
                 "dialog-action-query begin map=%lux%lu center=%lu,%lu "
                 "window=%lu,%lu\n",
                 static_cast<unsigned long>(map_width),
                 static_cast<unsigned long>(map_height),
                 static_cast<unsigned long>(center_x),
                 static_cast<unsigned long>(center_y),
                 static_cast<unsigned long>(window_x),
                 static_cast<unsigned long>(window_y));
    std::fflush(stderr);
  }

  hooks.drain_messages();
  hooks.set_text_state(nullptr, nullptr, 4U);
  hooks.set_text_tail(nullptr, nullptr, 0U);
  hooks.retain_frame();
  hooks.draw_window(
      reinterpret_cast<void*>(kDialogObject), nullptr,
      window_x, window_y, 0x1B0U, 0x60U, 1U);
  hooks.release_frame();
  hooks.configure_surface(4U, 0x1FU, 0U);

  auto* const portrait_source = pixel_buffer(hooks, kPixelSourceOffset);
  const auto* const action_record = reinterpret_cast<const void*>(
      kActionRecordBase +
      static_cast<std::uint32_t>(action_index) * kActionRecordStride);
  const auto portrait_width = hooks.record_width(action_record, nullptr);
  (void)hooks.decode(
      reinterpret_cast<void*>(kDialogResource),
      nullptr, portrait_width, portrait_source);

  auto* const portrait_mask = pixel_buffer(hooks, kMaskOffset);
  hooks.capture(
      static_cast<std::int32_t>(center_x - 0xD0U),
      static_cast<std::int32_t>(center_y - 0x28U),
      kPortraitWidth, static_cast<std::int32_t>(kPortraitHeight),
      portrait_mask);

  for (std::uint32_t frame = 0x0FU; frame != 0U; --frame) {
    hooks.retain_frame();
    auto* const blend_output = pixel_buffer(hooks, kBlendOffset);
    auto* const mask = pixel_buffer(hooks, kMaskOffset);
    auto* const source = pixel_buffer(hooks, kPixelSourceOffset);
    hooks.blend(
        static_cast<std::int32_t>(kPortraitWidth),
        static_cast<std::int32_t>(kPortraitHeight),
        source, mask, blend_output,
        static_cast<std::uint8_t>(frame), 1, nullptr, 0U);
    auto* const output = pixel_buffer(hooks, kBlendOffset);
    hooks.draw(
        static_cast<std::int32_t>(center_x - 0xD0U),
        static_cast<std::int32_t>(center_y - 0x28U),
        kPortraitWidth, static_cast<std::int32_t>(kPortraitHeight),
        output);
    hooks.release_frame();
    hooks.set_deadline(timing_deadline_object(), nullptr, 1U);
    hooks.wait();
  }

  hooks.configure_surface(4U, 0x1FU, 0U);
  hooks.retain_frame();
  hooks.fill(
      static_cast<std::int32_t>(center_x - 0x68U),
      static_cast<std::int32_t>(center_y - 0x16U),
      0x120, 0x40, 0, 0x12U);
  hooks.configure_surface(4U, 0x1FU, 0U);

  hooks.draw(
      static_cast<std::int32_t>(center_x - 0x88U),
      static_cast<std::int32_t>(center_y + 0x0CU), 0x10, 0x10,
      sprite_buffer(hooks, 0x198C0U));
  hooks.draw(
      static_cast<std::int32_t>(center_x - 0x78U),
      static_cast<std::int32_t>(center_y - 0x16U), 0x10, 0x40,
      sprite_buffer(hooks, 0x19AC0U));
  hooks.draw(
      static_cast<std::int32_t>(center_x + 0xB8U),
      static_cast<std::int32_t>(center_y - 0x16U), 0x10, 0x40,
      sprite_buffer(hooks, 0x19EC0U));

  std::array<std::uint32_t, 3> row_y{};
  (void)hooks.clear(row_y.data(), 0xFFFF, 3U);
  auto* text_cursor = reinterpret_cast<const std::uint8_t*>(text);
  const auto text_x = dialog_action_query_text_column(center_x);
  std::int32_t row_offset = 0x1E;
  std::uint8_t row_count = 0;

  hooks.send_mouse_move();
  hooks.set_text_color(nullptr, nullptr, 0x1FU);
  while (row_count < row_y.size() &&
         *text_cursor != 0U) {
    if (row_count != 0U) hooks.retain_frame();
    const auto advanced = hooks.render_text(
        static_cast<std::uint32_t>(text_x),
        static_cast<std::int32_t>(window_y) + row_offset,
        text_cursor, 0);
    text_cursor += static_cast<std::size_t>(advanced);
    row_y[row_count] = dialog_action_query_row_y(window_y, row_offset);
    row_offset += 0x14;
    ++row_count;
    hooks.release_frame();
    hooks.set_deadline(timing_deadline_object(), nullptr, 10U);
    hooks.wait();
  }

  const auto panel_x = std::bit_cast<std::int32_t>(
      static_cast<std::uint32_t>(text_x) << 3U);
  if (readable_runtime_trace_enabled()) {
    std::fprintf(stderr,
                 "dialog-action-query rows=%u panel_x=%ld row0=%lu "
                 "row1=%lu row2=%lu\n",
                 static_cast<unsigned int>(row_count),
                 static_cast<long>(panel_x),
                 static_cast<unsigned long>(row_y[0]),
                 static_cast<unsigned long>(row_y[1]),
                 static_cast<unsigned long>(row_y[2]));
    std::fflush(stderr);
  }
  hooks.show_cursor(reinterpret_cast<void*>(kCursorTracker));
  hooks.send_mouse_move();
  auto* const text_panel = pixel_buffer(hooks, kTextCaptureOffset);
  hooks.capture(panel_x, static_cast<std::int32_t>(row_y[0]),
                kPanelWidth, static_cast<std::int32_t>(kPanelHeight),
                text_panel);
  for (std::uint32_t index = 0; index < row_count; ++index) {
    auto* row_bitmap = pixel_buffer(
        hooks, index * kTextCaptureStride);
    hooks.capture(
        panel_x,
        static_cast<std::int32_t>(row_y[index]), kPanelWidth,
        static_cast<std::int32_t>(kRowHeight), row_bitmap);
    row_bitmap = pixel_buffer(
        hooks, index * kTextCaptureStride);
    hooks.transform(row_bitmap, kPanelWidth, kRowHeight, 0U);
  }

  hooks.configure_surface(4U, 0x1FU, 0U);
  int last_selected = -1;
  for (;;) {
    hooks.pump();
    const auto cursor_x = hooks.cursor_x(
        reinterpret_cast<const void*>(kCursorTracker), nullptr);
    const auto cursor_y = hooks.cursor_y(
        reinterpret_cast<const void*>(kCursorTracker), nullptr);

    hooks.retain_frame();
    auto* const panel_bitmap = pixel_buffer(hooks, kTextCaptureOffset);
    hooks.draw(panel_x, static_cast<std::int32_t>(row_y[0]),
               kPanelWidth, static_cast<std::int32_t>(kPanelHeight),
               panel_bitmap);
    const auto selected = dialog_action_query_hit_test(
        cursor_x, cursor_y,
        static_cast<std::uint32_t>(panel_x), row_y, row_count);
    if (readable_runtime_trace_enabled() &&
        static_cast<int>(selected) != last_selected) {
      std::fprintf(stderr,
                   "dialog-action-query hit selected=%d cursor=%lu,%lu\n",
                   static_cast<int>(selected),
                   static_cast<unsigned long>(cursor_x),
                   static_cast<unsigned long>(cursor_y));
      std::fflush(stderr);
      last_selected = static_cast<int>(selected);
    }
    if (selected != kNoSelection) {
      auto* const selected_bitmap = pixel_buffer(
          hooks,
          static_cast<std::uint32_t>(selected) * kTextCaptureStride);
      hooks.draw(
          panel_x,
          static_cast<std::int32_t>(row_y[selected]),
          kPanelWidth, static_cast<std::int32_t>(kRowHeight),
          selected_bitmap);
    }
    hooks.release_frame();

    if (selected != kNoSelection && hooks.read_interaction() == 1U) {
      auto* pressed = pixel_buffer(
          hooks,
          static_cast<std::uint32_t>(selected) * kTextCaptureStride);
      hooks.transform(pressed, kPanelWidth, kRowHeight, 1U);
      pressed = pixel_buffer(
          hooks,
          static_cast<std::uint32_t>(selected) * kTextCaptureStride);
      hooks.draw(
          panel_x, static_cast<std::int32_t>(row_y[selected]),
          kPanelWidth, static_cast<std::int32_t>(kRowHeight), pressed);
      hooks.set_deadline(timing_deadline_object(), nullptr, 2U);
      hooks.wait();
      hooks.show_cursor(reinterpret_cast<void*>(kCursorTracker));
      const auto top_layer = hooks.draw_top_layer(
          reinterpret_cast<void*>(kDialogObject), nullptr);
      if (readable_runtime_trace_enabled()) {
        std::fprintf(stderr,
                     "dialog-action-query selected=%u top=%08lx\n",
                     static_cast<unsigned int>(selected),
                     static_cast<unsigned long>(top_layer));
        std::fflush(stderr);
      }
      return (top_layer & 0xFFFFFF00U) |
             static_cast<std::uint32_t>(selected);
    }
  }
}

}  // namespace caocao::native
