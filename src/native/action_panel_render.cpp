#include <caocao/native/action_panel_render.hpp>

#include <caocao/native/action_attack_image_preview.hpp>
#include <caocao/native/action_map_refresh.hpp>
#include <caocao/native/action_restore_sequence.hpp>
#include <caocao/native/action_special_image_preview.hpp>
#include <caocao/native/action_unit_selection.hpp>
#include <caocao/native/action_unit_message.hpp>
#include <caocao/native/action_unit_frame_animation.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/map_camera_alignment.hpp>

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kUnitRecords = 0x004B2C50U;
constexpr std::uintptr_t kMapState = 0x004B4250U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;

std::uint8_t __fastcall default_record_state(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u8_43e320(record);
}

std::uintptr_t __fastcall default_coordinates(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return pointer_offset_403360(record);
}

void __fastcall default_store_state(
    void* record, void* unused_edx, std::uint32_t value) noexcept {
  (void)unused_edx;
  set_record_byte_0f(static_cast<std::uint8_t*>(record), value);
}

void __fastcall default_follow_unit(
    void* object, void* unused_edx, std::uint8_t x, std::uint8_t y,
    std::uint32_t unit) noexcept {
  (void)unused_edx;
  follow_map_unit_455123(object, nullptr, x, y, unit);
}

void __fastcall default_refresh_map(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  refresh_action_map_43fcc9(record, nullptr);
}

const ActionPanelRenderDependencies kDefaultDependencies = {
    &preview_action_attack_image_403b8f,
    &default_record_state,
    &select_unit_action_image_435829,
    &preview_action_special_image_403d85,
    &default_store_state,
    &default_coordinates,
    &default_follow_unit,
    &random_less_than_47fb32,
    &format_action_unit_message_40c02f,
    &default_refresh_map,
    &apply_restored_unit_action_45965d,
    &animate_action_unit_frames_4044e9,
};

ActionPanelRenderDependencies dependencies = kDefaultDependencies;

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  const auto* const bytes = static_cast<const std::uint8_t*>(object) + offset;
  return static_cast<std::uint32_t>(bytes[0]) |
      (static_cast<std::uint32_t>(bytes[1]) << 8U) |
      (static_cast<std::uint32_t>(bytes[2]) << 16U) |
      (static_cast<std::uint32_t>(bytes[3]) << 24U);
}

}  // namespace

ActionPanelRenderDependencies& action_panel_render_dependencies() noexcept {
  return dependencies;
}

void reset_action_panel_render_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall render_action_panel_405744(
    void* receiver, void* unused_edx) noexcept {
  (void)unused_edx;
  auto& hooks = action_panel_render_dependencies();
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  bytes[1] = bytes[0x10];

  hooks.attack_preview_403b8f(receiver, nullptr);
  auto* const selected_record = reinterpret_cast<std::uint8_t*>(
      kUnitRecords + static_cast<std::uint32_t>(bytes[1]) *
          kUnitRecordStride);
  const auto state = hooks.record_state_43e320(selected_record, nullptr);
  hooks.select_unit_435829(bytes[1], bytes[0]);
  hooks.special_preview_403d85(receiver, nullptr, 0U);
  hooks.store_record_byte_406670(selected_record, nullptr, state);
  hooks.select_unit_435829(bytes[1], 0xFFU);

  const auto target_record = reinterpret_cast<const void*>(
      load_u32(receiver, 0x0CU));
  const auto coordinate_pointer = hooks.coordinates_403360(
      target_record, nullptr);
  const auto* const coordinates = reinterpret_cast<const std::uint8_t*>(
      coordinate_pointer);
  hooks.follow_unit_455123(
      reinterpret_cast<void*>(kMapState), nullptr, coordinates[0],
      coordinates[1], bytes[1]);

  if (load_u32(receiver, 0x604U) != 0U &&
      hooks.random_47fb32(0x19U) != 0U) {
    const auto unit = load_u32(receiver, 0x04U);
    std::array<std::uint8_t, 0xCC> text{};
    hooks.format_text_40c02f(text.data(), unit);
    hooks.refresh_map_43fcc9(target_record, nullptr);
    hooks.restore_unit_45965d(text.data(), unit);
  }
  hooks.finish_4044e9(receiver, nullptr);
}

}  // namespace caocao::native
