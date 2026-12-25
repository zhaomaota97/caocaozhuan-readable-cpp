#include <caocao/native/dialog_display.hpp>

#include <caocao/native/action_search.hpp>
#include <caocao/native/dialog_support.hpp>
#include <caocao/native/dialog_text.hpp>
#include <caocao/native/dialog_window.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/memory_copy.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/startup_frame_render.hpp>
#include <caocao/native/status_records.hpp>
#include <caocao/native/text_formatting.hpp>
#include <caocao/native/text_layout_cursor.hpp>
#include <caocao/native/window_state.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <bit>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kCamera = 0x004B4250U;
constexpr std::uintptr_t kActionIdentityTable = 0x004A1B68U;
constexpr std::uintptr_t kUnitRecordTable = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uintptr_t kActionRecord = 0x004B0770U;
constexpr std::uintptr_t kCursorTracker = 0x00497FB0U;
constexpr std::uintptr_t kDialogWindow = 0x004B6930U;
constexpr std::uintptr_t kTextCursor = 0x00492F38U;
constexpr std::uintptr_t kFixedState = 0x00496F38U;
constexpr std::uintptr_t kDialogFormatNormal = 0x0048C82CU;
constexpr std::uintptr_t kDialogFormatMap = 0x0048C828U;
constexpr std::uintptr_t kResourceContainer = 0x004AEB50U;
constexpr std::uintptr_t kPreviousSpecialRecord = 0x004B1B20U;
constexpr std::uintptr_t kSpecialFlip = 0x0048C818U;
constexpr std::uintptr_t kPreviousRecord = 0x004B1B24U;
constexpr std::uintptr_t kRecordFlip = 0x0048C81CU;

const std::uint8_t* __cdecl default_lookup_record(
    std::uint32_t action_index) noexcept {
  return reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(record_table_entry(action_index)));
}

std::uint32_t __fastcall default_camera_width(
    const void* object, void*) noexcept {
  return field_u32_default_width(object);
}

std::uint32_t __fastcall default_camera_height(
    const void* object, void*) noexcept {
  return field_u32_default_height(object);
}

std::uint32_t __fastcall default_camera_origin_x(
    const void* object, void*) noexcept {
  return field_u32_default_camera_x_slot_2(object);
}

std::uint32_t __fastcall default_camera_origin_y(
    const void* object, void*) noexcept {
  return field_u32_default_camera_y_slot_2(object);
}

std::uint32_t __fastcall default_viewport_x(
    const void* object, void*) noexcept {
  return field_u32_default_camera_x_slot_1(object);
}

std::uint32_t __fastcall default_viewport_y(
    const void* object, void*) noexcept {
  return field_u32_default_camera_y_slot_1(object);
}

std::uint8_t __fastcall default_unit_index(
    const std::uint16_t* identifier, void*) noexcept {
  return find_unit_index_by_action_identity(identifier, nullptr);
}

std::uint8_t __fastcall default_record_state(
    const void* record, void*) noexcept {
  return configuration_byte_0c(static_cast<const std::uint8_t*>(record));
}

const std::uint8_t* __fastcall default_record_coordinates(
    const void* record, void*) noexcept {
  return reinterpret_cast<const std::uint8_t*>(
      pointer_offset_default_coordinates(record));
}

const std::uint32_t* __cdecl default_status_coordinates(
    const void* identifier) noexcept {
  return static_cast<const std::uint32_t*>(
      status_record_coordinates_default_status_coordinates(identifier));
}

std::uint32_t __cdecl default_status_class(
    const void* identifier) noexcept {
  return classify_status_record(identifier);
}

bool __cdecl default_global_mode_is_three() noexcept {
  return configuration_byte_is_three();
}

bool __fastcall default_fixed_state_is_zero(
    const void*, void*) noexcept {
  std::uint32_t value = 0U;
  const auto state = fixed_zero_state();
  std::memcpy(&value, state.data(), sizeof(value));
  return value == 0U;
}

std::uint8_t __fastcall default_action_mode(
    const void* object, void*) noexcept {
  return field_u8_default_action_mode(object);
}

std::uint16_t __cdecl default_action_flags(const void* object) noexcept {
  return field_u16_compare_session_mode0(object);
}

void __cdecl default_retain_frame() noexcept {
  retain_render_frame();
}

