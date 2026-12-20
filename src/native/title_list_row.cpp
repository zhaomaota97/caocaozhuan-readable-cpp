#include <caocao/native/title_list_row.hpp>

#include <caocao/native/direct_sound.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/text_formatting.hpp>
#include <caocao/native/text_layout_cursor.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/window_scrollbar.hpp>

#include <array>
#include <bit>
#include <cstring>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kStringFormat48e7cc = 0x0048E7CCU;
constexpr char kStringFormatText[] = "%s";

const char* native_text(std::uint32_t address) noexcept {
  return reinterpret_cast<const char*>(
      static_cast<std::uintptr_t>(address));
}

void __cdecl set_surface_state(std::uint8_t value) noexcept {
  set_text_surface_state_40ed36(
      fixed_text_layout_cursor_492f38().surface, value);
}

void __cdecl set_color(std::uint8_t value) noexcept {
  set_text_surface_color_40ec84(
      fixed_text_layout_cursor_492f38().surface, value);
}

void __cdecl set_tail_color(std::uint8_t value) noexcept {
  set_text_surface_tail_color_40ecbc(
      fixed_text_layout_cursor_492f38().surface, value);
}

void __cdecl configure_surface(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  configure_selected_primary_surface_47d1f1(state, color, tail_color);
}

void __cdecl move_text(std::uint32_t x, std::uint32_t y) noexcept {
  move_text_to(fixed_text_layout_cursor_492f38(), x, y);
}

void __cdecl draw_formatted_text(
    const void* ignored, std::uint32_t, const char* text) noexcept {
  draw_formatted_text_40faa0(
      ignored, reinterpret_cast<const std::uint8_t*>(kStringFormatText), text);
}

std::uint32_t read_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::uint8_t read_u8(const void* object, std::size_t offset) noexcept {
  return static_cast<const std::uint8_t*>(object)[offset];
}

void* row_at(void* list, std::uint32_t index) noexcept {
  return static_cast<std::uint8_t*>(list) + 8U + index * 0x18U;
}

alignas(8) std::array<std::uint8_t, 0x40> tracker_storage_497fb0{};
alignas(8) std::array<std::uint8_t, 0x5000> overlay_storage_4af490{};

void __fastcall poll_title_tracker(void* tracker, void*) noexcept {
  poll_scrollbar_cursor_425bc2(tracker, nullptr);
}

std::uint32_t __fastcall title_tracker_interaction(void* tracker, void*) noexcept {
  return scrollbar_interaction_state_425c0d(tracker, nullptr);
}

std::uint8_t* __cdecl title_overlay() noexcept {
  return overlay_storage_4af490.data();
}

void __cdecl play_title_row_sound(
    std::int32_t sound, std::int32_t restart) noexcept {
  play_sound_reset_47467a(
      reinterpret_cast<DirectSoundState*>(fixed_global_sound_state_4b69b0()),
      sound, restart);
}

void __cdecl initialize_title_row(
    void* row, std::int32_t x, std::int32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t text, std::uint8_t action,
    std::uint8_t flags) noexcept {
  initialize_rectangle_42fab0(
      row, static_cast<std::uint32_t>(x), static_cast<std::uint32_t>(y),
      width, height, text, action, flags);
}

std::uint8_t __fastcall default_title_row_state(
    const void* row, void*) noexcept {
  return static_cast<std::uint8_t>(byte_nonzero_474330(row));
}

constexpr TitleListRowRenderDependencies kDefaultDependencies = {
    &string_length_47fc5a,
    &set_surface_state,
    &set_color,
    &set_tail_color,
    &select_surface_draw_base_47cae3,
    &retain_render_frame_41e5db,
    &configure_surface,
    &draw_surface_rectangle_47dbc3,
    &move_text,
    &draw_formatted_text,
    &release_render_frame_41e5f6,
};

constexpr TitleListRowSequenceDependencies kDefaultSequenceDependencies = {
    &retain_render_frame_41e5db,
    &initialize_title_row,
    &render_title_list_row_473c61,
    &release_render_frame_41e5f6,
};

constexpr TitleListRowInteractionDependencies
    kDefaultInteractionDependencies = {
        &process_title_row_interaction_473e33,
};

constexpr TitleListRowStateDependencies kDefaultStateDependencies = {
    &default_title_row_state,
};

constexpr TitleListRowPointerDependencies kDefaultPointerDependencies = {
    &poll_title_tracker,
    &title_tracker_interaction,
    &field_u32_425c26,
    &field_u32_425c37,
    &show_tracker_cursor_426066,
    &play_title_row_sound,
    &retain_render_frame_41e5db,
    &title_overlay,
    &capture_surface_bitmap_47e251,
    &configure_selected_primary_surface_47d1f1,
    &draw_surface_rectangle_47dbc3,
    &draw_surface_bitmap_47e09b,
    &wait_for_cursor_interaction_end_42c600,
    &start_global_timing_delay_42c4cb,
    &wait_for_timing_42c4e0,
    &render_title_list_row_473c61,
    &release_render_frame_41e5f6,
};

