#include <caocao/native/prepare_action_choice_presentation.hpp>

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

void __fastcall unavailable_method(void*, void*) noexcept {}

void __fastcall unavailable_two_index(
    void*, void*, std::uint32_t, std::uint32_t) noexcept {}

void __fastcall unavailable_index(
    void*, void*, std::uint32_t) noexcept {}

void __cdecl unavailable_indicator(
    std::uint32_t, std::uint8_t) noexcept {}

void __fastcall unavailable_score(
    void*, void*, std::uint32_t, std::int32_t) noexcept {}

void __cdecl unavailable_order(std::uint32_t) noexcept {}

std::uint8_t __fastcall default_scene_frame_counter(
    const void* scene, void*) noexcept {
  return static_cast<const std::uint8_t*>(scene)[5U];
}

void __fastcall default_advance_scene_frame(void* scene, void*) noexcept {
  auto* const value = static_cast<std::uint8_t*>(scene) + 5U;
  *value = static_cast<std::uint8_t>((*value + 1U) & 7U);
}

std::uint32_t __fastcall default_action_metric(
    const void* record, void*) noexcept {
  return load_value<std::uint32_t>(record, 0x10U);
}

std::uint32_t __fastcall default_movement_value(
    const void* record, void*) noexcept {
  return load_value<std::uint32_t>(record, 0x14U);
}

std::uint32_t __fastcall default_action_class(
    const void* record, void*) noexcept {
  return load_value<std::uint32_t>(record, 0x00U);
}

std::uint16_t* __fastcall default_action_coordinates(
    const void* record, void*) noexcept {
  return reinterpret_cast<std::uint16_t*>(
      const_cast<std::uint8_t*>(static_cast<const std::uint8_t*>(record)) + 6U);
}

std::uint32_t __fastcall default_image_available(
    const void*, void*, std::uint8_t) noexcept {
  return 0U;
}

std::uint32_t __fastcall default_acquire_image_handle(
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t) noexcept {
  return 0U;
}

void __fastcall default_load_action_image(
    void*, void*, const char*, std::uint32_t, std::uint32_t,
    std::uint32_t) noexcept {}

void __fastcall default_render_image(
    void*, void*, std::uint32_t, std::uint32_t) noexcept {}

std::uint64_t __cdecl default_tile_origin(std::uint16_t) noexcept {
  return 0U;
}

void __cdecl default_camera_relative_coordinate(
    std::uint16_t* output, std::uint16_t coordinates) noexcept {
  *output = coordinates;
}

void __cdecl default_no_arg() noexcept {}

void __cdecl default_draw_action_tile(std::uint32_t, std::uint32_t) noexcept {}

void __cdecl default_draw_unit_image(
    std::uint32_t, std::uint32_t, std::uint32_t) noexcept {}

void __cdecl default_draw_unit_card(
    std::uint32_t, std::uint32_t, std::int32_t, std::int32_t,
    std::uint32_t, std::uint32_t, std::uint32_t,
    std::int32_t) noexcept {}

std::uint32_t __fastcall default_has_marker(
    const void*, void*, std::uint32_t) noexcept {
  return 0U;
}

std::uint32_t __fastcall default_unit_byte_5_is_zero(
    const void* record, void*) noexcept {
  return static_cast<const std::uint8_t*>(record)[5U] == 0U ? 1U : 0U;
}

std::uint8_t __fastcall default_configuration_binding(
    const void*, void*, std::uint32_t) noexcept {
  return 0U;
}

std::uint32_t __fastcall default_dispatch_sound(
    void*, void*, std::uint8_t, std::uint8_t, std::int32_t,
    std::int32_t) noexcept {
  return 0U;
}

constexpr ActionChoicePresentationDependencies kDefaultDependencies = {
    &unavailable_method,
    &default_scene_frame_counter,
    &default_advance_scene_frame,
    &unavailable_method,
    &unavailable_two_index,
    &unavailable_indicator,
    &unavailable_indicator,
    &default_action_metric,
    &unavailable_index,
    &default_acquire_image_handle,
    &default_load_action_image,
    &default_image_available,
    &default_render_image,
    &unavailable_method,
    &default_action_coordinates,
    &default_tile_origin,
    &default_camera_relative_coordinate,
    &default_no_arg,
    &default_draw_action_tile,
    &default_draw_unit_image,
    &default_no_arg,
    &unavailable_index,
    &default_no_arg,
    &default_draw_unit_card,
    &unavailable_index,
    &default_movement_value,
    &unavailable_index,
    &default_action_class,
    &default_has_marker,
    &default_unit_byte_5_is_zero,
    &default_configuration_binding,
    &default_dispatch_sound,
    &unavailable_score,
    &unavailable_order,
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