void __cdecl default_release_frame() noexcept {
  release_render_frame();
}

void __cdecl default_set_text_state(std::uint32_t value) noexcept {
  set_text_surface_state(
      fixed_text_layout_cursor().surface,
      static_cast<std::uint8_t>(value));
}

void __cdecl default_set_text_tail(std::uint32_t value) noexcept {
  set_text_surface_tail_color(
      fixed_text_layout_cursor().surface,
      static_cast<std::uint8_t>(value));
}

void __cdecl default_set_text_color(std::uint32_t value) noexcept {
  set_text_surface_color(
      fixed_text_layout_cursor().surface,
      static_cast<std::uint8_t>(value));
}

void __cdecl default_move_text(std::uint32_t x, std::int32_t y) noexcept {
  move_text_to(fixed_text_layout_cursor(), x,
               static_cast<std::uint32_t>(y));
}

void __fastcall default_draw_dialog(
    void* object, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height,
    std::uint32_t style) noexcept {
  draw_dialog_window(
      object, nullptr, x, y, width, height, style);
}

void __fastcall default_draw_background(
    void* object, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height, std::uint32_t style,
    std::uint32_t mode) noexcept {
  draw_dialog_window_background(
      object, nullptr, x, y, width, height, style, mode);
}

void __fastcall default_draw_top_layer(void* object, void*) noexcept {
  draw_dialog_window_top_layer(object, nullptr);
}

void __cdecl default_fill_rectangle(
    std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t mode,
    std::uint32_t color) noexcept {
  fill_dialog_rectangle(
      x, y, width, height, mode, color);
}

void __cdecl default_configure_surface(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  configure_selected_primary_surface(state, color, tail_color);
}

const std::uint8_t* __fastcall default_lookup_container(
    void* container, void*, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  return reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(container_extent_pointer(
          container, offset, first_index, count)));
}

void __cdecl default_copy_bytes(
    const void* source, void* destination,
    std::uint32_t count) noexcept {
  copy_bytes(source, destination, count);
}

void __cdecl default_reverse_vertical(
    std::uint8_t* pixels, std::uint32_t width,
    std::uint32_t height) noexcept {
  reverse_rows_default_reverse_vertical(pixels, width, height);
}

void __cdecl default_reverse_rows(
    std::uint16_t width, std::int32_t rows, std::uintptr_t source,
    std::uintptr_t destination) noexcept {
  reverse_dialog_rows(width, rows, source, destination);
}

void __cdecl default_blit(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* pixels) noexcept {
  draw_surface_bitmap(x, y, width, height, pixels);
}

void __cdecl default_capture(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* pixels) noexcept {
  capture_surface_bitmap(x, y, width, height, pixels);
}

std::int32_t __fastcall default_record_width(
    const void* record, void*) noexcept {
  return dialog_record_width(record, nullptr);
}

void __cdecl default_cached_name(
    std::int32_t x, std::int32_t y, std::uint32_t index) noexcept {
  draw_cached_startup_image(x, y, index);
}

std::uint8_t* __fastcall default_nondigit_name(
    void* record, void*) noexcept {
  return copy_nondigits(record);
}

void __cdecl default_draw_formatted(
    const void* ignored, const void* format,
    const std::uint8_t* value) noexcept {
  draw_formatted_text(
      ignored, reinterpret_cast<const std::uint8_t*>(format), value);
}

std::int32_t __cdecl default_render_text(
    std::uint32_t x, std::int32_t y, const std::uint8_t* text,
    std::int32_t interactive) noexcept {
  return render_dialog_text(x, y, text, interactive);
}

void __fastcall default_pump_tracker(void* object, void*) noexcept {
  show_tracker_cursor(object);
}

void __cdecl default_delay(std::int32_t amount) noexcept {
  run_cursor_hold_iterations(amount);
}

void __cdecl default_hover_wait() noexcept {
  begin_hover_toggle_wait();
}

std::intptr_t __stdcall default_send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return get_send_message_entry()(window, message, wparam, lparam);
}

