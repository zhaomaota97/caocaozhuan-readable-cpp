#include <caocao/native/action_terrain_panel.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <caocao/native/action_search.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::int32_t kPanelGateControl = 0x5A6;
constexpr std::int32_t kClassControl = 0x3F8;
constexpr std::int32_t kEquippedControl = 0x5A8;
constexpr std::int32_t kAuxiliaryControl = 0x5A7;
constexpr std::array<std::int32_t, 5> kRatingControls = {
    0x474, 0x561, 0x3F1, 0x562, 0x563};
constexpr std::int32_t kMovementControl = 0x564;
constexpr std::int32_t kIconControl = 0x3FA;
constexpr std::int32_t kHitAreaControl = 0x5A9;
constexpr std::uint32_t kDescriptionFirstRecord = 350U;
constexpr std::int32_t kDescriptionRecordSize = 200;
constexpr std::int32_t kUnitStateLimit = 0x73;
constexpr std::uint32_t kDefaultIconWidthAddress = 0x00486808U;
constexpr std::uint32_t kDefaultIconHeightAddress = 0x0048680CU;
constexpr std::uint32_t kHitAreaWidthAddress = 0x004868F8U;
constexpr std::uint32_t kHitAreaHeightAddress = 0x004868FCU;
constexpr std::uint32_t kUnitIconWindowAddress = 0x004B5FD4U;
constexpr std::uint32_t kHitAreaWindowAddress = 0x004B6010U;
constexpr char kMovementResource[] = "UNIT_MOV.E5";
constexpr char kHitAreaResource[] = "HITAREA.E5";

constexpr const char* kEquipmentNames[] = {
    "\xBD\xA3", "\xC7\xB9", "\xB9\xAD", "\xB9\xF7", "\xC5\xDA\xB3\xB5",
    "\xC9\xC8", "\xB1\xA6\xBD\xA3", "\xEE\xF8\xBC\xD7",
    "\xD2\xC2\xB7\xFE",
};

constexpr const char* kRatingNames[] = {
    "\xB5\xD8\xCF\xC2", "C", "B", "A", "S",
};

constexpr const char* kClassNames[] = {
    "\xC8\xBA\xD0\xDB",             "\xD3\xA2\xD0\xDB",
    "\xB0\xD4\xCD\xF5",             "\xC7\xE1\xB2\xBD\xB1\xF8",
    "\xD6\xD8\xB2\xBD\xB1\xF8",     "\xBD\xFC\xCE\xC0\xB1\xF8",
    "\xB9\xAD\xB1\xF8",             "\xE5\xF3\xB1\xF8",
    "\xC1\xAC\xE5\xF3\xB1\xF8",     "\xC7\xE1\xC6\xEF\xB1\xF8",
    "\xD6\xD8\xC6\xEF\xB1\xF8",     "\xC7\xD7\xCE\xC0\xB6\xD3",
    "\xB9\xAD\xC6\xEF\xB1\xF8",     "\xE5\xF3\xC6\xEF\xB1\xF8",
    "\xC1\xAC\xE5\xF3\xC6\xEF\xB1\xF8", "\xC7\xE1\xC5\xDA\xB3\xB5",
    "\xD6\xD8\xC5\xDA\xB3\xB5",     "\xC5\xF9\xF6\xA8\xB3\xB5",
    "\xCE\xE4\xCA\xF5\xBC\xD2",     "\xC8\xAD\xCA\xBF",
    "\xC8\xAD\xCA\xA5",             "\xD4\xF4\xB1\xF8",
    "\xD2\xE5\xD4\xF4",             "\xBA\xC0\xBD\xDC",
    "\xB2\xDF\xCA\xBF",             "\xB2\xCE\xC4\xB1",
    "\xBE\xFC\xCA\xA6",             "\xB7\xE7\xCB\xAE\xCA\xBF",
    "\xB7\xBD\xCA\xF5\xCA\xBF",     "\xCF\xC9\xCA\xF5\xCA\xBF",
    "\xB5\xC0\xCA\xBF",             "\xBB\xC3\xCA\xF5\xCA\xBF",
    "\xD1\xFD\xCA\xF5\xCA\xBF",     "\xC6\xEF\xC2\xED\xB2\xDF\xCA\xBF",
    "\xC6\xEF\xC2\xED\xB2\xCE\xC4\xB1", "\xC6\xEF\xC2\xED\xBE\xFC\xCA\xA6",
    "\xCE\xE8\xC4\xEF",             "\xCE\xE8\xBC\xA7",
    "\xCE\xD7\xC5\xAE",             "\xCE\xF7\xC1\xB9\xC6\xEF\xB1\xF8",
    "\xBB\xC6\xBD\xED\xBE\xFC",     "\xBA\xA3\xB5\xC1",
    "\xD1\xB1\xD0\xDC\xCA\xA6",     "\xD1\xB1\xBB\xA2\xCA\xA6",
    "\xB6\xBC\xB6\xBD",             "\xD6\xE4\xCA\xF5\xCA\xBF",
    "\xCF\xC9\xC8\xCB",             "\xEA\xA2\xD6\xD8\xB6\xD3",
    "\xC1\xB8\xB2\xDD\xB6\xD3",     "\xC4\xBE\xC8\xCB",
    "\xCD\xC1\xC5\xBC",             "\xBB\xCA\xB5\xDB",
    "\xB0\xD9\xD0\xD5",
};

