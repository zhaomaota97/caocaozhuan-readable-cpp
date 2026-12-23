#include <caocao/native/action_unit_identity_placement.hpp>

#include <caocao/native/action_form_tile.hpp>
#include <caocao/native/action_map_refresh.hpp>
#include <caocao/native/action_record_variant.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/map_camera_alignment.hpp>
#include <caocao/native/memory_copy.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/tile_lookup.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/unit_map_position.hpp>
#include <caocao/native/unit_sprite_render.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uintptr_t kMapEntryBase = 0x00492F90U;
constexpr std::uintptr_t kImageContainer = 0x004AE4C8U;
constexpr std::uintptr_t kMapCamera = 0x004B4250U;
constexpr std::uintptr_t kSoundState = 0x004B69B0U;
constexpr std::uintptr_t kMapRenderer = 0x004B3D08U;
constexpr std::uintptr_t kTimingState = 0x004B1B18U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kMapEntryCount = 0x73U;
constexpr std::uint32_t kSpriteWidth = 0x30U;
constexpr std::uint32_t kSpriteBytes = 0x900U;
constexpr std::uint32_t kAnimationStride = 4U;
constexpr std::uint32_t kImageFlagBit = 8U;

std::uint16_t load_word(const void* object, std::size_t offset) noexcept {
  std::uint16_t value = 0U;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0U;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void* address_pointer(std::uint32_t value) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}

const void* __cdecl default_resolve_identity(
    std::uint32_t identity) noexcept {
  for (std::uint32_t index = 0; index < kMapEntryCount; ++index) {
    const auto* const record = reinterpret_cast<const std::uint8_t*>(
        kUnitRecordBase + index * kUnitRecordStride);
    if (field_u32_add_available_actions(record) == identity &&
        configuration_byte_0c(record) != 0U) {
      return record;
    }
  }
  return reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(0xFFFFFFFFU));
}

std::uint8_t __fastcall default_configuration_type(
    const void* record, void*) noexcept {
  return configuration_byte_0c(static_cast<const std::uint8_t*>(record));
}

std::uint8_t* __fastcall default_lookup_map_entry(
    void* record, void*, std::uint32_t index) noexcept {
  return configuration_nested_record(
      static_cast<std::uint8_t*>(record), index);
}

std::uint32_t __cdecl default_uses_extended_animation(
    const void* unit_record) noexcept {
  const auto action = field_u32_add_available_actions(unit_record);
  if (action >= 0xA2U && action <= 0xA9U) return 1U;
  const auto record_class = action_record_class(unit_record, nullptr);
  return record_class == 0x31U || record_class == 0x32U ? 1U : 0U;
}

std::uintptr_t __fastcall default_record_coordinates(
    const void* record, void*) noexcept {
  return pointer_offset_default_coordinates(record);
}

std::uint8_t* __fastcall default_copy_coordinates(
    std::uint8_t* destination, void*, const std::uint8_t* source) noexcept {
  return copy_record_prefix(destination, source);
}

std::uint32_t __fastcall default_apply_map_position(
    void* record, void*, std::uint8_t x, std::uint8_t y,
    std::uint32_t image_flags, std::uint32_t skip_state_update) noexcept {
  return apply_unit_map_position(
      record, nullptr, x, y, image_flags, skip_state_update);
}

void __fastcall default_set_map_origin(
    void* state, void*, std::uint8_t x, std::uint8_t y) noexcept {
  set_map_origin(state, nullptr, x, y);
}

void __fastcall default_play_sound_reset(
    void* state, void*, std::int32_t sound, std::int32_t restart) noexcept {
  play_sound_reset(
      static_cast<DirectSoundState*>(state), sound, restart);
}

void __fastcall default_refresh_action_map(void* record, void*) noexcept {
  refresh_action_map(record, nullptr);
}

std::uint64_t __cdecl default_tile_origin(
    std::uint16_t coordinates) noexcept {
  return tile_origin_pixels(coordinates);
}