TitleListRowRenderDependencies dependencies = kDefaultDependencies;
TitleListRowSequenceDependencies sequence_dependencies =
    kDefaultSequenceDependencies;
TitleListRowInteractionDependencies interaction_dependencies =
    kDefaultInteractionDependencies;
TitleListRowStateDependencies state_dependencies = kDefaultStateDependencies;
TitleListRowPointerDependencies pointer_dependencies =
    kDefaultPointerDependencies;

std::int32_t signed_value(std::uint32_t value) noexcept {
  return std::bit_cast<std::int32_t>(value);
}

std::uint32_t add_u32(std::uint32_t first, std::uint32_t second) noexcept {
  return first + second;
}

}  // namespace

TitleListRowRenderDependencies&
title_list_row_render_dependencies() noexcept {
  return dependencies;
}

void reset_title_list_row_render_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

TitleListRowSequenceDependencies&
title_list_row_sequence_dependencies() noexcept {
  return sequence_dependencies;
}

void reset_title_list_row_sequence_dependencies() noexcept {
  sequence_dependencies = kDefaultSequenceDependencies;
}

TitleListRowInteractionDependencies&
title_list_row_interaction_dependencies() noexcept {
  return interaction_dependencies;
}

void reset_title_list_row_interaction_dependencies() noexcept {
  interaction_dependencies = kDefaultInteractionDependencies;
}

TitleListRowStateDependencies&
title_list_row_state_dependencies() noexcept {
  return state_dependencies;
}

void reset_title_list_row_state_dependencies() noexcept {
  state_dependencies = kDefaultStateDependencies;
}

TitleListRowPointerDependencies&
title_list_row_pointer_dependencies() noexcept {
  return pointer_dependencies;
}

void reset_title_list_row_pointer_dependencies() noexcept {
  pointer_dependencies = kDefaultPointerDependencies;
}

void __fastcall render_title_list_row_473c61(
    void* row_object, void*) noexcept {
  auto& row = *static_cast<TitleListRowRecord*>(row_object);
  auto& hooks = title_list_row_render_dependencies();
  const auto text_length = hooks.string_length_47fc5a(native_text(row.text));
  const auto flags = row.flags;

  hooks.set_surface_state_40ed36(4U);
  hooks.set_color_40ec84((flags & 0x40U) != 0U ? 0x55U : 0x3AU);
  hooks.set_tail_color_40ecbc(0U);
  hooks.select_surface_47cae3(0);
  hooks.retain_frame_41e5db();

  hooks.configure_surface_47d1f1(4U, 0x12U, 0U);
  hooks.draw_rectangle_47dbc3(
      signed_value(row.x), signed_value(row.y),
      signed_value(add_u32(row.x, row.width)),
      signed_value(add_u32(row.y, 0x13U)), 0);

  hooks.configure_surface_47d1f1(0U, 0x18U, 0U);
  hooks.draw_rectangle_47dbc3(
      signed_value(add_u32(row.x, 2U)),
      signed_value(add_u32(row.y, 2U)),
      signed_value(add_u32(row.x, row.width)),
      signed_value(add_u32(row.y, 0x13U)), 0);

  hooks.configure_surface_47d1f1(4U, 0x15U, 0U);
  hooks.draw_rectangle_47dbc3(
      signed_value(add_u32(row.x, 2U)),
      signed_value(add_u32(row.y, 2U)),
      signed_value(add_u32(add_u32(row.x, row.width), 0xFFFFFFFEU)),
      signed_value(add_u32(row.y, 0x11U)), 0);

  hooks.configure_surface_47d1f1(4U, 0x1FU, 0U);
  hooks.move_text_40ebd7(
      add_u32(row.x >> 3U, 1U), add_u32(row.y, 2U));

  if ((flags & 3U) < 2U && row.text != 0U) {
    const auto centered_x = add_u32(
        row.x >> 3U,
        (add_u32(row.width >> 3U, 0U) - text_length) >> 1U);
    hooks.move_text_40ebd7(centered_x, add_u32(row.y, 2U));
    hooks.draw_formatted_text_40faa0(
        nullptr, kStringFormat48e7cc, native_text(row.text));
  }

  hooks.release_frame_41e5f6();
}

void __fastcall draw_title_list_rows_4740e5(
    void* list, void*, std::int32_t x, std::int32_t y,
    std::uint32_t row_step, std::uint8_t fixed_origin) noexcept {
  auto& hooks = title_list_row_sequence_dependencies();
  const auto row_count = read_u8(list, 0);
  const auto top = read_u8(list, 1);
  const auto* strings = reinterpret_cast<const std::uint32_t*>(
      static_cast<std::uintptr_t>(read_u32(list, 4)));

  hooks.retain_frame_41e5db();
  for (std::uint8_t index = 0; index < row_count;
       index = static_cast<std::uint8_t>(index + 1U)) {
    const auto offset = fixed_origin == 0U
                            ? static_cast<std::uint32_t>(index) * row_step
                            : 0U;
    auto* row = row_at(list, index);
    const auto flags = static_cast<std::uint8_t>(
        read_u8(list, 0x128U + index) == 1U ? 0x40U : 0U);
    hooks.initialize_row_42fab0(
        row, x, signed_value(add_u32(static_cast<std::uint32_t>(y), offset)),
        static_cast<std::uint32_t>(top) + 2U, 0x14U, strings[index], index,
        flags);
    hooks.render_row_473c61(row, nullptr);
  }
  hooks.release_frame_41e5f6();
}

