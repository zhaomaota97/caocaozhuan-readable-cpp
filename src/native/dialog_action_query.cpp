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
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/text_layout_cursor.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/window_scrollbar.hpp>
#include <caocao/native/window_state.hpp>

#include <algorithm>
#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kMapObject = 0x004B4250U;
constexpr std::uintptr_t kTextObject = 0x00492F38U;
constexpr std::uintptr_t kDialogObject = 0x004B6930U;
constexpr std::uintptr_t kPixelContainer = 0x004AE4C8U;
constexpr std::uintptr_t kDialogResource = 0x004AC538U;
constexpr std::uintptr_t kSpriteContainer = 0x004AEB50U;
constexpr std::uintptr_t kActionRecordBase = 0x004A1B68U;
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

std::uint8_t* pixel_buffer(std::uint32_t offset) noexcept {
  return reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
      container_extent_pointer(
          reinterpret_cast<void*>(kPixelContainer), offset, 0, 4)));
}

std::uint8_t* sprite_buffer(std::uint32_t offset) noexcept {
  return reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
      container_extent_pointer(
          reinterpret_cast<void*>(kSpriteContainer), offset, 0, 4)));
}

std::int32_t truncating_divide_by_eight(std::int32_t value) noexcept {
  if (value >= 0) return value / 8;
  return -static_cast<std::int32_t>(
      (static_cast<std::uint32_t>(-static_cast<std::int64_t>(value))) / 8U);
}

void send_mouse_move() noexcept {
  (void)get_send_message_entry()(
      reinterpret_cast<void*>(game_window_handle()), 0x0202U, 0U, 0);
}

void configure_text_surface() noexcept {
  auto& surface = fixed_text_layout_cursor().surface;
  set_text_surface_state(surface, 4U);
  set_text_surface_tail_color(surface, 0U);
}

void draw_portrait_base(std::int32_t x, std::int32_t y) noexcept {
  draw_surface_bitmap(
      x, y, kPortraitWidth, static_cast<std::int32_t>(kPortraitHeight),
      pixel_buffer(kMaskOffset));
}

void draw_text_panel_base(
    std::int32_t x, std::int32_t y, const std::uint8_t* bitmap) noexcept {
  draw_surface_bitmap(
      x, y, kPanelWidth, static_cast<std::int32_t>(kPanelHeight), bitmap);
}

void draw_text_row(
    std::int32_t x, std::int32_t y, const std::uint8_t* bitmap) noexcept {
  draw_surface_bitmap(
      x, y, kPanelWidth, static_cast<std::int32_t>(kRowHeight), bitmap);
}

void capture_text_panel(
    std::int32_t x, std::int32_t y, std::uint8_t* bitmap) noexcept {
  capture_surface_bitmap(
      x, y, kPanelWidth, static_cast<std::int32_t>(kPanelHeight), bitmap);
}

void capture_text_row(
    std::int32_t x, std::int32_t y, std::uint8_t* bitmap) noexcept {
  capture_surface_bitmap(
      x, y, kPanelWidth, static_cast<std::int32_t>(kRowHeight), bitmap);
}

}  // namespace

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

