#include <caocao/native/session_dialog_ui.hpp>

#include <caocao/native/game_record.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/session_dialog_layout.hpp>

#include <array>
#include <cstddef>
#include <cstring>

namespace caocao::native {
namespace {

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::int32_t load_i32(const void* object, std::size_t offset) noexcept {
  std::int32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void store_u8(void* object, std::size_t offset, std::uint8_t value) noexcept {
  static_cast<std::uint8_t*>(object)[offset] = value;
}

void store_pointer(void* object, std::size_t offset, const void* value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

void* load_pointer(const void* object, std::size_t offset) noexcept {
  void* value = nullptr;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void* dialog_window(const void* object) noexcept {
  return load_pointer(object, 0x88);
}

SessionDialogUiDependencies dependencies{};

constexpr char kSessionStatusFormat[] =
    "\xB3\xF6\xD5\xF3\xCE\xE4\xBD\xAB  - %2d/%2d";
constexpr char kSessionLevelFormat[] = "Lv. %2d";

std::uint32_t load_u32_at(const std::uint8_t* object,
                          std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, object + offset, sizeof(value));
  return value;
}

std::uint8_t* pointer_at(std::uint32_t address) noexcept {
  return reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(address));
}

}  // namespace

SessionDialogUiDependencies& session_dialog_ui_dependencies() noexcept {
  return dependencies;
}

void reset_session_dialog_ui_dependencies() noexcept {
  dependencies = {};
}

void set_session_selection(
    void* object, std::uint8_t selection) noexcept {
  store_u8(object, 0x09, selection);
  const auto enable = selection != 0xffU &&
                      field_reaches_two_thirds(object) != 0U;
  void* const item = dependencies.get_dialog_item(dialog_window(object), 1);
  (void)dependencies.enable_window(item, enable ? 1 : 0);
}

void attach_session_dialog_window(
    void* object, void* window) noexcept {
  if (window != nullptr) store_pointer(object, 0x88, window);
  if (load_u32(object, 0x108) == 0U) return;
  if (field_reaches_two_thirds(object) == 0U) return;

  void* const item = dependencies.get_dialog_item(dialog_window(object), 1);
  (void)dependencies.enable_window(item, 1);
}

void send_session_previous_command(void* object) noexcept {
  (void)dependencies.send_message(dialog_window(object), 0x111U, 1U, 0U);
}

void send_session_next_command(void* object) noexcept {
  (void)dependencies.send_message(dialog_window(object), 0x111U, 2U, 0U);
}

std::uint8_t session_hover_region(const void* point) noexcept {
  std::int32_t x = 0;
  std::int32_t y = 0;
  std::memcpy(&x, point, sizeof(x));
  std::memcpy(&y, static_cast<const std::uint8_t*>(point) + 4U, sizeof(y));

  std::uint8_t region = 0U;
  while (region < 2U) {
    const auto* const rectangle =
        dependencies.point_rectangles + static_cast<std::size_t>(region) * 0x10U;
    if (dependencies.point_in_rectangle(rectangle, x, y) != 0) break;
    ++region;
  }
  return region < 2U ? region : 0xffU;
}

void update_session_status_text(void* object) noexcept {
  char text[0x18]{};
  (void)dependencies.format_status_text(
      text, kSessionStatusFormat, load_u32(object, 0x108),
      load_u32(object, 0x10c));
  (void)dependencies.send_dialog_item_message(
      dialog_window(object), 0x56c, 0x0cU, 0U,
      reinterpret_cast<std::uintptr_t>(text));
}

std::uint8_t enter_session_hover(
    void* object, const void* point) noexcept {
  const auto region = session_hover_region(point);
  if (region >= 2U) return region;

  (void)dependencies.set_capture(dependencies.hover_window);
  store_u8(object, 0x104, region);
  dependencies.notify_hover_owner(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004b69b0U)), 0U);
  dependencies.refresh_hover(object);
  return region;
}

std::uint8_t track_session_hover(
    void* object, const void* point) noexcept {
  const std::uint8_t region =
      dependencies.get_capture() == dependencies.hover_window
          ? session_hover_region(point)
          : static_cast<std::uint8_t>(0xffU);
  if (region != static_cast<const std::uint8_t*>(object)[0x104]) {
    store_u8(object, 0x104, region);
    dependencies.refresh_hover(object);
  }
  return region;
}

void finalize_session_selection(void* object) noexcept {
  const auto index = static_cast<const std::uint8_t*>(object)[0x08];
  if (index == 0xffU) return;

  const auto* const records = static_cast<const std::uint8_t*>(
      load_pointer(object, 0x00));
  const auto* record = load_pointer(records, static_cast<std::size_t>(index) * 4U);
  dependencies.activate_unit(record_word_mask_0fff(
      static_cast<const std::uint8_t*>(record)));
  (void)dependencies.set_active_window(dependencies.active_window);
}

