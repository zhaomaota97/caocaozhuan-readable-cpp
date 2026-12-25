#include <caocao/native/prepare_action_choice_presentation.hpp>

#include <caocao/native/action_dispatch_helpers.hpp>
#include <caocao/native/action_form_tile.hpp>
#include <caocao/native/action_list.hpp>
#include <caocao/native/action_record_operations.hpp>
#include <caocao/native/action_sound_dispatch.hpp>
#include <caocao/native/action_unit_card_draw.hpp>
#include <caocao/native/action_value_display.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/map_camera_alignment.hpp>
#include <caocao/native/record_validation.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/scene_group_record_addition.hpp>
#include <caocao/native/scene_lifecycle_members.hpp>
#include <caocao/native/scene_render_loop.hpp>
#include <caocao/native/scene_resource_loading.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/startup_allocation_layout.hpp>
#include <caocao/native/tile_lookup.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/unit_order_sort.hpp>
#include <caocao/native/unit_sprite_render.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kSceneState = 0x004B3D08U;
constexpr std::uintptr_t kActionRegion = 0x004B4250U;
constexpr std::uintptr_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uintptr_t kActionRecordBase = 0x004A1B68U;
constexpr std::uintptr_t kTimingState = 0x004B1B18U;
constexpr std::uintptr_t kImageContainer = 0x004AE4C8U;
constexpr std::uintptr_t kSceneImage = 0x004917B0U;
constexpr std::uintptr_t kConfigurationState = 0x004B0770U;
constexpr std::uintptr_t kActionSoundState = 0x00497750U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kActionRecordStride = 0x48U;

void* fixed_pointer(std::uintptr_t address) noexcept {
  return reinterpret_cast<void*>(address);
}

const void* fixed_const_pointer(std::uintptr_t address) noexcept {
  return reinterpret_cast<const void*>(address);
}