void* __stdcall default_get_dlg_item(
    void* dialog, std::int32_t id) noexcept {
  return static_cast<void*>(::GetDlgItem(static_cast<HWND>(dialog), id));
}

std::uint32_t __stdcall default_set_dlg_item_text(
    void* dialog, std::int32_t id, const char* text) noexcept {
  return ::SetDlgItemTextA(static_cast<HWND>(dialog), id, text);
}

std::uint32_t __stdcall default_set_dlg_item_int(
    void* dialog, std::int32_t id, std::uint32_t value,
    std::int32_t signed_value) noexcept {
  return ::SetDlgItemInt(static_cast<HWND>(dialog), id, value, signed_value);
}

std::uint8_t __fastcall default_record_byte_02(
    const void* record, void*, std::int32_t index) noexcept {
  return record_indexed_byte_02(
      static_cast<const std::uint8_t*>(record), index);
}

std::uint8_t __fastcall default_record_byte_09(
    const void* record, void*, std::int32_t index) noexcept {
  return record_indexed_byte_09(
      static_cast<const std::uint8_t*>(record), index);
}

void __cdecl default_format_description(
    char* output, std::uint32_t class_index) noexcept {
  if (class_index >= 0x35U) return;
  get_lzss_read_at_entry()(
      fixed_owned_handle_4ae4bc(), nullptr,
      static_cast<std::int32_t>(kDescriptionFirstRecord + class_index) *
          kDescriptionRecordSize,
      output, kDescriptionRecordSize);
  output[kDescriptionRecordSize] = '\0';
}

std::uint8_t __fastcall default_first_byte(
    const void* record, void*) noexcept {
  return first_byte_40b8b0(static_cast<const std::uint8_t*>(record));
}

std::uint8_t __fastcall default_hit_shape(
    const void* record, void*) noexcept {
  return field_u8_44f9a0(record);
}

std::uint16_t __fastcall default_identify_unit(
    const void* record, void*) noexcept {
  return record_word_mask_0fff(static_cast<const std::uint8_t*>(record));
}

std::uint8_t __fastcall default_action_icon(
    const void* record, void*) noexcept {
  return unit_action_icon_406947(record, nullptr);
}

std::uint8_t __fastcall default_find_unit(
    const std::uint16_t* record, void*) noexcept {
  return find_unit_by_record_identity_477adc(record, nullptr);
}

bool __cdecl default_mode_is_three() noexcept {
  return global_byte_4ac63c_equals_3_40b922();
}

std::uint8_t __fastcall default_unit_state(
    const void* unit, void*) noexcept {
  return byte_if_at_most_three_43fc1a(unit);
}

void* __fastcall default_reset_resource(void* resource) noexcept {
  return clear_first_u32_and_return_4032b0(resource);
}

bool __fastcall default_open_resource(
    void* resource, void*, const char* path) noexcept {
  return read_lzss_resource_41fb35(resource, path);
}

std::uint32_t __fastcall default_decode_resource(
    void* resource, void*, std::int32_t index, void* output) noexcept {
  return decompress_lzss_resource_41fc89(
      resource, index, static_cast<std::uint8_t*>(output));
}

std::uint32_t __fastcall default_close_resource(
    std::uint32_t* resource) noexcept {
  return close_owned_handle_4192c5(resource);
}