std::uint16_t* __cdecl default_camera_relative_tile(
    std::uint16_t* output, std::uint32_t coordinates) noexcept {
  return camera_relative_tile(output, coordinates);
}

std::uintptr_t __cdecl default_select_unit_sprite(
    std::uint32_t unit_index) noexcept {
  return select_unit_sprite(unit_index);
}

std::uintptr_t __fastcall default_image_container_initial(
    void* container, void*) noexcept {
  return static_cast<std::uintptr_t>(container_extent_pointer(
      container, 0U, 0U, 4U));
}

void __cdecl default_fill_image_bytes(
    std::uint8_t* destination, std::uint32_t count,
    std::uint32_t value) noexcept {
  fill_u32(destination, count, value);
}

std::uintptr_t __fastcall default_image_container_extent(
    void* container, void*, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  return static_cast<std::uintptr_t>(container_extent_pointer(
      container, offset, first_index, count));
}

void __cdecl default_copy_image_bytes(
    const void* source, void* destination,
    std::uint32_t count) noexcept {
  copy_bytes(source, destination, count);
}

void __cdecl default_draw_action_form_tile(
    std::int32_t x, std::int32_t y) noexcept {
  draw_action_form_tile(x, y);
}

void __cdecl default_render_unit_image(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t unit_index,
    const std::uint8_t* pixels) noexcept {
  render_unit_image(x, y, width, height, unit_index, pixels);
}

void __fastcall default_set_timing_deadline(
    void* timing, void*, std::uint32_t amount) noexcept {
  set_timing_deadline_default_set_deadline(timing, nullptr, amount);
}

void __cdecl default_wait_for_timing() noexcept {
  wait_for_timing();
}

void __fastcall default_initialize_map(void* renderer, void*) noexcept {
  initialize_map_render(renderer, nullptr);
}

constexpr ActionUnitIdentityPlacementDependencies kDefaultDependencies = {
    &default_resolve_identity,
    &default_configuration_type,
    &default_lookup_map_entry,
    &default_uses_extended_animation,
    &default_record_coordinates,
    &default_copy_coordinates,
    &default_apply_map_position,
    &default_set_map_origin,
    &default_play_sound_reset,
    &default_refresh_action_map,
    &default_tile_origin,
    &default_camera_relative_tile,
    &default_select_unit_sprite,
    &default_image_container_initial,
    &default_fill_image_bytes,
    &default_image_container_extent,
    &default_copy_image_bytes,
    &retain_render_frame,
    &default_draw_action_form_tile,
    &default_render_unit_image,
    &release_render_frame,
    &default_set_timing_deadline,
    &default_wait_for_timing,
    &default_initialize_map,
};

ActionUnitIdentityPlacementDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionUnitIdentityPlacementDependencies&
action_unit_identity_placement_dependencies() noexcept {
  return dependencies;
}

