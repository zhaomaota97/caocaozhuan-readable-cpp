#include <caocao/native/session_dialog_selection.hpp>

#include <cstddef>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::size_t kSelectionByte = 0x08U;
constexpr std::size_t kWindowPointer = 0x88U;
constexpr std::size_t kSelectedCount = 0x108U;
constexpr std::size_t kMaximumCount = 0x10CU;
constexpr std::size_t kItemLimit = 0x110U;
constexpr std::size_t kSelectedItems = 0x28U;

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0U;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void store_u32(void* object, std::size_t offset, std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

std::uint8_t load_byte(const void* object, std::size_t offset) noexcept {
  return static_cast<const std::uint8_t*>(object)[offset];
}

void store_byte(void* object, std::size_t offset, std::uint8_t value) noexcept {
  static_cast<std::uint8_t*>(object)[offset] = value;
}

void* load_pointer(const void* object, std::size_t offset) noexcept {
  void* value = nullptr;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void __fastcall unavailable_void(void*, void*) noexcept {}
void __fastcall unavailable_indexed(void*, void*, std::uint32_t) noexcept {}
std::uint32_t __fastcall unavailable_indexed_read(
    void*, void*, std::uint32_t) noexcept { return 0U; }
void __fastcall unavailable_indexed_write(
    void*, void*, std::uint32_t, std::uint32_t) noexcept {}
std::uint8_t __fastcall unavailable_indexed_byte(
    void*, void*, std::uint32_t) noexcept { return 0xFFU; }
std::uint32_t __fastcall unavailable_drawable(
    void*, void*, std::uint32_t) noexcept { return 0U; }
std::uint32_t __fastcall unavailable_predicate(void*, void*) noexcept { return 0U; }
std::uint8_t __fastcall unavailable_hit(
    void*, void*, std::uint32_t, std::uint32_t) noexcept { return 0xFFU; }
const char* __fastcall unavailable_record_text(void*, void*) noexcept {
  return "";
}
int __cdecl unavailable_string_length(const char*) noexcept { return 0; }
void __cdecl unavailable_surface(std::uint32_t) noexcept {}
void __fastcall unavailable_text_value(
    void*, void*, std::uint32_t) noexcept {}
void __fastcall unavailable_move_text(
    void*, void*, std::int32_t, std::int32_t) noexcept {}
void __cdecl unavailable_draw_text(void*, const char*) noexcept {}
void __fastcall unavailable_sound(
    void*, void*, std::uint32_t, std::uint32_t) noexcept {}
std::uint32_t __cdecl unavailable_subtract(
    std::uint32_t first, std::uint32_t second) noexcept {
  return second < first ? first - second : 0U;
}
void* unavailable_dialog = nullptr;
void* unavailable_grid = nullptr;
void* unavailable_renderer = nullptr;
void* unavailable_sound_receiver = nullptr;

int __stdcall unavailable_cursor(SessionDialogPoint* point) noexcept {
  point->x = 0;
  point->y = 0;
  return 0;
}
int __stdcall unavailable_rectangle(
    void*, SessionDialogRectangle* rectangle) noexcept {
  rectangle->left = 0;
  rectangle->top = 0;
  rectangle->right = 0;
  rectangle->bottom = 0;
  return 0;
}
int __stdcall unavailable_client(void*, SessionDialogPoint*) noexcept { return 0; }
void* __stdcall unavailable_item(void*, int) noexcept { return nullptr; }
int __stdcall unavailable_enable(void*, int) noexcept { return 0; }

void __fastcall default_apply_selection(
    void* dialog, void* unused, std::uint32_t selection) noexcept {
  apply_session_dialog_selection(dialog, unused, selection);
}

const SessionDialogSelectionDependencies kDefaultDependencies = {
    &unavailable_renderer,
    &unavailable_sound_receiver,
    &unavailable_dialog,
    &unavailable_grid,
    &unavailable_indexed,
    &unavailable_void,
    &unavailable_drawable,
    &unavailable_drawable,
    &unavailable_record_text,
    &unavailable_string_length,
    &unavailable_surface,
    &unavailable_text_value,
    &unavailable_text_value,
    &unavailable_text_value,
    &unavailable_text_value,
    &unavailable_text_value,
    &unavailable_move_text,
    &unavailable_draw_text,
    &unavailable_indexed_read,
    &unavailable_indexed_write,
    &unavailable_indexed_byte,
    &unavailable_subtract,
    &unavailable_sound,
    &unavailable_indexed,
    &unavailable_indexed,
    &unavailable_void,
    &unavailable_predicate,
    &unavailable_hit,
    &unavailable_hit,
    &default_apply_selection,
    &unavailable_cursor,
    &unavailable_rectangle,
    &unavailable_client,
    &unavailable_item,
    &unavailable_enable,
};

SessionDialogSelectionDependencies dependencies = kDefaultDependencies;

}  // namespace

SessionDialogSelectionDependencies&
session_dialog_selection_dependencies() noexcept {
  return dependencies;
}

void reset_session_dialog_selection_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall apply_session_dialog_selection(
    void* dialog, void*, std::uint32_t selection) noexcept {
  auto& hooks = session_dialog_selection_dependencies();
  const auto prior = load_byte(dialog, kSelectionByte);
  const auto requested = static_cast<std::uint8_t>(selection);

  if (prior != 0xFFU && requested != prior) {
    hooks.render_item(dialog, nullptr, prior);
  }
  if (requested == 0xFFU) {
    store_byte(dialog, kSelectionByte, requested);
    return;
  }
  if (static_cast<std::uint32_t>(requested) < load_u32(dialog, kItemLimit)) {
    if (requested != prior) {
      store_byte(dialog, kSelectionByte, requested);
      hooks.refresh_details(dialog, nullptr);
    }
    return;
  }

  const auto column = hooks.drawable_column(dialog, nullptr, requested);
  const auto row = hooks.drawable_row(dialog, nullptr, requested);
  const auto table_address = load_u32(dialog, 0U);
  const auto record_address = load_u32(
      reinterpret_cast<const void*>(
          static_cast<std::uintptr_t>(table_address) +
          static_cast<std::uint32_t>(requested) * 4U),
      0U);
  auto* const record = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(record_address));

  hooks.select_surface(7U);
  const char* const first_text = hooks.record_text(record, nullptr);
  const auto length = static_cast<std::uint32_t>(
      hooks.string_length(first_text));
  hooks.move_text(
      hooks.text_renderer, nullptr,
      static_cast<std::int32_t>((column >> 3U) + ((7U - length) >> 1U)),
      static_cast<std::int32_t>(row + 0x30U));
  hooks.set_text_surface_state(hooks.text_renderer, nullptr, 4U);
  hooks.set_text_shadow_enabled(hooks.text_renderer, nullptr, 1U);
  hooks.set_text_surface_color(hooks.text_renderer, nullptr, 0x12U);
  hooks.set_text_shadow_index(hooks.text_renderer, nullptr, 0x28U);
  hooks.set_text_tail_color(hooks.text_renderer, nullptr, 0U);
  const char* const second_text = hooks.record_text(record, nullptr);
  hooks.draw_text(hooks.text_renderer, second_text);
  hooks.set_text_shadow_index(hooks.text_renderer, nullptr, 0x1FU);
  hooks.set_text_shadow_enabled(hooks.text_renderer, nullptr, 0U);
  hooks.select_surface(0U);

  if (load_byte(dialog, kSelectionByte) != requested) {
    store_byte(dialog, kSelectionByte, requested);
    hooks.refresh_details(dialog, nullptr);
  }
}