std::uint32_t __fastcall default_destroy_resource(
    std::uint32_t* resource) noexcept {
  return destroy_action_record_4032d0(resource);
}

void* __cdecl default_movement_overlay(
    std::uint32_t unit_index) noexcept {
  using Entry = void* (__cdecl*)(std::uint32_t) noexcept;
  return reinterpret_cast<Entry>(
      static_cast<std::uintptr_t>(0x0043E572U))(unit_index);
}

std::uint32_t __fastcall default_container(
    void* object, void*, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  return container_extent_pointer_47fa40(
      object, offset, first_index, count);
}

void __cdecl default_select_surface(std::int32_t index) noexcept {
  select_surface_draw_base_47cae3(index);
}

void __cdecl default_set_surface_mode(std::uint32_t mode) noexcept {
  set_selected_surface_mode_47d1ca(mode);
}

void __cdecl default_configure_surface(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  configure_selected_primary_surface_47d1f1(state, color, tail_color);
}

void __cdecl default_draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  draw_surface_bitmap_47e09b(x, y, width, height, bitmap);
}

std::uint32_t __cdecl default_global_value(
    std::uint32_t native_address) noexcept {
  return *reinterpret_cast<const volatile std::uint32_t*>(native_address);
}

void* __cdecl default_unit_icon_window() noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      *reinterpret_cast<const volatile std::uint32_t*>(
          kUnitIconWindowAddress)));
}

void* __cdecl default_hit_area_window() noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      *reinterpret_cast<const volatile std::uint32_t*>(
          kHitAreaWindowAddress)));
}

void* __stdcall default_set_parent(void* child, void* parent) noexcept {
  return static_cast<void*>(
      ::SetParent(static_cast<HWND>(child), static_cast<HWND>(parent)));
}

std::int32_t __stdcall default_set_window_pos(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept {
  return ::SetWindowPos(static_cast<HWND>(window),
                        static_cast<HWND>(insert_after), x, y, width,
                        height, flags);
}

std::int32_t __stdcall default_move_window(
    void* window, std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t repaint) noexcept {
  return ::MoveWindow(static_cast<HWND>(window), x, y, width, height,
                      repaint);
}

std::int32_t __stdcall default_show_window(
    void* window, std::int32_t command) noexcept {
  return ::ShowWindow(static_cast<HWND>(window), command);
}

std::int32_t __cdecl default_client_rect_in_parent(
    void* window, ActionTerrainRectangle* rectangle) noexcept {
  HWND const hwnd = static_cast<HWND>(window);
  HWND const parent = ::GetParent(hwnd);
  POINT point{0, 0};
  std::int32_t result = 1;
  result *= ::ClientToScreen(hwnd, &point);
  result *= ::ScreenToClient(parent, &point);
  RECT native_rectangle{};
  const auto got_rectangle = ::GetClientRect(hwnd, &native_rectangle);
  rectangle->left = native_rectangle.left + point.x;
  rectangle->right = native_rectangle.right + point.x;
  rectangle->top = native_rectangle.top + point.y;
  rectangle->bottom = native_rectangle.bottom + point.y;
  return result * got_rectangle;
}

constexpr ActionTerrainPanelDependencies kDefaultDependencies = {
    &default_get_dlg_item,
    &default_set_dlg_item_text,
    &default_set_dlg_item_int,
    &default_record_byte_02,
    &default_record_byte_09,
    &default_format_description,
    &default_first_byte,
    &default_hit_shape,
    &default_identify_unit,
    &default_action_icon,
    &default_find_unit,
    &default_mode_is_three,
    &default_unit_state,
    &default_reset_resource,
    &default_open_resource,
    &default_decode_resource,
    &default_close_resource,
    &default_destroy_resource,
    &default_movement_overlay,
    &default_container,
    &default_select_surface,
    &default_set_surface_mode,
    &default_configure_surface,
    &default_draw_bitmap,
    &default_global_value,
    &default_unit_icon_window,
    &default_hit_area_window,
    &default_set_parent,
    &default_set_window_pos,
    &default_move_window,
    &default_show_window,
    &default_client_rect_in_parent,
};

ActionTerrainPanelDependencies dependencies = kDefaultDependencies;

const char* equipment_name(std::uint8_t index) noexcept {
  return index < sizeof(kEquipmentNames) / sizeof(kEquipmentNames[0])
      ? kEquipmentNames[index] : "--";
}

const char* rating_name(std::uint8_t index) noexcept {
  return index < sizeof(kRatingNames) / sizeof(kRatingNames[0])
      ? kRatingNames[index] : "";
}

const char* class_name(std::uint8_t index) noexcept {
  return index < sizeof(kClassNames) / sizeof(kClassNames[0])
      ? kClassNames[index] : "";
}

void center_control(ActionTerrainPanelDependencies& hooks, void* dialog,
                    std::int32_t control_id,
                    std::uint32_t width, std::uint32_t height) noexcept {
  ActionTerrainRectangle rectangle{};
  (void)hooks.client_rect_in_parent(
      hooks.get_dlg_item(dialog, control_id), &rectangle);
  const auto child_width = static_cast<std::int32_t>(width);
  const auto child_height = static_cast<std::int32_t>(height);
  const auto x = (rectangle.left - 2 + rectangle.right - child_width) / 2;
  const auto y = (rectangle.top - 2 + rectangle.bottom - child_height) / 2;
  (void)hooks.set_window_pos(
      hooks.get_dlg_item(dialog, control_id), nullptr, x, y,
      child_width + 2, child_height + 2, 0x0CU);
}

}  // namespace