std::uint8_t __fastcall process_title_list_rows_4741df(
    void* list, void*) noexcept {
  auto& hooks = title_list_row_interaction_dependencies();
  std::uint8_t result = 0xFFU;
  const auto row_count = read_u8(list, 0);
  for (std::uint32_t index = 0; index < row_count && result == 0xFFU;
       ++index) {
    result = hooks.interact_row_473e33(row_at(list, index), nullptr);
  }
  return result;
}

std::uint32_t __fastcall title_list_has_row_state_474237(
    void* list, void*) noexcept {
  auto& hooks = title_list_row_state_dependencies();
  const auto row_count = read_u8(list, 0);
  for (std::uint32_t index = 0; index < row_count; ++index) {
    if (hooks.row_state_474330(row_at(list, index), nullptr) != 0U) {
      return 1U;
    }
  }
  return 0U;
}

std::uint8_t __fastcall process_title_row_interaction_473e33(
    void* row_object, void*) noexcept {
  auto& row = *static_cast<TitleListRowRecord*>(row_object);
  auto& hooks = title_list_row_pointer_dependencies();
  auto* const tracker = tracker_storage_497fb0.data();
  hooks.poll_cursor_425bc2(tracker, nullptr);
  auto pointer_x = hooks.cursor_x_425c26(tracker);
  auto pointer_y = hooks.cursor_y_425c37(tracker);
  std::uint8_t result = 0xFFU;
  row.state = 0;

  const auto inside = [&]() noexcept {
    const auto x = signed_value(pointer_x);
    const auto y = signed_value(pointer_y);
    return signed_value(row.x) <= x && signed_value(row.y) <= y &&
           x < signed_value(add_u32(row.x, row.width)) &&
           y < signed_value(add_u32(row.y, row.height));
  };

  if (hooks.interaction_code_425c0d(tracker, nullptr) == 1U &&
      (row.flags & 0x40U) == 0U &&
      ((row.flags & 0x80U) != 0U || inside())) {
    hooks.show_cursor_426066(tracker);
    hooks.play_sound_47467a(0, 1);
    hooks.retain_frame_41e5db();

    auto* bitmap = hooks.overlay_40e090();
    hooks.capture_rectangle_47e251(
        signed_value(add_u32(row.x, 8U)),
        signed_value(add_u32(row.y, 2U)), row.width - 0x10U, 0x10, bitmap);

    hooks.configure_surface_47d1f1(4U, 0x18U, 0U);
    hooks.draw_rectangle_47dbc3(
        signed_value(row.x), signed_value(row.y),
        signed_value(add_u32(row.x, row.width)),
        signed_value(add_u32(row.y, 0x13U)), 0);
    hooks.configure_surface_47d1f1(0U, 0x12U, 0U);
    hooks.draw_rectangle_47dbc3(
        signed_value(add_u32(row.x, 2U)),
        signed_value(add_u32(row.y, 2U)),
        signed_value(add_u32(row.x, row.width)),
        signed_value(add_u32(row.y, 0x13U)), 0);
    hooks.configure_surface_47d1f1(4U, 0x15U, 0U);
    hooks.draw_rectangle_47dbc3(
        signed_value(add_u32(row.x, 2U)),
        signed_value(add_u32(row.y, 2U)),
        signed_value(add_u32(add_u32(row.x, row.width), 0xFFFFFFFEU)),
        signed_value(add_u32(row.y, 0x11U)), 0);
    hooks.configure_surface_47d1f1(4U, 0x1FU, 0U);

    bitmap = hooks.overlay_40e090();
    hooks.draw_bitmap_47e09b(
        signed_value(add_u32(row.x, 8U)),
        signed_value(add_u32(row.y, 2U)), row.width - 0x10U, 0x10, bitmap);
    hooks.release_frame_41e5f6();

    hooks.wait_for_interaction_end_42c600();
    hooks.poll_cursor_425bc2(tracker, nullptr);
    pointer_x = hooks.cursor_x_425c26(tracker);
    pointer_y = hooks.cursor_y_425c37(tracker);
    hooks.start_delay_42c4cb(2);
    hooks.wait_for_delay_42c4e0();
    hooks.render_row_473c61(&row, nullptr);

    if (!inside()) {
      hooks.show_cursor_426066(tracker);
      row.state = 1;
    } else {
      result = row.action;
    }
  }

  return result;
}

}  // namespace caocao::native