void initialize_session_dialog_graphics(void* object) noexcept {
  dependencies.select_surface(7U);
  const auto unit_count = load_u32(object, 0x04U);
  for (std::uint32_t index = 0; index < unit_count; ++index) {
    const auto record_index = static_cast<const std::uint8_t*>(object)[
        static_cast<std::size_t>(index) + 0x0AU];
    const auto x = session_drawable_column(object, record_index);
    const auto y = session_drawable_row(object, record_index);
    const auto bitmap = container_extent_pointer(
        static_cast<std::uint8_t*>(object) + 0x4CU, index * 0x0E00U, 0U, 4U);
    dependencies.capture_bitmap(
        static_cast<std::int32_t>(x), static_cast<std::int32_t>(y),
        0x38U, 0x40, reinterpret_cast<std::uint8_t*>(
                           static_cast<std::uintptr_t>(bitmap)));
  }
  auto* const panel_pixels = reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(container_extent_pointer(
          static_cast<std::uint8_t*>(object) + 0x74U, 0U, 0U, 4U)));
  const auto* const panel_rectangles =
      static_cast<const std::uint8_t*>(dependencies.point_rectangles);
  for (std::uint32_t index = 0; index < 2U; ++index) {
    const auto x = load_i32(panel_rectangles, index * 0x10U);
    const auto y = load_i32(panel_rectangles, index * 0x10U + 4U);
    dependencies.capture_bitmap(x + 2, y + 4, 0x58U, 0x10, panel_pixels);
    dependencies.shade_bitmap(panel_pixels, 0x58, 0x10, 0U, 0x70U, 0xF0U,
                              0x3DU, 0);
    dependencies.draw_bitmap(x + 2, y + 4, 0x58U, 0x10, panel_pixels);
  }
  dependencies.capture_bitmap(300, 244, 0x5AU, 0x2A, panel_pixels);
  dependencies.select_surface(8U);
  for (std::uint32_t index = 0; index < 0x0FU; ++index) {
    const auto x = (index % 8U) * 0x32U + 1U;
    const auto y = (index >> 3U) * 0x40U + 1U;
    const auto bitmap = container_extent_pointer(
        static_cast<std::uint8_t*>(object) + 0x60U, index * 0x0900U, 0U, 4U);
    dependencies.capture_bitmap(
        static_cast<std::int32_t>(x), static_cast<std::int32_t>(y),
        0x30U, 0x30, reinterpret_cast<std::uint8_t*>(
                           static_cast<std::uintptr_t>(bitmap)));
  }
  dependencies.select_surface(0U);
}

void render_session_items(void* object) noexcept {
  dependencies.begin_render();
  const auto count = load_u32(object, 0x04);
  for (std::uint32_t index = 0; index < count; ++index) {
    dependencies.render_session_item(object, index);
  }
  dependencies.select_surface(7U);
  dependencies.end_render();
  dependencies.select_surface(0U);
  update_session_status_text(object);
}

void refresh_session_units(void* object) noexcept {
  dependencies.begin_render();
  const auto count = load_u32(object, 0x108);
  for (std::uint32_t index = 0; index < count; ++index) {
    dependencies.refresh_session_unit(object, index);
  }
  dependencies.end_render();
  update_session_status_text(object);
}

void draw_session_unit(void* object, std::uint32_t index) noexcept {
  dependencies.select_surface(8U);
  dependencies.begin_render();
  const auto x = unsigned_remainder(index);
  const auto y = record_stride(index);
  dependencies.configure_surface(0U, 0x1fU, 0U);

  const auto holder = static_cast<std::uint8_t*>(object) + 0x60U;
  const auto bitmap = container_extent_pointer(
      holder, index * 0x900U, 0U, 4U);
  dependencies.draw_bitmap(
      static_cast<std::int32_t>(x), static_cast<std::int32_t>(y), 0x30U,
      0x30, reinterpret_cast<const std::uint8_t*>(
                 static_cast<std::uintptr_t>(bitmap)));

  dependencies.end_render();
  dependencies.select_surface(0U);
}

void draw_session_unit_with_overlay(
    void* object, std::uint32_t index) noexcept {
  dependencies.select_surface(8U);
  dependencies.begin_render();
  const auto x = unsigned_remainder(index);
  const auto y = record_stride(index);
  dependencies.configure_surface(0U, 0x1fU, 0U);

  auto holder = static_cast<std::uint8_t*>(object) + 0x60U;
  auto bitmap = container_extent_pointer(
      holder, index * 0x900U, 0U, 4U);
  dependencies.draw_bitmap(
      static_cast<std::int32_t>(x), static_cast<std::int32_t>(y), 0x30U,
      0x30, reinterpret_cast<const std::uint8_t*>(
                 static_cast<std::uintptr_t>(bitmap)));

  dependencies.configure_surface(4U, 0x1fU, 0U);
  const auto overlay =
      static_cast<const std::uint8_t*>(object)[index + 0x28U];
  holder = static_cast<std::uint8_t*>(object) + 0x38U;
  bitmap = container_extent_pointer(
      holder, static_cast<std::uint32_t>(overlay) * 0x900U, 0U, 4U);
  dependencies.draw_bitmap(
      static_cast<std::int32_t>(x), static_cast<std::int32_t>(y), 0x30U,
      0x30, reinterpret_cast<const std::uint8_t*>(
                 static_cast<std::uintptr_t>(bitmap)));

  dependencies.configure_surface(0U, 0x1fU, 0U);
  dependencies.end_render();
  dependencies.select_surface(0U);
}