constexpr DialogDisplayDependencies kDefaultDependencies = {
    &default_lookup_record,
    &default_camera_width,
    &default_camera_height,
    &default_camera_origin_x,
    &default_camera_origin_y,
    &default_viewport_x,
    &default_viewport_y,
    &default_unit_index,
    &default_record_state,
    &default_record_coordinates,
    &default_status_coordinates,
    &default_status_class,
    &default_global_mode_is_three,
    &default_fixed_state_is_zero,
    &default_action_mode,
    &default_action_flags,
    &drain_renderer_messages_before_delay,
    &default_retain_frame,
    &default_release_frame,
    &default_set_text_state,
    &default_set_text_tail,
    &default_set_text_color,
    &default_move_text,
    &default_draw_dialog,
    &default_draw_background,
    &default_draw_top_layer,
    &default_fill_rectangle,
    &default_configure_surface,
    &default_lookup_container,
    &default_copy_bytes,
    &default_reverse_vertical,
    &default_reverse_rows,
    &default_blit,
    &default_capture,
    &default_record_width,
    &default_cached_name,
    &default_nondigit_name,
    &default_draw_formatted,
    &default_render_text,
    &default_pump_tracker,
    &default_delay,
    &default_hover_wait,
    &default_send_message,
};

DialogDisplayDependencies dependencies = kDefaultDependencies;
DialogDisplayGlobalState global_state_storage{};

template <typename Value>
Value& mapped_state(std::uintptr_t address, Value& fallback) noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<Value*>(address);
  }
  return fallback;
}

std::uintptr_t& previous_special_record_storage() noexcept {
  return mapped_state(kPreviousSpecialRecord,
                      global_state_storage.previous_special_record);
}

std::uint32_t& special_flip_storage() noexcept {
  return mapped_state(kSpecialFlip, global_state_storage.special_flip);
}

std::uintptr_t& previous_record_storage() noexcept {
  return mapped_state(kPreviousRecord, global_state_storage.previous_record);
}

std::uint32_t& record_flip_storage() noexcept {
  return mapped_state(kRecordFlip, global_state_storage.record_flip);
}

std::int32_t signed_value(std::uint32_t value) noexcept {
  return std::bit_cast<std::int32_t>(value);
}

std::uint32_t toggle_value(std::uint32_t value) noexcept {
  return value == 0U ? 1U : 0U;
}

std::int32_t floor_divide_by_eight(std::int32_t value) noexcept {
  return static_cast<std::int32_t>(
      (static_cast<std::uint32_t>(value) +
       ((static_cast<std::uint32_t>(value) >> 31U) & 7U)) >> 3U);
}

void run_text_mode(std::uint8_t mode) noexcept {
  auto& hooks = dependencies;
  if (mode == 0U) hooks.delay(15);
  else if (mode == 1U) hooks.delay(10);
  else if (mode == 2U) hooks.delay(20);
  else hooks.hover_wait();
}

void send_dialog_paint_message() noexcept {
  (void)dependencies.send_message(
      reinterpret_cast<void*>(game_window_handle()), 0x0202U,
      0U, 0);
}

void copy_or_transform_dialog_icon(
    std::uint32_t orientation, std::uint8_t* buffer) noexcept {
  auto& hooks = dependencies;
  auto* const container = reinterpret_cast<void*>(kResourceContainer);
  if (orientation == 0U) {
    const auto* source = hooks.lookup_container_render_map_region(
        container, nullptr, 0x197C0U, 0U, 4U);
    hooks.copy_bytes(source, buffer, 0x100U);
    hooks.reverse_vertical(buffer, 0x10U, 0x10U);
  } else if (orientation == 1U) {
    const auto* source = hooks.lookup_container_render_map_region(
        container, nullptr, 0x196C0U, 0U, 4U);
    hooks.reverse_rows_render_unit_image(
        0x10U, 0x10, reinterpret_cast<std::uintptr_t>(source),
        reinterpret_cast<std::uintptr_t>(buffer));
  } else {
    const auto offset = orientation == 2U ? 0x197C0U : 0x196C0U;
    const auto* source = hooks.lookup_container_render_map_region(
        container, nullptr, offset, 0U, 4U);
    hooks.copy_bytes(source, buffer, 0x100U);
  }
}