std::uint32_t __cdecl query_dialog_action(
    const std::uint16_t* text, std::int32_t action_index) noexcept {
  const auto map_width = field_u32_default_width(
      reinterpret_cast<const void*>(kMapObject));
  const auto map_height = field_u32_default_x(
      reinterpret_cast<const void*>(kMapObject));
  const auto center_x = map_width >> 1U;
  const auto center_y = map_height >> 1U;
  const auto window_x = center_x - 0xD8U;
  const auto window_y = center_y - 0x30U;

  drain_renderer_messages_before_delay();
  configure_text_surface();
  retain_render_frame();
  draw_dialog_window(
      reinterpret_cast<void*>(kDialogObject), nullptr,
      window_x, window_y, 0x1B0U, 0x60U, 1U);
  release_render_frame();
  configure_selected_primary_surface(4U, 0x1FU, 0U);

  auto* const portrait_source = pixel_buffer(kPixelSourceOffset);
  const auto* const action_record = reinterpret_cast<const void*>(
      kActionRecordBase +
      static_cast<std::uint32_t>(action_index) * kActionRecordStride);
  const auto portrait_width = dialog_record_width(action_record, nullptr);
  (void)decompress_lzss_resource(
      reinterpret_cast<void*>(kDialogResource),
      portrait_width, portrait_source);

  auto* const portrait_mask = pixel_buffer(kMaskOffset);
  capture_surface_bitmap(
      static_cast<std::int32_t>(center_x - 0xD0U),
      static_cast<std::int32_t>(center_y - 0x28U),
      kPortraitWidth, static_cast<std::int32_t>(kPortraitHeight),
      portrait_mask);

  auto* const blend_output = pixel_buffer(kBlendOffset);
  for (std::uint32_t frame = 0x0FU; frame != 0U; --frame) {
    retain_render_frame();
    blend_indexed_bitmap(
        static_cast<std::int32_t>(kPortraitWidth),
        static_cast<std::int32_t>(kPortraitHeight),
        portrait_source, portrait_mask, blend_output,
        static_cast<std::uint8_t>(frame), 1, nullptr, 0U);
    draw_portrait_base(
        static_cast<std::int32_t>(center_x - 0xD0U),
        static_cast<std::int32_t>(center_y - 0x28U));
    release_render_frame();
    set_timing_deadline_default_set_deadline(
        timing_deadline_object(), nullptr, 1U);
    wait_for_timing();
  }

  configure_selected_primary_surface(4U, 0x1FU, 0U);
  retain_render_frame();
  fill_dialog_rectangle(
      static_cast<std::int32_t>(center_x - 0x68U),
      static_cast<std::int32_t>(center_y - 0x16U),
      0x120, 0x40, 0, 0x12U);
  configure_selected_primary_surface(4U, 0x1FU, 0U);

  draw_surface_bitmap(
      static_cast<std::int32_t>(center_x - 0x88U),
      static_cast<std::int32_t>(center_y + 0x0CU), 0x10, 0x10,
      sprite_buffer(0x198C0U));
  draw_surface_bitmap(
      static_cast<std::int32_t>(center_x - 0x78U),
      static_cast<std::int32_t>(center_y - 0x16U), 0x10, 0x40,
      sprite_buffer(0x19AC0U));
  draw_surface_bitmap(
      static_cast<std::int32_t>(center_x + 0xB8U),
      static_cast<std::int32_t>(center_y - 0x16U), 0x10, 0x40,
      sprite_buffer(0x19EC0U));

  std::array<std::uint32_t, 3> row_y{};
  row_y.fill(0xFFFFFFFFU);
  auto* text_cursor = reinterpret_cast<const std::uint8_t*>(text);
  const auto text_x = truncating_divide_by_eight(
      static_cast<std::int32_t>(window_x));
  std::int32_t row_offset = 0x1E;
  std::uint8_t row_count = 0;

  send_mouse_move();
  set_text_surface_color(fixed_text_layout_cursor().surface, 0x1FU);
  while (row_count < row_y.size() &&
         *reinterpret_cast<const std::uint16_t*>(text_cursor) != 0U) {
    if (row_count != 0U) retain_render_frame();
    const auto advanced = render_dialog_text(
        static_cast<std::uint32_t>(text_x),
        static_cast<std::int32_t>(window_y) + row_offset,
        text_cursor, 0);
    text_cursor += static_cast<std::size_t>(advanced);
    row_y[row_count] = static_cast<std::uint32_t>(
        static_cast<std::int32_t>(window_y - 0x31U) + row_offset);
    row_offset += 0x14;
    ++row_count;
    release_render_frame();
    set_timing_deadline_default_set_deadline(
        timing_deadline_object(), nullptr, 10U);
    wait_for_timing();
  }

  show_tracker_cursor(reinterpret_cast<void*>(0x00497FB0U));
  send_mouse_move();
  draw_text_panel_base(
      static_cast<std::int32_t>(text_x * 8), static_cast<std::int32_t>(row_y[0]),
      pixel_buffer(kTextCaptureOffset));
  for (std::uint32_t index = 0; index < row_count; ++index) {
    auto* const row_bitmap =
        pixel_buffer(index * kTextCaptureStride);
    capture_text_row(
        static_cast<std::int32_t>(text_x * 8),
        static_cast<std::int32_t>(row_y[index]), row_bitmap);
    transform_palette_bytes(row_bitmap, kPanelWidth, kRowHeight, 0U);
  }

  configure_selected_primary_surface(4U, 0x1FU, 0U);
  for (;;) {
    pump_window_message();
    auto tracker = cursor_tracker_snapshot();
    poll_scrollbar_cursor(tracker.bytes.data(), nullptr);
    const auto cursor_x = field_u32_default_x(tracker.bytes.data());
    const auto cursor_y = field_u32_default_y(tracker.bytes.data());
    set_cursor_tracker_state(tracker);

    retain_render_frame();
    draw_text_panel_base(
        static_cast<std::int32_t>(text_x * 8),
        static_cast<std::int32_t>(row_y[0]),
        pixel_buffer(kTextCaptureOffset));
    const auto selected = dialog_action_query_hit_test(
        cursor_x, cursor_y, text_x * 8U, row_y, row_count);
    if (selected != kNoSelection) {
      draw_text_row(
          static_cast<std::int32_t>(text_x * 8),
          static_cast<std::int32_t>(row_y[selected]),
          pixel_buffer(static_cast<std::uint32_t>(selected) * kTextCaptureStride));
    }
    release_render_frame();

    if (selected != kNoSelection && cursor_interaction_code() == 1U) {
      auto* const pressed = pixel_buffer(
          static_cast<std::uint32_t>(selected) * kTextCaptureStride);
      transform_palette_bytes(pressed, kPanelWidth, kRowHeight, 1U);
      draw_text_row(
          static_cast<std::int32_t>(text_x * 8),
          static_cast<std::int32_t>(row_y[selected]), pressed);
      set_timing_deadline_default_set_deadline(
          timing_deadline_object(), nullptr, 2U);
      wait_for_timing();
      show_tracker_cursor(reinterpret_cast<void*>(0x00497FB0U));
      draw_dialog_window_top_layer(
          reinterpret_cast<void*>(kDialogObject), nullptr);
      return static_cast<std::uint32_t>(selected);
    }
  }
}

}  // namespace caocao::native
