#include <caocao/native/positioned_sequence_text.hpp>

#include <caocao/native/dialog_text.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/memory_copy.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/text_layout_cursor.hpp>
#include <caocao/native/text_scanning.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kTextReceiver = 0x004B2B98U;
constexpr std::uintptr_t kImageContainer = 0x004AE4C8U;
constexpr std::uintptr_t kTimingState = 0x004B1B18U;
constexpr std::uintptr_t kTextLayout = 0x00492F38U;
constexpr std::uintptr_t kActionState = 0x004B0770U;
constexpr std::uintptr_t kCursorTracker = 0x00497FB0U;

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void store_u32(void* object, std::size_t offset,
               std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

std::uint32_t __fastcall default_read_selector(
    void* command_stream, void* unused_edx,
    std::uint32_t selector) noexcept {
  return select_packed_value(
      command_stream, unused_edx, selector);
}

std::uint8_t* default_copy_text(
    std::uint8_t* output, const std::uint8_t* source) noexcept {
  return copy_text_until_line_marker(nullptr, output, source);
}

void __fastcall default_draw_text(
    void* receiver, void*, const std::uint16_t* text,
    std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  draw_positioned_sequence_text(receiver, nullptr, text,
                                static_cast<std::int32_t>(first),
                                static_cast<std::int32_t>(second),
                                static_cast<std::int32_t>(third));
}

void default_configure_surface(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  configure_selected_primary_surface(state, color, tail_color);
}

std::uint32_t __fastcall default_lookup(
    void* container, void*, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  return container_extent_pointer(container, offset, first_index, count);
}

void default_draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  draw_surface_bitmap(x, y, width, height, bitmap);
}

void default_capture_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept {
  capture_surface_bitmap(x, y, width, height, bitmap);
}

void default_copy_bytes(
    const void* source, void* destination, std::uint32_t size) noexcept {
  copy_bytes(source, destination, size);
}

void default_tint(
    std::uint8_t* pixels, int width, int height,
    std::uint8_t shade) noexcept {
  tint_session_image(pixels, width, height, shade);
}

void __fastcall default_set_deadline(
    void* timing, void*, std::uint32_t amount) noexcept {
  set_timing_deadline_default_set_deadline(timing, nullptr, amount);
}

void default_wait() noexcept { wait_for_timing(); }

void __fastcall default_show_cursor(void* cursor, void*) noexcept {
  show_tracker_cursor(cursor);
}

void __fastcall default_set_text_state(
    void* layout, void*, std::uint32_t value) noexcept {
  set_text_surface_state(static_cast<TextLayoutCursor*>(layout)->surface,
                         static_cast<std::uint8_t>(value));
}

void __fastcall default_set_shadow_enabled(
    void* layout, void*, std::uint32_t value) noexcept {
  set_text_shadow_enabled(*static_cast<TextLayoutCursor*>(layout), value);
}

void __fastcall default_set_text_color(
    void* layout, void*, std::uint32_t value) noexcept {
  set_text_surface_color(static_cast<TextLayoutCursor*>(layout)->surface,
                         static_cast<std::uint8_t>(value));
}

void __fastcall default_set_text_tail_color(
    void* layout, void*, std::uint32_t value) noexcept {
  set_text_surface_tail_color(static_cast<TextLayoutCursor*>(layout)->surface,
                              static_cast<std::uint8_t>(value));
}

std::uint16_t __fastcall default_read_unit_word(
    const void* state, void*) noexcept {
  return field_u16_compare_session_mode0(state);
}

std::uint8_t __fastcall default_read_action_mode(
    const void* state, void*) noexcept {
  return field_u8_default_action_mode(state);
}

std::int32_t default_render_text(
    std::uint32_t x, std::int32_t y, const std::uint8_t* text,
    std::int32_t interactive) noexcept {
  return render_dialog_text(x, y, text, interactive);
}

void default_run_cursor_hold(std::int32_t iterations) noexcept {
  run_cursor_hold_iterations(iterations);
}