std::uint32_t display_standard_dialog_text(
    const std::uint8_t* text, std::uint32_t action_index,
    std::uint32_t flags) noexcept {
  auto& hooks = dependencies;
  const bool action_dialog = action_index < 0x200U;
  const auto height = hooks.camera_height(
      reinterpret_cast<void*>(kCamera), nullptr);
  const auto width = hooks.camera_width(
      reinterpret_cast<void*>(kCamera), nullptr);
  const auto* const action_record = action_dialog
      ? hooks.lookup_record(action_index) : nullptr;

  auto& record_flip = record_flip_storage();
  auto& previous_record = previous_record_storage();
  if (previous_record !=
      reinterpret_cast<std::uintptr_t>(action_record)) {
    record_flip = toggle_value(record_flip);
    previous_record = reinterpret_cast<std::uintptr_t>(action_record);
  }
  if (action_index == 0U) record_flip = 1U;

  std::int32_t window_x = 0;
  std::int32_t window_y = 0;
  std::int32_t portrait_x = 0;
  std::int32_t portrait_height = 0;
  std::int32_t restore_portrait_x = 0;
  bool restore_portrait = false;

  if (!action_dialog) {
    window_x = static_cast<std::int32_t>((width >> 1U) - 0xA0U);
    window_y = static_cast<std::int32_t>(
        ((height - 0x5AU) >> 1U) - 0x10U);
  } else {
    window_x = record_flip != 0U
        ? 0x10 : static_cast<std::int32_t>(width - 0x1C0U);
    const auto* const metadata = hooks.status_coordinates(action_record);
    if (metadata != nullptr) {
      const auto* const height_metadata =
          hooks.status_coordinates(action_record);
      portrait_height = signed_value(height_metadata[1]);
      const auto* const x_metadata =
          hooks.status_coordinates(action_record);
      portrait_x = signed_value(x_metadata[0]);
    }
    if (signed_value((width - 0x28U) >> 1U) < portrait_height) {
      window_y = 0x38;
    } else if (!hooks.fixed_state_is_zero(
                   reinterpret_cast<const void *>(kFixedState), nullptr)) {
      window_y = static_cast<std::int32_t>(height - 0xA2U);
    } else {
      window_y = static_cast<std::int32_t>(height - 0x70U);
    }
  }

  (void)((flags & 0xC0U) >> 6U);
  hooks.drain_messages();
  hooks.retain_frame();
  hooks.set_text_state(4U);
  hooks.set_text_tail(0U);

  if (!action_dialog) {
    hooks.draw_dialog(
        reinterpret_cast<void*>(kDialogWindow), nullptr,
        static_cast<std::uint32_t>(window_x),
        static_cast<std::uint32_t>(window_y), 0x150U, 0x90U, 0U);
  } else {
    const auto portrait_index = hooks.status_class(action_record);
    if (portrait_index != 0xFFU) {
      hooks.configure_surface_render_title_list_row(4U, 0x1FU, 0U);
      const auto draw_x = portrait_x +
          (portrait_index == 3U ? -0x10 : 0x28);
      restore_portrait_x = draw_x;
      const auto draw_y = portrait_height - 0x10;
      hooks.capture_dialog_display_dependencies(
          draw_x, draw_y, 0x18U, 0x18,
          reinterpret_cast<std::uint8_t *>(kTextCursor));
      const auto* const sheet = hooks.lookup_container_render_map_region(
          reinterpret_cast<void*>(kResourceContainer), nullptr,
          0x840U, 0U, 4U);
      hooks.blit(
          draw_x, draw_y, 0x18U, 0x18,
          sheet + (portrait_index != 1U ? 0x240U : 0U));
      restore_portrait = true;
    }
    hooks.draw_dialog(
        reinterpret_cast<void*>(kDialogWindow), nullptr,
        static_cast<std::uint32_t>(window_x),
        static_cast<std::uint32_t>(window_y), 0x1B0U, 0x60U, 0U);
    hooks.configure_surface_render_title_list_row(4U, 0x1FU, 0U);
    hooks.cached_name(
        window_x + static_cast<std::int32_t>(
            (0U - record_flip) & 0xFFFFFEA0U) +
            0x168,
        window_y + 8,
        static_cast<std::uint32_t>(hooks.record_width(
            action_record, nullptr)));
    hooks.set_text_color(0x3AU);
    const auto text_x = window_x +
        static_cast<std::int32_t>(
            (-static_cast<std::int32_t>(record_flip)) & 0x50) +
        0x10;
    hooks.move_text(
        static_cast<std::uint32_t>(floor_divide_by_eight(text_x)),
        window_y + 6);
    hooks.draw_formatted_text(
        reinterpret_cast<const void *>(kTextCursor),
        reinterpret_cast<const void *>(kDialogFormatNormal),
        hooks.nondigit_name(
            const_cast<std::uint8_t *>(action_record), nullptr));
    hooks.fill_rectangle(
        window_x + static_cast<std::int32_t>(
            (-static_cast<std::int32_t>(record_flip)) & 0x50) +
            0x20,
        window_y + 0x1A, 0x120, 0x40, 0, 0x12U);
    hooks.configure_surface_render_title_list_row(4U, 0x1FU, 0U);
    const auto* const corner = hooks.lookup_container_render_map_region(
        reinterpret_cast<void*>(kResourceContainer), nullptr,
        ((0U - static_cast<std::uint32_t>(record_flip)) &
         0xFFFFFF00U) +
            0x199C0U,
        0U, 4U);
    hooks.blit(
        window_x + static_cast<std::int32_t>(
            (-static_cast<std::int32_t>(record_flip)) &
            0xFFFFFF00) + 0x150,
        window_y + 0x3C, 0x10U, 0x10, corner);
    const auto* const left = hooks.lookup_container_render_map_region(
        reinterpret_cast<void*>(kResourceContainer), nullptr,
        0x19AC0U, 0U, 4U);
    hooks.blit(
        window_x + static_cast<std::int32_t>(
            (-static_cast<std::int32_t>(record_flip)) & 0x50) +
            0x10,
        window_y + 0x1A, 0x10U, 0x40, left);
    const auto* const right = hooks.lookup_container_render_map_region(
        reinterpret_cast<void*>(kResourceContainer), nullptr,
        0x19EC0U, 0U, 4U);
    hooks.blit(
        window_x + static_cast<std::int32_t>(
            (-static_cast<std::int32_t>(record_flip)) & 0x50) +
            0x140,
        window_y + 0x1A, 0x10U, 0x40, right);
  }

  hooks.release_frame();

  const auto* cursor = text;
  bool first_group = true;
  auto mode = hooks.action_mode(
      reinterpret_cast<void*>(kActionRecord), nullptr);
  const auto interactive = mode != 0U;
  if ((hooks.action_flags(global_state()) & 0x800U) != 0U) {
    mode = 3U;
  }

  while (*cursor != 0U) {
    auto line_y = action_dialog ? 0x1E : 0x14;
    if (!first_group) {
      hooks.retain_frame();
      if (!action_dialog) {
        hooks.draw_background(
            reinterpret_cast<void*>(kDialogWindow), nullptr,
            static_cast<std::uint32_t>(window_x),
            static_cast<std::uint32_t>(window_y),
            0x150U, 0x90U, 0U, 0U);
      } else {
        hooks.fill_rectangle(
            window_x + static_cast<std::int32_t>(
              (-static_cast<std::int32_t>(record_flip)) & 0x50) +
                0x20,
            window_y + 0x1A, 0x120, 0x40, 0, 0x12U);
      }
      hooks.release_frame();
    }
    send_dialog_paint_message();
    hooks.set_text_color(action_dialog ? 0x1FU : 0xACU);
    std::uint8_t line = 0U;
    const auto line_limit = static_cast<std::uint8_t>(
        4U - static_cast<std::uint32_t>(action_dialog));
    while (*cursor != 0U && line < line_limit) {
      const auto text_x = action_dialog
          ? window_x + static_cast<std::int32_t>(
                (-static_cast<std::int32_t>(record_flip)) &
                0x50) + 0x20
          : window_x + 0x18;
      const auto consumed = hooks.render_text_dialog_display_dependencies(
          static_cast<std::uint32_t>(floor_divide_by_eight(text_x)),
          window_y + line_y, cursor, interactive ? 1 : 0);
      cursor += consumed;
      line_y += action_dialog ? 0x14 : 0x1E;
      ++line;
    }
    hooks.pump_tracker(
        reinterpret_cast<void*>(kCursorTracker), nullptr);
    send_dialog_paint_message();
    run_text_mode(mode);
    first_group = false;
  }

  hooks.pump_tracker(
      reinterpret_cast<void*>(kCursorTracker), nullptr);
  hooks.draw_top_layer(
      reinterpret_cast<void*>(kDialogWindow), nullptr);
  if (restore_portrait) {
    hooks.blit(
        restore_portrait_x,
        portrait_height - 0x10, 0x18U, 0x18,
        reinterpret_cast<const std::uint8_t *>(kTextCursor));
  }
  return 1U;
}