void reset_action_unit_identity_placement_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::int32_t __fastcall place_action_unit_identity(
    void*, void*, std::uint32_t identity, std::uint32_t,
    std::uint32_t) noexcept {
  auto& hooks = dependencies;
  const auto* const unit_record = hooks.resolve_identity(identity);
  if (reinterpret_cast<std::uintptr_t>(unit_record) == 0xFFFFFFFFU) {
    return -1;
  }
  if (hooks.configuration_type(unit_record, nullptr) != 1U) return -1;

  const std::uint8_t* map_entry = nullptr;
  for (std::uint32_t index = 0; index < kMapEntryCount; ++index) {
    const auto* const candidate = hooks.lookup_map_entry(
        address_pointer(kMapEntryBase), nullptr, index);
    if (load_u32(candidate, 0U) == identity) {
      map_entry = candidate;
      break;
    }
  }
  if (map_entry == nullptr) return -1;

  auto packed_position = load_word(map_entry, 4U);
  const auto image_flags = load_u32(map_entry, 8U) & kImageFlagBit;
  auto* const camera = address_pointer(static_cast<std::uint32_t>(kMapCamera));
  const auto x = static_cast<std::uint8_t>(packed_position);
  const auto y = static_cast<std::uint8_t>(packed_position >> 8U);

  if (hooks.uses_extended_animation(unit_record) == 0U) {
    (void)hooks.apply_map_position(
        const_cast<void*>(unit_record), nullptr, x, y, image_flags, 0U);
    const auto coordinates = hooks.record_coordinates(unit_record, nullptr);
    (void)hooks.copy_coordinates(
        reinterpret_cast<std::uint8_t*>(&packed_position), nullptr,
        reinterpret_cast<const std::uint8_t*>(coordinates));
    hooks.set_map_origin(
        camera, nullptr, static_cast<std::uint8_t>(packed_position),
        static_cast<std::uint8_t>(packed_position >> 8U));
    hooks.play_sound_reset(
        address_pointer(static_cast<std::uint32_t>(kSoundState)), nullptr,
        0x0F, 1);
    hooks.set_map_origin(
        camera, nullptr, static_cast<std::uint8_t>(packed_position),
        static_cast<std::uint8_t>(packed_position >> 8U));
    hooks.refresh_action_map(const_cast<void*>(unit_record), nullptr);
  } else {
    hooks.set_map_origin(camera, nullptr, x, y);
    hooks.retain_frame();
    (void)hooks.apply_map_position(
        const_cast<void*>(unit_record), nullptr, x, y, image_flags, 0U);
    const auto coordinates = hooks.record_coordinates(unit_record, nullptr);
    (void)hooks.copy_coordinates(
        reinterpret_cast<std::uint8_t*>(&packed_position), nullptr,
        reinterpret_cast<const std::uint8_t*>(coordinates));

    const auto origin = hooks.tile_origin(packed_position);
    const auto draw_x = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(origin));
    const auto draw_y = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(origin >> 32U));
    std::uint16_t relative_position = 0U;
    (void)hooks.camera_relative_tile(&relative_position, packed_position);
    const auto sprite = hooks.select_unit_sprite(
        static_cast<const std::uint8_t*>(unit_record)[4]);
    hooks.play_sound_reset(
        address_pointer(static_cast<std::uint32_t>(kSoundState)), nullptr,
        0x2A, 1);

    auto* const container = address_pointer(
        static_cast<std::uint32_t>(kImageContainer));
    for (std::uint32_t slice = kAnimationStride;
         slice <= kSpriteWidth; slice += kAnimationStride) {
      auto* const zeroed = reinterpret_cast<std::uint8_t*>(
          hooks.image_container_initial(container, nullptr));
      hooks.fill_image_bytes(zeroed, kSpriteBytes, 0U);
      auto* const destination = reinterpret_cast<void*>(
          hooks.image_container_extent(
              container, nullptr, (kSpriteWidth - slice) * kSpriteWidth,
              0U, 4U));
      hooks.copy_image_bytes(
          reinterpret_cast<const void*>(sprite), destination,
          slice * kSpriteWidth);
      hooks.retain_frame();
      hooks.draw_action_form_tile(
          static_cast<std::int32_t>(
              static_cast<std::uint8_t>(relative_position)),
          static_cast<std::int32_t>(
              static_cast<std::uint8_t>(relative_position >> 8U)));
      const auto frame = reinterpret_cast<const std::uint8_t*>(
          hooks.image_container_extent(container, nullptr, 0U, 0U, 4U));
      hooks.render_unit_image(
          draw_x, draw_y, kSpriteWidth, kSpriteWidth,
          static_cast<const std::uint8_t*>(unit_record)[4], frame);
      hooks.release_frame();
      if (slice == kAnimationStride) hooks.release_frame();
      hooks.set_timing_deadline(
          address_pointer(static_cast<std::uint32_t>(kTimingState)), nullptr,
          1U);
      hooks.wait_for_timing();
    }
  }

  hooks.initialize_map(
      address_pointer(static_cast<std::uint32_t>(kMapRenderer)), nullptr);
  hooks.set_timing_deadline(
      address_pointer(static_cast<std::uint32_t>(kTimingState)), nullptr,
      4U);
  hooks.wait_for_timing();
  return 1;
}

}  // namespace caocao::native