void render_session_item(void* object, std::uint32_t item) noexcept {
  if (item == 0xffU) return;

  const auto table_address = load_u32(object, 0U);
  auto* const table = pointer_at(table_address);
  const auto record_address = load_u32_at(table, item * 4U);
  if (record_address == 0U) return;
  auto* const record = pointer_at(record_address);

  dependencies.select_surface(7U);
  dependencies.begin_render();

  auto x = session_drawable_column(object, item);
  auto y = session_drawable_row(object, item);
  dependencies.configure_surface(0U, 0x1fU, 0U);
  const auto drawable =
      find_indexed_byte_session_item_column(object, item);
  auto bitmap_address = container_extent_pointer(
      static_cast<std::uint8_t*>(object) + 0x4cU,
      static_cast<std::uint32_t>(drawable) * 0xe00U, 0U, 4U);
  dependencies.draw_bitmap(
      static_cast<std::int32_t>(x), static_cast<std::int32_t>(y), 0x38U,
      0x40, reinterpret_cast<const std::uint8_t*>(
                static_cast<std::uintptr_t>(bitmap_address)));

  x = session_item_column(object, item);
  y = session_item_row(object, item);
  dependencies.configure_surface(4U, 0x1fU, 0U);
  bitmap_address = container_extent_pointer(
      static_cast<std::uint8_t*>(object) + 0x38U, item * 0x900U, 0U, 4U);
  const auto* const bitmap = reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(bitmap_address));

  const auto selected =
      load_u32_at(static_cast<const std::uint8_t*>(object),
                  item * 4U + 0x8cU) != 0U;
  if (selected) {
    std::array<std::uint8_t, 0x900> captured{};
    dependencies.capture_bitmap(
        static_cast<std::int32_t>(x), static_cast<std::int32_t>(y), 0x30U,
        0x30, captured.data());
    render_shaded_bitmap(
        static_cast<std::int32_t>(x), static_cast<std::int32_t>(y), 0x30U,
        0x30, bitmap, captured.data(), captured.data(), 4U, 0x0bU, 0,
        nullptr, 6U);
  } else {
    dependencies.draw_bitmap(
        static_cast<std::int32_t>(x), static_cast<std::int32_t>(y), 0x30U,
        0x30, bitmap);
  }

  dependencies.move_text(x >> 3U, y + 0x20U);
  dependencies.set_text_surface_state(4U);
  dependencies.set_text_shadow_enabled(1U);
  const auto shadow_index =
      !selected ? 0x3aU
                : (item < load_u32(object, 0x110U) ? 0x28U : 0x1fU);
  dependencies.set_text_shadow_index(shadow_index);
  dependencies.set_text_color(0x12U);
  dependencies.set_text_tail_color(0U);
  dependencies.draw_level(kSessionLevelFormat, record_byte_2c(record));

  x = session_drawable_column(object, item);
  y = session_drawable_row(object, item);
  auto* const name = reinterpret_cast<char*>(copy_nondigits(record));
  const auto name_length = string_length(name);
  dependencies.move_text(
      (x >> 3U) + ((7U - name_length) >> 1U), y + 0x30U);
  dependencies.set_text_surface_state(4U);
  dependencies.set_text_tail_color(0U);
  dependencies.set_text_shadow_enabled(0U);
  dependencies.set_text_color(0x12U);
  dependencies.draw_unit_name(name);

  dependencies.set_text_color(0x12U);
  dependencies.set_text_shadow_index(0x1fU);
  dependencies.set_text_shadow_enabled(0U);
  dependencies.end_render();
  dependencies.configure_surface(0U, 0x1fU, 0U);
  dependencies.select_surface(0U);
}

void render_shaded_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* mask,
    std::uint8_t* source, std::uint8_t* destination,
    std::uint32_t ignored_mode, std::uint8_t blend_amount,
    std::int32_t mode, std::uint8_t* optional_palette,
    std::uint8_t factor) noexcept {
  (void)ignored_mode;
  dependencies.shade_palette(
      width, height, mask, source, destination, blend_amount, mode,
      optional_palette, factor);
  dependencies.configure_surface(0U, 0U, 0U);
  dependencies.draw_bitmap(x, y, width, height, destination);
}

}  // namespace caocao::native