void default_begin_hover_wait() noexcept { begin_hover_toggle_wait(); }

constexpr PositionedSequenceTextDrawDependencies
    kDefaultDrawDependencies = {
        &default_configure_surface,
        &default_lookup,
        &default_draw_bitmap,
        &default_capture_bitmap,
        &default_copy_bytes,
        &default_tint,
        &default_set_deadline,
        &default_wait,
        &default_show_cursor,
        &default_set_text_state,
        &default_set_shadow_enabled,
        &default_set_text_color,
        &default_set_text_tail_color,
        &default_read_unit_word,
        &default_read_action_mode,
        &default_render_text,
        &default_run_cursor_hold,
        &default_begin_hover_wait,
    };

constexpr PositionedSequenceTextDependencies kDefaultDependencies = {
    &default_read_selector,
    &default_copy_text,
    &default_draw_text,
};

PositionedSequenceTextDependencies dependencies = kDefaultDependencies;

PositionedSequenceTextDrawDependencies draw_dependencies =
    kDefaultDrawDependencies;

}  // namespace

PositionedSequenceTextDependencies&
positioned_sequence_text_dependencies() noexcept {
  return dependencies;
}

void reset_positioned_sequence_text_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

PositionedSequenceTextDrawDependencies&
positioned_sequence_text_draw_dependencies() noexcept {
  return draw_dependencies;
}

void reset_positioned_sequence_text_draw_dependencies() noexcept {
  draw_dependencies = kDefaultDrawDependencies;
}