ActionTerrainPanelDependencies&
action_terrain_panel_dependencies() noexcept {
  return dependencies;
}

void reset_action_terrain_panel_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall refresh_action_terrain_panel_477b62(
    void* action_record, void*, void* dialog) noexcept {
  auto& hooks = action_terrain_panel_dependencies();
  if (hooks.get_dlg_item(dialog, kPanelGateControl) == nullptr) return;

  const auto* const bytes = static_cast<const std::uint8_t*>(action_record);
  const auto class_index = bytes[0x2B];
  const auto* const class_record =
      reinterpret_cast<const std::uint8_t*>(
          static_cast<std::uintptr_t>(0x004ABFA0U)) +
      static_cast<std::size_t>(class_index) * 0x1BU;

  (void)hooks.set_dlg_item_text(
      dialog, kClassControl, class_name(class_index));

  std::uint32_t index = 0;
  for (; index < 7U; ++index) {
    if (hooks.record_byte_09(
            class_record, nullptr, static_cast<std::int32_t>(index * 2U)) !=
        0U) {
      (void)hooks.set_dlg_item_text(
          dialog, kEquippedControl, equipment_name(
              static_cast<std::uint8_t>(index)));
      break;
    }
  }
  if (index == 7U) {
    (void)hooks.set_dlg_item_text(dialog, kEquippedControl, "--");
  }

  for (index = 7U; index < 9U; ++index) {
    if (hooks.record_byte_09(
            class_record, nullptr, static_cast<std::int32_t>(index * 2U)) !=
        0U) {
      (void)hooks.set_dlg_item_text(
          dialog, kAuxiliaryControl, equipment_name(
              static_cast<std::uint8_t>(index)));
      break;
    }
  }
  if (index == 9U) {
    (void)hooks.set_dlg_item_text(dialog, kAuxiliaryControl, "--");
  }

  constexpr std::array<std::int32_t, 5> rating_indexes = {0, 2, 1, 3, 4};
  for (std::size_t rating = 0; rating < rating_indexes.size(); ++rating) {
    const auto value = hooks.record_byte_02(
        class_record, nullptr, rating_indexes[rating]);
    (void)hooks.set_dlg_item_text(
        dialog, kRatingControls[rating], rating_name(value));
  }

  (void)hooks.set_dlg_item_int(
      dialog, kMovementControl, hooks.first_byte(class_record, nullptr), 0);

  std::array<char, 204> description{};
  hooks.format_description(description.data(), class_index);
  (void)hooks.set_dlg_item_text(
      dialog, kPanelGateControl, description.data());

  (void)hooks.identify_unit(action_record, nullptr);
  std::uint32_t action_image = hooks.action_icon(action_record, nullptr);
  const auto unit_index = hooks.find_unit(
      static_cast<const std::uint16_t*>(action_record), nullptr);
  if (action_image < 0x22U) {
    if (!hooks.mode_is_three() || unit_index > 0x72U) {
      action_image *= 3U;
    } else {
      const auto* const unit = differential_unit_record_4b2c50(unit_index);
      auto state = hooks.unit_state(unit, nullptr);
      state = state < 3U ? hooks.unit_state(unit, nullptr) : 2U;
      action_image = action_image * 3U + state;
    }
  } else {
    action_image += 0x44U;
  }

  std::array<std::uint32_t, 65> resource{};
  hooks.reset_resource(resource.data());
  const std::uint8_t* hit_area_overlay = nullptr;
  void* icon_bitmap = nullptr;
  if (!hooks.mode_is_three() || unit_index > 0x72U) {
    (void)hooks.open_resource(resource.data(), nullptr, kMovementResource);
    icon_bitmap = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
        hooks.container(reinterpret_cast<void*>(
                            static_cast<std::uintptr_t>(0x004AE4C8U)),
                        nullptr, 0x6900U, 0U, 4U)));
    (void)hooks.decode_resource(
        resource.data(), nullptr, static_cast<std::int32_t>(action_image),
        icon_bitmap);
    hit_area_overlay = reinterpret_cast<const std::uint8_t*>(
        static_cast<std::uintptr_t>(hooks.container(
            reinterpret_cast<void*>(
                static_cast<std::uintptr_t>(0x004AE4C8U)),
            nullptr, 0x9F00U, 0U, 4U)));
    (void)hooks.close_resource(resource.data());
  } else {
    hit_area_overlay = static_cast<const std::uint8_t*>(
        hooks.movement_overlay(unit_index));
  }

  hooks.select_surface(2);
  hooks.set_surface_mode(7U);
  hooks.configure_surface(4U, 0x12U, 0U);
  const auto icon_width = hooks.global_value(kDefaultIconWidthAddress);
  const auto icon_height = hooks.global_value(kDefaultIconHeightAddress);
  auto* const icon_surface = reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(hooks.container(
          reinterpret_cast<void*>(
              static_cast<std::uintptr_t>(0x004AEB50U)),
          nullptr, 0x18DC0U, 0U, 4U)));
  hooks.draw_bitmap(0, 0, icon_width, static_cast<std::int32_t>(icon_height),
                    icon_surface);
  hooks.draw_bitmap(0, 0, icon_width, static_cast<std::int32_t>(icon_height),
                    hit_area_overlay);

  void* const unit_icon_window = hooks.unit_icon_window();
  (void)hooks.set_parent(
      unit_icon_window, hooks.get_dlg_item(dialog, kIconControl));
  center_control(hooks, dialog, kIconControl, icon_width, icon_height);
  (void)hooks.move_window(unit_icon_window, 0, 0,
                          static_cast<std::int32_t>(icon_width),
                          static_cast<std::int32_t>(icon_height), 0);
  (void)hooks.show_window(unit_icon_window, 5);

  const auto hit_shape = hooks.hit_shape(class_record, nullptr);
  (void)hooks.open_resource(resource.data(), nullptr, kHitAreaResource);
  (void)hooks.decode_resource(
      resource.data(), nullptr, hit_shape,
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004B0A18U)));
  (void)hooks.close_resource(resource.data());

  void* const hit_area_window = hooks.hit_area_window();
  (void)hooks.show_window(hit_area_window, 0);
  hooks.select_surface(0x11);
  hooks.set_surface_mode(7U);
  hooks.configure_surface(0U, 0U, 0U);
  const auto hit_width = hooks.global_value(kHitAreaWidthAddress);
  const auto hit_height = hooks.global_value(kHitAreaHeightAddress);
  hooks.draw_bitmap(
      0, 0, hit_width, static_cast<std::int32_t>(hit_height),
      reinterpret_cast<const std::uint8_t*>(
          static_cast<std::uintptr_t>(0x004B0A18U)));

  center_control(hooks, dialog, kHitAreaControl, hit_width, hit_height);
  (void)hooks.set_parent(
      hit_area_window, hooks.get_dlg_item(dialog, kHitAreaControl));
  (void)hooks.move_window(hit_area_window, 0, 0,
                          static_cast<std::int32_t>(hit_width),
                          static_cast<std::int32_t>(hit_height), 0);
  (void)hooks.show_window(hit_area_window, 5);

  hooks.select_surface(0);
  (void)hooks.destroy_resource(resource.data());
}

}  // namespace caocao::native
