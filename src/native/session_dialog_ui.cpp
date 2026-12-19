#include <caocao/native/session_dialog_ui.hpp>

#include <caocao/native/game_record.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/scalar_fields.hpp>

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

}  // namespace

SessionDialogUiDependencies& session_dialog_ui_dependencies() noexcept {
  return dependencies;
}

void reset_session_dialog_ui_dependencies() noexcept {
  dependencies = {};
}

void set_session_selection_45c085(
    void* object, std::uint8_t selection) noexcept {
  store_u8(object, 0x09, selection);
  const auto enable = selection != 0xffU &&
                      field_reaches_two_thirds_45c0ee(object) != 0U;
  void* const item = dependencies.get_dialog_item(dialog_window(object), 1);
  (void)dependencies.enable_window(item, enable ? 1 : 0);
}

void attach_session_dialog_window_45c528(
    void* object, void* window) noexcept {
  if (window != nullptr) store_pointer(object, 0x88, window);
  if (load_u32(object, 0x108) == 0U) return;
  if (field_reaches_two_thirds_45c0ee(object) == 0U) return;

  void* const item = dependencies.get_dialog_item(dialog_window(object), 1);
  (void)dependencies.enable_window(item, 1);
}

void send_session_previous_command_45d275(void* object) noexcept {
  (void)dependencies.send_message(dialog_window(object), 0x111U, 1U, 0U);
}

void send_session_next_command_45d299(void* object) noexcept {
  (void)dependencies.send_message(dialog_window(object), 0x111U, 2U, 0U);
}

std::uint8_t session_hover_region_45df3c(const void* point) noexcept {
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

void update_session_status_text_45daa5(void* object) noexcept {
  char text[0x18]{};
  (void)dependencies.format_status_text(
      text, kSessionStatusFormat, load_u32(object, 0x108),
      load_u32(object, 0x10c));
  (void)dependencies.send_dialog_item_message(
      dialog_window(object), 0x56c, 0x0cU, 0U,
      reinterpret_cast<std::uintptr_t>(text));
}

std::uint8_t enter_session_hover_45dfa6(
    void* object, const void* point) noexcept {
  const auto region = session_hover_region_45df3c(point);
  if (region >= 2U) return region;

  (void)dependencies.set_capture(dependencies.hover_window);
  store_u8(object, 0x104, region);
  dependencies.notify_hover_owner(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004b69b0U)), 0U);
  dependencies.refresh_hover(object);
  return region;
}

std::uint8_t track_session_hover_45e002(
    void* object, const void* point) noexcept {
  const std::uint8_t region =
      dependencies.get_capture() == dependencies.hover_window
          ? session_hover_region_45df3c(point)
          : static_cast<std::uint8_t>(0xffU);
  if (region != static_cast<const std::uint8_t*>(object)[0x104]) {
    store_u8(object, 0x104, region);
    dependencies.refresh_hover(object);
  }
  return region;
}

void finalize_session_selection_45d7af(void* object) noexcept {
  const auto index = static_cast<const std::uint8_t*>(object)[0x08];
  if (index == 0xffU) return;

  const auto* const records = static_cast<const std::uint8_t*>(
      load_pointer(object, 0x00));
  const auto* record = load_pointer(records, static_cast<std::size_t>(index) * 4U);
  dependencies.activate_unit(record_word_mask_0fff(
      static_cast<const std::uint8_t*>(record)));
  (void)dependencies.set_active_window(dependencies.active_window);
}

void render_session_items_45d217(void* object) noexcept {
  dependencies.begin_render();
  const auto count = load_u32(object, 0x04);
  for (std::uint32_t index = 0; index < count; ++index) {
    dependencies.render_session_item(object, index);
  }
  dependencies.select_surface(7U);
  dependencies.end_render();
  dependencies.select_surface(0U);
  update_session_status_text_45daa5(object);
}

void refresh_session_units_45ce20(void* object) noexcept {
  dependencies.begin_render();
  const auto count = load_u32(object, 0x108);
  for (std::uint32_t index = 0; index < count; ++index) {
    dependencies.refresh_session_unit(object, index);
  }
  dependencies.end_render();
  update_session_status_text_45daa5(object);
}

void draw_session_unit_45cca0(void* object, std::uint32_t index) noexcept {
  dependencies.select_surface(8U);
  dependencies.begin_render();
  const auto x = unsigned_remainder_45d3f4(index);
  const auto y = record_stride_45d415(index);
  dependencies.configure_surface(0U, 0x1fU, 0U);

  const auto holder = static_cast<std::uint8_t*>(object) + 0x60U;
  const auto bitmap = container_extent_pointer_47fa40(
      holder, index * 0x900U, 0U, 4U);
  dependencies.draw_bitmap(
      static_cast<std::int32_t>(x), static_cast<std::int32_t>(y), 0x30U,
      0x30, reinterpret_cast<const std::uint8_t*>(
                 static_cast<std::uintptr_t>(bitmap)));

  dependencies.end_render();
  dependencies.select_surface(0U);
}

void draw_session_unit_with_overlay_45cd34(
    void* object, std::uint32_t index) noexcept {
  dependencies.select_surface(8U);
  dependencies.begin_render();
  const auto x = unsigned_remainder_45d3f4(index);
  const auto y = record_stride_45d415(index);
  dependencies.configure_surface(0U, 0x1fU, 0U);

  auto holder = static_cast<std::uint8_t*>(object) + 0x60U;
  auto bitmap = container_extent_pointer_47fa40(
      holder, index * 0x900U, 0U, 4U);
  dependencies.draw_bitmap(
      static_cast<std::int32_t>(x), static_cast<std::int32_t>(y), 0x30U,
      0x30, reinterpret_cast<const std::uint8_t*>(
                 static_cast<std::uintptr_t>(bitmap)));

  dependencies.configure_surface(4U, 0x1fU, 0U);
  const auto overlay =
      static_cast<const std::uint8_t*>(object)[index + 0x28U];
  holder = static_cast<std::uint8_t*>(object) + 0x38U;
  bitmap = container_extent_pointer_47fa40(
      holder, static_cast<std::uint32_t>(overlay) * 0x900U, 0U, 4U);
  dependencies.draw_bitmap(
      static_cast<std::int32_t>(x), static_cast<std::int32_t>(y), 0x30U,
      0x30, reinterpret_cast<const std::uint8_t*>(
                 static_cast<std::uintptr_t>(bitmap)));

  dependencies.configure_surface(0U, 0x1fU, 0U);
  dependencies.end_render();
  dependencies.select_surface(0U);
}

}  // namespace caocao::native
