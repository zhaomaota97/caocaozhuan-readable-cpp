#include <caocao/native/battle_status_action_list.hpp>

#include <caocao/native/action_dialog_runtime.hpp>
#include <caocao/native/action_equipment_panel.hpp>
#include <caocao/native/action_list.hpp>
#include <caocao/native/action_records.hpp>
#include <caocao/native/action_record_variant.hpp>
#include <caocao/native/action_candidates.hpp>
#include <caocao/native/battle_status_window_layout.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/native_forwarders.hpp>
#include <caocao/native/record_validation.hpp>
#include <caocao/native/tile_lookup.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {

namespace {

constexpr std::uintptr_t kClassRecordBase = 0x004a1b68U;
constexpr std::uintptr_t kCandidateRecordBase = 0x004af4c0U;
constexpr std::uintptr_t kUnitRecordBase = 0x004b2c50U;
constexpr std::uint32_t kClassRecordStride = 0x48U;
constexpr std::uint32_t kCandidateRecordStride = 0x46U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kCandidateCount = 0x44U;
constexpr std::int32_t kActionTextItem = 0x03ea;
constexpr std::int32_t kActionListFirstItem = 0x05cd;
constexpr std::int32_t kActionListSecondItem = 0x0564;

template <typename T>
T read_field(const void* object, std::size_t offset) noexcept {
  T value{};
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void* fixed_object(std::uintptr_t address) noexcept {
  return reinterpret_cast<void*>(address);
}

const void* class_record(std::uint32_t action_index) noexcept {
  return fixed_object(kClassRecordBase +
                      static_cast<std::uintptr_t>(action_index) *
                          kClassRecordStride);
}

const void* unit_record(std::uint8_t unit_index) noexcept {
  return fixed_object(kUnitRecordBase +
                      static_cast<std::uintptr_t>(unit_index) *
                          kUnitRecordStride);
}

const void* candidate_record(std::uint8_t slot) noexcept {
  return fixed_object(kCandidateRecordBase +
                      static_cast<std::uintptr_t>(slot) *
                          kCandidateRecordStride);
}

std::uint8_t __fastcall default_action_class(
    const void* record, void* unused_edx) noexcept {
  return action_record_class(record, unused_edx);
}

std::uint32_t __fastcall default_unit_action_index(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return read_field<std::uint32_t>(record, 0U);
}

std::uint32_t __fastcall default_validate_class_record(
    void* record, void* unused_edx, std::int32_t marker) noexcept {
  return record_has_marker(record, unused_edx, marker);
}

const std::uint8_t* __fastcall default_unit_coordinates(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return static_cast<const std::uint8_t*>(record) + 6U;
}

const std::uint8_t* __cdecl default_neighbor_coordinates(
    const std::uint8_t* coordinates, std::uint32_t direction) noexcept {
  return action_neighbor_coordinates(coordinates, direction);
}

std::uint8_t __fastcall default_class_limit(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return record_byte_2c(static_cast<const std::uint8_t*>(record));
}

void __fastcall default_append_action(
    void* receiver, void* unused_edx, std::uint32_t action_index,
    const void* action_record_value) noexcept {
  (void)insert_action_request(receiver, unused_edx, action_index,
                              action_record_value);
}

std::uint8_t* __fastcall default_selected_action_text(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return copy_selected_record_nondigits(
      static_cast<const std::uint32_t*>(record));
}

void __fastcall default_dispatch_action(
    void* receiver, void* unused_edx, std::uint32_t value,
    std::uint32_t preserve_value) noexcept {
  (void)unused_edx;
  store_and_dispatch(receiver, value, preserve_value);
}

std::uint32_t __fastcall default_score_limit(
    const void* record, void* unused_edx) noexcept {
  return action_score_limit_250(record, unused_edx);
}

std::uint32_t __fastcall default_unit_field_14(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return read_field<std::uint32_t>(record, 0x14U);
}

void __fastcall default_store_three(
    void* destination, void* unused_edx, std::uint32_t first,
    std::uint32_t second, std::uint32_t third) noexcept {
  (void)unused_edx;
  auto* const output = static_cast<std::uint8_t*>(destination);
  std::memcpy(output, &first, sizeof(first));
  std::memcpy(output + 4U, &second, sizeof(second));
  std::memcpy(output + 8U, &third, sizeof(third));
}

std::intptr_t __stdcall default_send_list_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return ::SendMessageA(static_cast<HWND>(window), message, wparam, lparam);
}

std::int32_t __stdcall default_set_dialog_text(
    void* dialog, std::int32_t item, const char* text) noexcept {
  return ::SetDlgItemTextA(static_cast<HWND>(dialog), item, text);
}

void* __stdcall default_get_dialog_item(
    void* dialog, std::int32_t item) noexcept {
  return ::GetDlgItem(static_cast<HWND>(dialog), item);
}

std::int32_t __stdcall default_get_window_rectangle(
    void* window, BattleStatusActionRectangle* rectangle) noexcept {
  return ::GetWindowRect(static_cast<HWND>(window),
                         reinterpret_cast<RECT*>(rectangle));
}

std::int32_t __stdcall default_screen_to_client(
    void* window, BattleStatusActionPoint* point) noexcept {
  return ::ScreenToClient(static_cast<HWND>(window),
                          reinterpret_cast<POINT*>(point));
}

std::int32_t __stdcall default_set_window_position(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept {
  return ::SetWindowPos(static_cast<HWND>(window),
                        static_cast<HWND>(insert_after), x, y, width, height,
                        flags);
}

const BattleStatusActionListDependencies kDefaultDependencies = {
    &default_action_class,
    &default_unit_action_index,
    &default_validate_class_record,
    &default_unit_coordinates,
    &default_neighbor_coordinates,
    &copy_record_prefix,
    &action_occupant_at_tile,
    &action_equipment_slot_byte,
    &default_class_limit,
    &default_append_action,
    &default_dispatch_action,
    &default_selected_action_text,
    &default_score_limit,
    &default_unit_field_14,
    &default_store_three,
    &layout_battle_status_window,
    &default_send_list_message,
    &assign_action_layout_array,
    &refresh_combat_status_columns,
    &default_set_dialog_text,
    &default_get_dialog_item,
    &default_get_window_rectangle,
    &default_screen_to_client,
    &default_set_window_position,
};

BattleStatusActionListDependencies dependencies = kDefaultDependencies;

void move_status_item(void* dialog, std::int32_t item,
                      std::int32_t width_delta,
                      const BattleStatusActionListDependencies& hooks) noexcept {
  void* child = hooks.get_dialog_item(dialog, item);
  BattleStatusActionRectangle rectangle{};
  (void)hooks.get_window_rectangle(child, &rectangle);
  BattleStatusActionPoint point{rectangle.left, rectangle.top};
  (void)hooks.screen_to_client(dialog, &point);
  child = hooks.get_dialog_item(dialog, item);
  (void)hooks.set_window_position(
      child, nullptr,
      static_cast<std::int32_t>(
          static_cast<std::uint32_t>(point.x) +
          static_cast<std::uint32_t>(width_delta)),
      point.y, 0, 0, 0x000dU);
}

}  // namespace

BattleStatusActionListDependencies&
battle_status_action_list_dependencies() noexcept {
  return dependencies;
}

void reset_battle_status_action_list_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall refresh_battle_status_action_list(
    void* receiver, void* unused_edx) noexcept {
  (void)unused_edx;
  auto& hooks = dependencies;
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  void* const list_window = read_field<void*>(receiver, 0x10U);
  void* const unit = read_field<void*>(receiver, 0x50U);
  void* const dialog = read_field<void*>(receiver, 0x0cU);

  if (bytes[0x14U] == 0U) {
    const std::array<std::uint32_t, 4> layout{0U, 1U, 2U, 3U};
    hooks.assign_layout(receiver, nullptr, 3U, layout.data());
    hooks.refresh_columns(receiver, nullptr);
  } else {
    (void)hooks.send_list_message(list_window, 0x1009U, 0U, 0);
  }

  const auto selected_class = hooks.action_class(unit, nullptr);
  std::array<std::uint32_t, kCandidateCount> included{};
  std::uint8_t added_count = 0;

  const auto selected_action_index = hooks.unit_action_index(unit, nullptr);
  if (hooks.validate_class_record(
          const_cast<void*>(class_record(selected_action_index)), nullptr,
          0x33) != 0U) {
    const auto* source = hooks.unit_coordinates(unit, nullptr);
    const std::array<std::uint8_t, 2> origin{source[0], source[1]};
    std::array<std::uint8_t, 2> coordinates{};
    for (std::uint8_t direction = 0; direction < 4U; ++direction) {
      const auto* neighbor = hooks.neighbor_coordinates(
          origin.data(), direction);
      (void)hooks.copy_coordinates(coordinates.data(), neighbor);
      if (coordinates[0] == 0xffU) continue;
      const auto occupant = hooks.tile_occupant(coordinates.data());
      if (occupant == 0xffU) continue;

      void* const occupant_unit = const_cast<void*>(unit_record(occupant));
      for (std::uint8_t slot = 0; slot < kCandidateCount; ++slot) {
        const auto occupied_class = hooks.action_class(occupant_unit, nullptr);
        const auto occupied_value = hooks.slot_byte(
            candidate_record(slot), nullptr, occupied_class);
        if (static_cast<std::uint8_t>(occupied_value) == 0U) continue;

        const auto repeated_class = hooks.action_class(occupant_unit, nullptr);
        const auto repeated_value = static_cast<std::uint8_t>(hooks.slot_byte(
            candidate_record(slot), nullptr, repeated_class));
        const auto occupant_action_index = hooks.unit_action_index(
            occupant_unit, nullptr);
        const auto limit = hooks.class_limit(
            class_record(occupant_action_index), nullptr);
        if (repeated_value <= limit) included[slot] = 1U;
      }
    }
  }

  for (std::uint8_t slot = 0; slot < kCandidateCount; ++slot) {
    const auto selected_value = hooks.slot_byte(
        candidate_record(slot), nullptr, selected_class);
    if (static_cast<std::uint8_t>(selected_value) != 0U) {
      const auto repeated_value = static_cast<std::uint8_t>(hooks.slot_byte(
          candidate_record(slot), nullptr, selected_class));
      const auto current_action_index = hooks.unit_action_index(unit, nullptr);
      const auto limit = hooks.class_limit(
          class_record(current_action_index), nullptr);
      if (repeated_value <= limit) included[slot] = 1U;
    }
    if (included[slot] != 0U) {
      const auto action_index = added_count;
      ++added_count;
      hooks.append_action(receiver, nullptr, action_index,
                          reinterpret_cast<const void*>(
                              static_cast<std::uintptr_t>(slot)));
    }
  }

  hooks.dispatch_action(receiver, nullptr, 0U, 0U);
  const auto* const action_text = hooks.selected_action_text(unit, nullptr);
  (void)hooks.set_dialog_text(dialog, kActionTextItem,
                              reinterpret_cast<const char*>(action_text));

  const auto current_action_index = hooks.unit_action_index(unit, nullptr);
  const auto score = hooks.score_limit(
      class_record(current_action_index), nullptr);
  const auto first = hooks.unit_field_14(unit, nullptr);
  const auto second = hooks.unit_field_14(unit, nullptr);
  hooks.store_three(static_cast<std::uint8_t*>(receiver) + 0x54U, nullptr,
                    second, first, score);

  const auto layout_result = hooks.layout(unit, dialog, list_window);
  const auto width_delta = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(layout_result));
  move_status_item(dialog, kActionListFirstItem, width_delta, hooks);
  move_status_item(dialog, kActionListSecondItem, width_delta, hooks);
}

}  // namespace caocao::native