void __fastcall toggle_session_dialog_selection(
    void* dialog, void* unused, std::uint32_t selection) noexcept {
  auto& hooks = session_dialog_selection_dependencies();
  if (hooks.read_indexed_value(dialog, nullptr, selection) == 0U) {
    if (load_u32(dialog, kSelectedCount) < load_u32(dialog, kMaximumCount)) {
      hooks.play_sound(hooks.sound_receiver, nullptr, 0x0FU, 1U);
      hooks.write_indexed_value(dialog, nullptr, selection, 1U);
      store_byte(dialog, kSelectedItems + load_u32(dialog, kSelectedCount),
                 static_cast<std::uint8_t>(selection));
      hooks.draw_unit_with_overlay(
          dialog, nullptr, load_u32(dialog, kSelectedCount));
      store_u32(dialog, kSelectedCount,
                load_u32(dialog, kSelectedCount) + 1U);
    }
  } else {
    hooks.play_sound(hooks.sound_receiver, nullptr, 1U, 1U);
    hooks.write_indexed_value(dialog, nullptr, selection, 0U);
    auto index = static_cast<std::uint32_t>(
        hooks.find_indexed_byte(dialog, nullptr, selection));
    if (index == 0xFFU) return;

    while (index < load_u32(dialog, kSelectedCount) - 1U) {
      store_byte(dialog, kSelectedItems + index,
                 load_byte(dialog, kSelectedItems + index + 1U));
      hooks.draw_unit_with_overlay(dialog, nullptr, index);
      ++index;
    }
    const auto new_count =
        hooks.subtract_u32(load_u32(dialog, kSelectedCount), 1U);
    store_u32(dialog, kSelectedCount, new_count);
    store_byte(dialog, kSelectedItems + new_count, 0xFFU);
    hooks.draw_unit(dialog, nullptr, new_count);
  }

  hooks.update_status(dialog, nullptr);
  hooks.render_item(dialog, nullptr, selection);

  SessionDialogPoint point{};
  hooks.get_cursor_position(&point);
  SessionDialogRectangle rectangle{};
  hooks.get_window_rectangle(hooks.dialog_window, &rectangle);
  std::uint8_t hit = 0xFFU;
  if (point.x < rectangle.left || point.x >= rectangle.right ||
      point.y < rectangle.top || point.y >= rectangle.bottom) {
    hooks.screen_to_client(hooks.grid_window, &point);
    hit = hooks.hit_test(
        dialog, nullptr, static_cast<std::uint32_t>(point.x),
        static_cast<std::uint32_t>(point.y));
  } else {
    hooks.screen_to_client(hooks.dialog_window, &point);
    hit = hooks.grid_hit_test(
        dialog, nullptr, static_cast<std::uint32_t>(point.x),
        static_cast<std::uint32_t>(point.y));
  }
  hooks.apply_selection(dialog, unused, hit);

  int enabled = 0;
  if (load_u32(dialog, kSelectedCount) != 0U) {
    enabled = hooks.can_grow(dialog, nullptr) ? 1 : 0;
  }
  void* const control =
      hooks.get_dialog_item(load_pointer(dialog, kWindowPointer), 1);
  hooks.enable_window(control, enabled);
}

}  // namespace caocao::native