template <typename T>
T load_value(const void* object, std::size_t offset) noexcept {
  T value{};
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::uint32_t signed_bits(std::int32_t value) noexcept {
  std::uint32_t bits = 0U;
  std::memcpy(&bits, &value, sizeof(bits));
  return bits;
}

std::int32_t as_signed(std::uint32_t value) noexcept {
  std::int32_t signed_value = 0;
  std::memcpy(&signed_value, &value, sizeof(signed_value));
  return signed_value;
}

void* unit_record(std::uint8_t action) noexcept {
  return fixed_pointer(kUnitRecordBase +
                       static_cast<std::uint32_t>(action) * kUnitRecordStride);
}

void* action_record(std::uint32_t action_class) noexcept {
  return fixed_pointer(kActionRecordBase +
                       action_class * kActionRecordStride);
}

std::uint8_t __fastcall default_scene_frame_counter(
    const void* scene, void*) noexcept {
  return static_cast<const std::uint8_t*>(scene)[5U];
}

void __fastcall default_advance_scene_frame(void* scene, void*) noexcept {
  increment_record_byte_05_mod8(static_cast<std::uint8_t*>(scene));
}

void __fastcall default_refresh_action_region(void* map, void*) noexcept {
  refresh_map_region_default_refresh_map(map, nullptr);
}

void __fastcall default_select_action(
    void* map, void*, std::uint32_t unit, std::uint32_t mode) noexcept {
  align_camera_to_unit(map, nullptr, unit, mode);
}

void __cdecl default_add_direction_indicator(
    std::uint32_t indicator, std::uint8_t action) noexcept {
  apply_action_direction(indicator, action);
}

void __cdecl default_add_property_indicator(
    std::uint32_t indicator, std::uint8_t action) noexcept {
  apply_action_properties(indicator, action);
}

std::uint32_t __fastcall default_action_metric(
    const void* record, void*) noexcept {
  return field_u32_invoke_slot_5(record);
}

void __fastcall default_clear_action_status(
    void* record, void*, std::uint32_t mask) noexcept {
  clear_record_bits_0d(static_cast<std::uint8_t*>(record), mask);
}

std::uint32_t __fastcall default_acquire_image_handle(
    void* container, void*, std::uint32_t offset, std::uint32_t first,
    std::uint32_t count) noexcept {
  return container_extent_pointer(container, offset, first, count);
}

void __fastcall destroy_resource_scene(void* scene, void*) noexcept {
  destroy_scene_members(scene, nullptr);
}

void* __fastcall initialize_resource_record(
    SceneResourceRecord* record, void*) noexcept {
  return clear_first_u32_and_return(record);
}

std::uint32_t __fastcall open_resource(
    SceneResourceRecord* record, void*, const char* path) noexcept {
  return read_lzss_resource(record, path) ? 1U : 0U;
}

std::uint32_t __fastcall decode_resource(
    SceneResourceRecord* record, void*, std::uint32_t index,
    std::uint32_t output) noexcept {
  return decompress_lzss_resource(
      record, static_cast<std::int32_t>(index),
      reinterpret_cast<std::uint8_t*>(
          static_cast<std::uintptr_t>(output)));
}

std::uint32_t __fastcall close_resource(
    SceneResourceRecord* record, void*) noexcept {
  return close_owned_handle(reinterpret_cast<std::uint32_t*>(record));
}

std::uint32_t __fastcall initialize_resource_layout(
    void* scene, void*, const void* output) noexcept {
  return initialize_allocation_layout(scene, output);
}

void __fastcall destroy_resource_record(
    SceneResourceRecord* record, void*) noexcept {
  (void)destroy_action_record(reinterpret_cast<std::uint32_t*>(record));
}

constexpr SceneResourceLoadDependencies kResourceDependencies = {
    &destroy_resource_scene,
    &initialize_resource_record,
    &open_resource,
    &decode_resource,
    &close_resource,
    &initialize_resource_layout,
    &destroy_resource_record,
};

void __fastcall default_load_action_image(
    void* image, void*, const char* resource, std::uint32_t index,
    std::uint32_t handle, std::uint32_t limit) noexcept {
  (void)load_scene_resource(image, resource, index, handle, limit,
                            kResourceDependencies);
}

std::uint32_t __fastcall default_image_available(
    const void* image, void*, std::uint8_t action) noexcept {
  return add_single_scene_group_record(
      const_cast<void*>(image), action,
      scene_group_record_addition_dependencies());
}

void __fastcall default_render_image(
    void* image, void*, std::uint32_t context,
    std::uint32_t finalize_presentation) noexcept {
  present_scene_render_loop(
      image, reinterpret_cast<void*>(static_cast<std::uintptr_t>(context)),
      finalize_presentation);
}

void __fastcall default_finalize_image(void* image, void*) noexcept {
  destroy_scene_members(image, nullptr);
}

std::uint16_t* __fastcall default_action_coordinates(
    const void* record, void*) noexcept {
  return reinterpret_cast<std::uint16_t*>(
      pointer_offset_default_coordinates(record));
}

std::uint64_t __cdecl default_tile_origin(
    std::uint16_t coordinates) noexcept {
  return tile_origin_pixels(coordinates);
}

void __cdecl default_camera_relative_coordinate(
    std::uint16_t* output, std::uint16_t coordinates) noexcept {
  (void)camera_relative_tile(output, coordinates);
}

void __cdecl default_retain_frame() noexcept {
  retain_render_frame();
}

void __cdecl default_draw_action_tile(
    std::uint32_t x, std::uint32_t y) noexcept {
  draw_action_form_tile(static_cast<std::int32_t>(x),
                        static_cast<std::int32_t>(y));
}

void __cdecl default_draw_unit_image(
    std::uint32_t x, std::uint32_t y, std::uint32_t action) noexcept {
  draw_map_unit(static_cast<std::int32_t>(x),
                static_cast<std::int32_t>(y), action);
}

void __cdecl default_release_frame() noexcept {
  release_render_frame();
}

void __cdecl default_draw_unit_card(
    std::uint32_t unit, std::uint32_t mode, std::int32_t attack,
    std::int32_t movement, std::uint32_t fifth, std::uint32_t sixth,
    std::uint32_t score, std::int32_t restore_source) noexcept {
  draw_action_unit_card(unit, mode, attack, movement, fifth, sixth, score,
                        restore_source);
}

void __fastcall default_cap_attack(
    void* record, void*, std::uint32_t limit) noexcept {
  action_record_apply_score_cap_500(
      static_cast<std::uint32_t*>(record), nullptr, limit);
}

std::uint32_t __fastcall default_movement_value(
    const void* record, void*) noexcept {
  return field_u32_default_width(record);
}

void __fastcall default_cap_movement(
    void* record, void*, std::uint32_t limit) noexcept {
  action_record_apply_score_cap(
      static_cast<std::uint32_t*>(record), nullptr, limit);
}

std::uint32_t __fastcall default_action_class(
    const void* record, void*) noexcept {
  return field_u32_invoke_slot_3(record);
}

std::uint32_t __fastcall default_has_marker(
    const void* record, void*, std::uint32_t marker) noexcept {
  return record_has_marker(const_cast<void*>(record), nullptr,
                           static_cast<std::int32_t>(marker));
}

std::uint32_t __fastcall default_unit_byte_5_is_zero(
    const void* record, void*) noexcept {
  return byte_is_zero(record);
}

std::uint8_t __fastcall default_configuration_binding(
    const void* configuration, void*, std::uint32_t value) noexcept {
  return record_key_binding(
      static_cast<const std::uint8_t*>(configuration), value);
}

std::uint32_t __fastcall default_dispatch_sound(
    void* state, void*, std::uint8_t sound, std::uint8_t action,
    std::int32_t zero, std::int32_t restart) noexcept {
  return dispatch_action_sound(state, nullptr, sound, action, zero, restart);
}

void __fastcall default_set_action_score(
    void* record, void*, std::uint32_t mode,
    std::int32_t score) noexcept {
  set_action_secondary_digit(record, nullptr, mode, score);
}

void __cdecl default_toggle_action_selection(
    std::uint32_t action) noexcept {
  toggle_action_selection(action);
}

constexpr ActionChoicePresentationDependencies kDefaultDependencies = {
    &sort_unit_order_by_position,
    &default_scene_frame_counter,
    &default_advance_scene_frame,
    &default_refresh_action_region,
    &default_select_action,
    &default_add_direction_indicator,
    &default_add_property_indicator,
    &default_action_metric,
    &default_clear_action_status,
    &default_acquire_image_handle,
    &default_load_action_image,
    &default_image_available,
    &default_render_image,
    &default_finalize_image,
    &default_action_coordinates,
    &default_tile_origin,
    &default_camera_relative_coordinate,
    &default_retain_frame,
    &default_draw_action_tile,
    &default_draw_unit_image,
    &default_release_frame,
    &set_timing_deadline_default_set_deadline,
    &wait_for_timing,
    &default_draw_unit_card,
    &default_cap_attack,
    &default_movement_value,
    &default_cap_movement,
    &default_action_class,
    &default_has_marker,
    &default_unit_byte_5_is_zero,
    &default_configuration_binding,
    &default_dispatch_sound,
    &default_set_action_score,
    &default_toggle_action_selection,
};

ActionChoicePresentationDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionChoicePresentationDependencies&
action_choice_presentation_dependencies() noexcept {
  return dependencies;
}

void reset_action_choice_presentation_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall prepare_action_choice_presentation(
    void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  auto& hooks = dependencies;
  auto* const bytes = static_cast<std::uint8_t*>(object);
  const auto restore_source = bytes[0x2CAU] == 0U ? 1U : 0U;

  hooks.sort_unit_order(object, nullptr);
  const auto scene_frame = static_cast<std::uint32_t>(
      hooks.scene_frame_counter(fixed_const_pointer(kSceneState), nullptr)) &
      0xFFU;
  if (scene_frame % 3U < 2U) {
    hooks.advance_scene_frame(fixed_pointer(kSceneState), nullptr);
    hooks.advance_scene_frame(fixed_pointer(kSceneState), nullptr);
  }
  hooks.refresh_action_region(fixed_pointer(kActionRegion), nullptr);

  for (std::uint8_t index = 0U; bytes[0x0DU + index] != 0xFFU; ++index) {
    const auto action = bytes[0x0DU + index];
    bytes[0x0CU] = action;
    hooks.select_action(fixed_pointer(kActionRegion), nullptr, action, 1U);

    const auto selector = bytes[0x255U + index];
    const auto attack_value = load_value<std::uint32_t>(
        object, 0x84U + static_cast<std::size_t>(index) * 4U);
    const auto height_value = load_value<std::uint32_t>(
        object, 0x88U + static_cast<std::size_t>(index) * 4U);
    std::uint8_t image = 0xFFU;
    switch (selector) {
      case 0x00U:
        image = attack_value == 0U ? 0x2DU : 0xFFU;
        break;
      case 0x60U:
        image = 0x27U;
        hooks.add_direction_indicator(0x1BU, action);
        break;
      case 0x61U:
        image = 0x28U;
        hooks.add_direction_indicator(0x1DU, action);
        break;
      case 0x62U:
        image = 0x29U;
        hooks.add_direction_indicator(0x17U, action);
        break;
      case 0x64U:
        image = 0x2AU;
        hooks.add_direction_indicator(0x19U, action);
        break;
      case 0x6FU:
        image = 0x2BU;
        hooks.add_direction_indicator(0x17U, action);
        hooks.add_direction_indicator(0x19U, action);
        hooks.add_direction_indicator(0x1BU, action);
        hooks.add_direction_indicator(0x1DU, action);
        break;
      case 0x70U:
        if (as_signed(attack_value) <
            as_signed(hooks.action_metric(unit_record(action), nullptr))) {
          image = 0x31U;
          hooks.add_property_indicator(0x21U, action);
        }
        break;
      case 0x71U:
        if (as_signed(attack_value) <
            as_signed(hooks.action_metric(unit_record(action), nullptr))) {
          image = 0x30U;
          hooks.add_property_indicator(0x1FU, action);
        }
        break;
      case 0x72U:
        if (as_signed(attack_value) <
            as_signed(hooks.action_metric(unit_record(action), nullptr))) {
          image = 0x32U;
          hooks.add_property_indicator(0x23U, action);
        }
        break;
      case 0x74U:
        if (as_signed(attack_value) <
            as_signed(hooks.action_metric(unit_record(action), nullptr))) {
          image = 0x33U;
          hooks.add_property_indicator(0x25U, action);
        }
        break;
      case 0xA0U:
        image = 0x22U;
        hooks.add_direction_indicator(0x35U, action);
        break;
      case 0xA1U:
        image = 0x23U;
        hooks.add_direction_indicator(0x37U, action);
        break;
      case 0xA2U:
        image = 0x24U;
        hooks.add_direction_indicator(0x31U, action);
        break;
      case 0xA4U:
        image = 0x25U;
        hooks.add_direction_indicator(0x33U, action);
        break;
      case 0xA8U:
        image = 0x2EU;
        hooks.add_direction_indicator(0x30U, action);
        break;
      case 0xAFU:
        image = 0x26U;
        hooks.add_direction_indicator(0x31U, action);
        hooks.add_direction_indicator(0x33U, action);
        hooks.add_direction_indicator(0x35U, action);
        hooks.add_direction_indicator(0x37U, action);
        break;
      case 0xB8U:
        image = 0x2CU;
        hooks.clear_action_status(unit_record(action), nullptr, 6U);
        break;
      case 0xBFU:
        image = 0x2CU;
        hooks.add_property_indicator(0x2EU, action);
        break;
      default:
        break;
    }

    if (image != 0xFFU) {
      const auto handle = hooks.acquire_image_handle(
          fixed_pointer(kImageContainer), nullptr, 0U, 0U, 4U);
      hooks.load_action_image(fixed_pointer(kSceneImage), nullptr, "MEFF.E5",
                              image, handle, 0x44C00U);
      if (hooks.image_available(fixed_const_pointer(kSceneImage), nullptr,
                                action) != 0U) {
        hooks.render_image(fixed_pointer(kSceneImage), nullptr, 0U, 1U);
      }
      hooks.finalize_image(fixed_pointer(kSceneImage), nullptr);

      const auto tile_coordinate = *hooks.action_coordinates(
          unit_record(action), nullptr);
      const auto pixels = hooks.tile_origin(tile_coordinate);
      std::uint16_t relative = 0U;
      const auto camera_coordinate = *hooks.action_coordinates(
          unit_record(action), nullptr);
      hooks.camera_relative_coordinate(&relative, camera_coordinate);
      hooks.retain_frame();
      hooks.draw_action_tile(relative & 0xFFU, (relative >> 8U) & 0xFFU);
      hooks.draw_unit_image(static_cast<std::uint32_t>(pixels),
                            static_cast<std::uint32_t>(pixels >> 32U), action);
      hooks.release_frame();
    }

    if (attack_value == 0U) {
      if (image != 0xFFU) {
        hooks.set_timing_deadline(fixed_pointer(kTimingState), nullptr, 8U);
        hooks.wait_for_timing();
      }
    } else {
      std::int32_t attack = 0;
      std::int32_t movement = 0;
      switch (bytes[0x00U]) {
        case 0x16U:
        case 0x2CU:
        case 0x2DU:
          attack = 0;
          movement = as_signed(attack_value);
          break;
        case 0x3EU:
          attack = as_signed(height_value);
          movement = as_signed(attack_value);
          break;
        default:
          attack = as_signed(attack_value);
          movement = 0;
          if (attack > as_signed(hooks.action_metric(
                           unit_record(action), nullptr))) {
            attack = as_signed(hooks.action_metric(
                unit_record(action), nullptr));
          }
          break;
      }

      const auto score = load_value<std::uint32_t>(
          object, 0x2D8U + static_cast<std::size_t>(index) * 4U);
      hooks.draw_unit_card(action, bytes[0x01U], attack, movement, 0U, 0U,
                           score, static_cast<std::int32_t>(restore_source));
      hooks.cap_attack(
          unit_record(action), nullptr,
          hooks.action_metric(unit_record(action), nullptr) -
              signed_bits(attack));
      hooks.cap_movement(
          unit_record(action), nullptr,
          hooks.movement_value(unit_record(action), nullptr) -
              signed_bits(movement));

      if (attack > 0 &&
          hooks.action_metric(unit_record(action), nullptr) != 0U) {
        const auto action_class = hooks.action_class(unit_record(action), nullptr);
        if (hooks.has_marker(action_record(action_class), nullptr, 0x3EU) != 0U) {
          if (hooks.unit_byte_5_is_zero(unit_record(action), nullptr) == 0U) {
            (void)hooks.dispatch_sound(fixed_pointer(kActionSoundState), nullptr,
                                       0x57U, action, 0, 1);
          } else if (attack > 0 &&
                     hooks.action_metric(unit_record(action), nullptr) != 0U &&
                     hooks.configuration_binding(
                         fixed_const_pointer(kConfigurationState), nullptr,
                         0x57U) != 0U) {
            (void)hooks.dispatch_sound(fixed_pointer(kActionSoundState), nullptr,
                                       0x57U, action, 0, 0);
          }
        }
      }
    }

    const auto score = load_value<std::uint32_t>(
        object, 0x2D8U + static_cast<std::size_t>(index) * 4U);
    const auto first_class = hooks.action_class(unit_record(action), nullptr);
    hooks.set_action_score(action_record(first_class), nullptr, 1U,
                           as_signed(score));
    hooks.toggle_action_selection(
        hooks.action_class(unit_record(action), nullptr));
  }
}

}  // namespace caocao::native