void __fastcall draw_positioned_sequence_text(
    void* receiver, void*, const std::uint16_t* text,
    std::int32_t first, std::int32_t second,
    std::int32_t third) noexcept {
  auto& hooks = positioned_sequence_text_draw_dependencies();
  auto* const container =
      reinterpret_cast<void*>(kImageContainer);
  auto* const timing = reinterpret_cast<void*>(kTimingState);
  auto* const layout = reinterpret_cast<void*>(kTextLayout);
  auto* const action_state = reinterpret_cast<void*>(kActionState);
  auto* const tracker = reinterpret_cast<void*>(kCursorTracker);

  if (load_u32(receiver, 0x68U) != 0U) {
    hooks.configure_surface(4U, 0x1fU, 0U);
    std::uint8_t* const destination = reinterpret_cast<std::uint8_t*>(
        static_cast<std::uintptr_t>(hooks.lookup(container, nullptr, 0U,
                                                 0U, 4U)));
    hooks.capture_bitmap(0, 0x168, 0x280U, 0x50, destination);
    for (std::uint32_t index = 0; index < 5U; ++index) {
      auto* const scratch_buffer = reinterpret_cast<std::uint8_t*>(
          static_cast<std::uintptr_t>(
              hooks.lookup(container, nullptr, 0x20800U, 0U, 4U)));
      auto* const captured_buffer = reinterpret_cast<std::uint8_t*>(
          static_cast<std::uintptr_t>(
              hooks.lookup(container, nullptr, 0U, 0U, 4U)));
      hooks.copy_bytes(captured_buffer, scratch_buffer, 0xc800U);
      auto* const pixels = const_cast<std::uint8_t*>(
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(
                  hooks.lookup(container, nullptr, 0x20800U, 0U, 4U))));
      hooks.tint(pixels, 0x280, 0x50, static_cast<std::uint8_t>(index));
      auto* const rendered_pixels = reinterpret_cast<const std::uint8_t*>(
          static_cast<std::uintptr_t>(
              hooks.lookup(container, nullptr, 0x20800U, 0U, 4U)));
      hooks.draw_bitmap(0, 0x168, 0x280U, 0x50, rendered_pixels);
      hooks.set_deadline(timing, nullptr, 2U);
      hooks.wait();
    }
    auto* const final_destination = reinterpret_cast<std::uint8_t*>(
        static_cast<std::uintptr_t>(hooks.lookup(container, nullptr, 0U,
                                                 0U, 4U)));
    hooks.capture_bitmap(0, 0x168, 0x280U, 0x50, final_destination);
    store_u32(receiver, 0x68U, 0U);
  }

  if (second != 0) {
    store_u32(receiver, 0x60U, 8U);
    store_u32(receiver, 0x64U, load_u32(receiver, 0x64U) + 0x18U);
  }
  if (first == 0 ||
      (second != 0 && load_u32(receiver, 0x64U) > 0x1b7U)) {
    store_u32(receiver, 0x60U, 8U);
    store_u32(receiver, 0x64U, 0x170U);
    auto* const destination = reinterpret_cast<std::uint8_t*>(
        static_cast<std::uintptr_t>(hooks.lookup(container, nullptr, 0U,
                                                 0U, 4U)));
    hooks.draw_bitmap(0, 0x168, 0x280U, 0x50, destination);
  }

  hooks.set_text_state(layout, nullptr, 4U);
  hooks.set_shadow_enabled(layout, nullptr, 0U);
  hooks.set_text_color(layout, nullptr, 0x12U);
  hooks.set_text_tail_color(layout, nullptr, 0U);

  auto* cursor = reinterpret_cast<const std::uint8_t*>(text);
  while (*cursor != 0U) {
    const auto consumed = hooks.render_text(
        load_u32(receiver, 0x60U),
        static_cast<std::int32_t>(load_u32(receiver, 0x64U)),
        cursor, 1);
    cursor += static_cast<std::ptrdiff_t>(consumed);
    store_u32(receiver, 0x60U,
              load_u32(receiver, 0x60U) +
                  static_cast<std::uint32_t>(consumed));
    if (*cursor != 0U) {
      store_u32(receiver, 0x60U, 8U);
      store_u32(receiver, 0x64U, load_u32(receiver, 0x64U) + 0x18U);
    }
  }

  hooks.show_cursor(tracker, nullptr);
  if (third != 0) {
    const auto word = hooks.read_unit_word(action_state, nullptr);
    if ((word & 0x0800U) == 0U) {
      switch (hooks.read_action_mode(action_state, nullptr)) {
        case 0U:
          hooks.run_cursor_hold(5);
          break;
        case 1U:
          hooks.run_cursor_hold(10);
          break;
        default:
          hooks.run_cursor_hold(20);
          break;
      }
    } else {
      hooks.begin_hover_wait();
    }
  }
  hooks.show_cursor(tracker, nullptr);
}

std::uint32_t __cdecl dispatch_positioned_sequence_text(
    void* command_stream) noexcept {
  auto& hooks = positioned_sequence_text_dependencies();
  const auto source = hooks.read_selector(command_stream, nullptr, 5U);
  if (source == 0x80000000U) return 5U;

  const auto first = hooks.read_selector(command_stream, nullptr, 0x26U);
  if (static_cast<std::uint16_t>(first) == 0x8000U) return 5U;

  const auto second = hooks.read_selector(command_stream, nullptr, 0x26U);
  if (static_cast<std::uint16_t>(second) == 0x8000U) return 5U;

  const auto third = hooks.read_selector(command_stream, nullptr, 0x26U);
  if (static_cast<std::uint16_t>(third) == 0x8000U) return 5U;

  const auto normalize = [](std::uint32_t value) {
    const auto word = static_cast<std::uint16_t>(value);
    return word == 0xFFFFU ? 0U : static_cast<std::uint32_t>(word);
  };

  std::array<std::uint8_t, 0x404> text{};
  hooks.copy_text(
      text.data(), reinterpret_cast<const std::uint8_t*>(
          static_cast<std::uintptr_t>(source)));
  hooks.draw_text(
      reinterpret_cast<void*>(kTextReceiver), nullptr,
      reinterpret_cast<const std::uint16_t*>(text.data()),
      normalize(first), normalize(second), normalize(third));
  return 1U;
}

}  // namespace caocao::native