std::uint32_t display_positioned_dialog_text(
    const std::uint8_t* text, std::uint32_t action_index,
    std::uint32_t flags) noexcept {
  auto& hooks = dependencies;
  const auto* const action_record = action_index < 0x200U
      ? hooks.lookup_record(action_index) : nullptr;
  const auto width = hooks.camera_width(
      reinterpret_cast<void*>(kCamera), nullptr);
  const auto height = hooks.camera_height(
      reinterpret_cast<void*>(kCamera), nullptr);
  const auto width_cells = static_cast<std::uint8_t>(
      signed_value(width) / 0x30);
  const auto height_cells = static_cast<std::uint8_t>(
      signed_value(height) / 0x30);
  const auto half_width = static_cast<std::uint8_t>(width_cells / 2U);
  const auto half_height = static_cast<std::uint8_t>(height_cells / 2U);
  const auto base_x = static_cast<std::int32_t>(half_width) * 0x30;
  const auto base_y = static_cast<std::int32_t>(half_height) * 0x30;

  std::int32_t window_x = base_x - 0xD8;
  std::int32_t window_y = base_y - 0x30;
  std::int32_t image_x = 0;
  std::int32_t image_y = 0;
  std::uint32_t orientation = 0U;
  bool positioned = false;

  const auto* const identity = reinterpret_cast<const std::uint16_t *>(
      kActionIdentityTable + static_cast<std::uintptr_t>(action_index) * 0x48U);
  const auto unit_index = hooks.unit_index(identity, nullptr);
  const auto* const unit_record = unit_index == 0xFFU ? nullptr
      : reinterpret_cast<const std::uint8_t *>(
          kUnitRecordTable + static_cast<std::uintptr_t>(unit_index) *
              kUnitRecordStride);
  if (unit_index != 0xFFU && unit_record != nullptr &&
      hooks.record_state_battle_phase_process_dependencies(unit_record, nullptr) == 2U) {
    positioned = true;
    std::uint16_t packed = 0U;
    std::memcpy(&packed, hooks.record_coordinates(
        unit_record, nullptr), sizeof(packed));
    const auto coordinate_x = static_cast<std::uint8_t>(packed);
    const auto coordinate_y = static_cast<std::uint8_t>(packed >> 8U);
    const auto camera_x = static_cast<std::uint8_t>(signed_value(
        hooks.camera_origin_x(
            reinterpret_cast<void*>(kCamera), nullptr)) / 0x30);
    const auto camera_y = static_cast<std::uint8_t>(signed_value(
        hooks.camera_origin_y(
            reinterpret_cast<void*>(kCamera), nullptr)) / 0x30);
    const auto relative_x = static_cast<std::uint8_t>(
        coordinate_x - camera_x);
    const auto relative_y = static_cast<std::uint8_t>(
        coordinate_y - camera_y);

    if (relative_x < 2U ||
        static_cast<std::int32_t>(width_cells) - 2 <=
            static_cast<std::int32_t>(relative_x)) {
      if (relative_x < 2U) {
        image_x = static_cast<std::int32_t>(relative_x + 1U) * 0x30;
        window_x = image_x + 0x10;
        orientation = 3U;
      } else {
        window_x = static_cast<std::int32_t>(relative_x) * 0x30 - 0x1C0;
        image_x = static_cast<std::int32_t>(relative_x) * 0x30 - 0x10;
        orientation = 1U;
      }
      if (relative_y < half_height) {
        window_y = static_cast<std::int32_t>(relative_y) * 0x30 + 8;
      } else {
        window_y = static_cast<std::int32_t>(relative_y + 1U) * 0x30 - 0x68;
      }
      image_y = static_cast<std::int32_t>(relative_y) * 0x30 + 0x10;
    } else {
      if (static_cast<std::int32_t>(relative_x) * 0x30 < 200) {
        window_x = static_cast<std::int32_t>(relative_x - 1U) * 0x30 + 8;
      } else {
        const auto current_width = hooks.camera_width(
            reinterpret_cast<void*>(kCamera), nullptr);
        if (static_cast<std::int32_t>(relative_x + 1U) * 0x30 + 200 <
            signed_value(current_width)) {
          window_x = static_cast<std::int32_t>(relative_x) * 0x30 - 0xB8;
        } else {
          window_x = static_cast<std::int32_t>(width_cells - 1U) * 0x30 -
              0x1B8;
        }
      }
      image_x = static_cast<std::int32_t>(relative_x) * 0x30 + 0x10;
      if (relative_y < half_height) {
        image_y = static_cast<std::int32_t>(relative_y + 1U) * 0x30;
        window_y = image_y + 0x10;
        orientation = 0U;
      } else {
        window_y = static_cast<std::int32_t>(relative_y) * 0x30 - 0x70;
        image_y = static_cast<std::int32_t>(relative_y) * 0x30 - 0x10;
        orientation = 2U;
      }
    }
  }

  const auto window_viewport_x = signed_value(hooks.viewport_x(
      reinterpret_cast<void*>(kCamera), nullptr));
  const auto window_viewport_y = signed_value(hooks.viewport_y(
      reinterpret_cast<void*>(kCamera), nullptr));
  const auto image_viewport_x = signed_value(hooks.viewport_x(
      reinterpret_cast<void*>(kCamera), nullptr));
  const auto image_viewport_y = signed_value(hooks.viewport_y(
      reinterpret_cast<void*>(kCamera), nullptr));
  window_x += window_viewport_x;
  window_y += window_viewport_y;
  image_x += image_viewport_x;
  image_y += image_viewport_y;

  (void)((flags & 0x10U) != 0U);
  hooks.drain_messages();
  hooks.retain_frame();
  hooks.set_text_state(4U);
  hooks.set_text_tail(0U);
  auto& special_flip = special_flip_storage();
  auto& previous_special_record = previous_special_record_storage();
  if (previous_special_record !=
      reinterpret_cast<std::uintptr_t>(action_record)) {
    special_flip = toggle_value(special_flip);
    previous_special_record =
        reinterpret_cast<std::uintptr_t>(action_record);
  }
  if (action_index == 0U) special_flip = 1U;

  std::array<std::uint8_t, 0x100> saved_corner{};
  hooks.capture_dialog_display_dependencies(
      image_x, image_y, 0x10U, 0x10, saved_corner.data());
  hooks.draw_dialog(
      reinterpret_cast<void*>(kDialogWindow), nullptr,
      static_cast<std::uint32_t>(window_x),
      static_cast<std::uint32_t>(window_y), 0x1B0U, 0x60U, 0U);
  hooks.configure_surface_render_title_list_row(4U, 0x1FU, 0U);
  if (positioned) {
    std::array<std::uint8_t, 0x100> arrow{};
    copy_or_transform_dialog_icon(orientation, arrow.data());
    hooks.blit(
        image_x, image_y, 0x10U, 0x10, arrow.data());
  }
  hooks.cached_name(
      window_x + static_cast<std::int32_t>(
          (-static_cast<std::int32_t>(special_flip)) &
          0xFFFFFEA0) + 0x168,
      window_y + 8,
      static_cast<std::uint32_t>(hooks.record_width(
          action_record, nullptr)));
  hooks.set_text_color(0x3AU);
  const auto text_x = window_x + static_cast<std::int32_t>(
      (-static_cast<std::int32_t>(special_flip)) & 0x50) + 0x10;
  hooks.move_text(
      static_cast<std::uint32_t>(floor_divide_by_eight(text_x)),
      window_y + 6);
  hooks.draw_formatted_text(
      reinterpret_cast<const void *>(kTextCursor),
      reinterpret_cast<const void *>(kDialogFormatMap),
      hooks.nondigit_name(
          const_cast<std::uint8_t *>(action_record), nullptr));
  hooks.fill_rectangle(
      window_x + static_cast<std::int32_t>(
          (-static_cast<std::int32_t>(special_flip)) & 0x50) +
          0x20,
      window_y + 0x1A, 0x120, 0x40, 0, 0x12U);
  hooks.configure_surface_render_title_list_row(4U, 0x1FU, 0U);
  const auto* const corner = hooks.lookup_container_render_map_region(
      reinterpret_cast<void*>(kResourceContainer), nullptr,
      ((0U - static_cast<std::uint32_t>(special_flip)) &
       0xFFFFFF00U) +
          0x199C0U,
      0U, 4U);
  hooks.blit(
      window_x + static_cast<std::int32_t>(
          (-static_cast<std::int32_t>(special_flip)) &
          0xFFFFFF00) + 0x150,
      window_y + 0x3C, 0x10U, 0x10, corner);
  const auto* const left = hooks.lookup_container_render_map_region(
      reinterpret_cast<void*>(kResourceContainer), nullptr,
      0x19AC0U, 0U, 4U);
  hooks.blit(
      window_x + static_cast<std::int32_t>(
          (-static_cast<std::int32_t>(special_flip)) & 0x50) +
          0x10,
      window_y + 0x1A, 0x10U, 0x40, left);
  const auto* const right = hooks.lookup_container_render_map_region(
      reinterpret_cast<void*>(kResourceContainer), nullptr,
      0x19EC0U, 0U, 4U);
  hooks.blit(
      window_x + static_cast<std::int32_t>(
          (-static_cast<std::int32_t>(special_flip)) & 0x50) +
          0x140,
      window_y + 0x1A, 0x10U, 0x40, right);
  hooks.release_frame();

  const auto* cursor = text;
  bool first_group = true;
  auto mode = hooks.action_mode(
      reinterpret_cast<void*>(kActionRecord), nullptr);
  const auto interactive = mode != 0U;
  if ((hooks.action_flags(global_state()) & 0x800U) != 0U) {
    mode = 3U;
  }
  while (*cursor != 0U) {
    auto line_y = 0x1E;
    if (!first_group) {
      hooks.retain_frame();
      hooks.fill_rectangle(
          window_x + static_cast<std::int32_t>(
              (-static_cast<std::int32_t>(special_flip)) &
              0x50) + 0x20,
          window_y + 0x1A, 0x120, 0x40, 0, 0x12U);
      hooks.release_frame();
    }
    send_dialog_paint_message();
    hooks.set_text_color(0x1FU);
    std::uint8_t line = 0U;
    while (*cursor != 0U && line < 3U) {
      const auto line_x = window_x + static_cast<std::int32_t>(
          (-static_cast<std::int32_t>(special_flip)) & 0x50) +
          0x20;
      const auto consumed = hooks.render_text_dialog_display_dependencies(
          static_cast<std::uint32_t>(floor_divide_by_eight(line_x)),
          window_y + line_y, cursor, interactive ? 1 : 0);
      cursor += consumed;
      line_y += 0x14;
      ++line;
    }
    hooks.pump_tracker(
        reinterpret_cast<void*>(kCursorTracker), nullptr);
    send_dialog_paint_message();
    run_text_mode(mode);
    first_group = false;
  }

  hooks.pump_tracker(
      reinterpret_cast<void*>(kCursorTracker), nullptr);
  hooks.draw_top_layer(
      reinterpret_cast<void*>(kDialogWindow), nullptr);
  if (positioned) {
    hooks.blit(
        image_x, image_y, 0x10U, 0x10, saved_corner.data());
  }
  return 1U;
}

}  // namespace

DialogDisplayDependencies& dialog_display_dependencies() noexcept {
  return dependencies;
}

void reset_dialog_display_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

DialogDisplayGlobalState& dialog_display_global_state() noexcept {
  return global_state_storage;
}

void reset_dialog_display_global_state() noexcept {
  global_state_storage = {};
}

std::uint32_t __cdecl display_map_dialog(
    const std::uint8_t* text, std::uint32_t action_index,
    std::uint32_t flags) noexcept {
  return display_positioned_dialog_text(text, action_index, flags);
}

std::uint32_t __cdecl display_dialog_text(
    const std::uint8_t* text, std::uint32_t action_index,
    std::uint32_t flags) noexcept {
  if (dependencies.global_mode_is_three() &&
      action_index < 0x200U) {
    return display_positioned_dialog_text(text, action_index, flags);
  }
  return display_standard_dialog_text(text, action_index, flags);
}

}  // namespace caocao::native
