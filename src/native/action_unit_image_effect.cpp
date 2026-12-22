#include <caocao/native/action_unit_image_effect.hpp>

#include <caocao/native/action_form_tile.hpp>
#include <caocao/native/action_map_refresh.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/item_card_overlay.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/memory_copy.hpp>
#include <caocao/native/palette_blend.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scene_lifecycle_members.hpp>
#include <caocao/native/scene_resource_loading.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/startup_allocation_layout.hpp>
#include <caocao/native/tile_lookup.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/unit_sprite_render.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kImageContainer = 0x004AE4C8U;
constexpr std::uintptr_t kSpriteContainer = 0x004AAB80U;
constexpr std::uintptr_t kEffectScene = 0x004917B0U;
constexpr std::uintptr_t kSoundState = 0x004B69B0U;
constexpr std::uintptr_t kTimingState = 0x004B1B18U;
constexpr const char* kUnitSpecialResource = "UNIT_SPC.E5";
constexpr const char* kItemResource = "ITEM.E5";
constexpr const char* kEffectResource = "MEFF.E5";
constexpr std::uint32_t kEffectOutputLimit = 0x44C00U;

std::uint8_t* container_pixels(std::uint32_t address) noexcept {
  return reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(address));
}

template <typename T>
T load_value(const void* object, std::size_t offset) noexcept {
  T value{};
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

template <typename T>
void store_value(void* object, std::size_t offset, T value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

void __fastcall default_reset_resource(void* resource, void*) noexcept {
  (void)clear_first_u32_and_return(resource);
}

bool __fastcall default_open_resource(
    void* resource, void*, const char* path) noexcept {
  return read_lzss_resource(resource, path);
}

std::uint32_t __fastcall default_decode_resource(
    void* resource, void*, std::int32_t index, void* output) noexcept {
  return decompress_lzss_resource(
      resource, index, static_cast<std::uint8_t*>(output));
}

std::uint32_t __fastcall default_close_resource(void* resource) noexcept {
  return close_owned_handle(static_cast<std::uint32_t*>(resource));
}

std::uint32_t __fastcall default_lookup_container(
    void*, void*, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  return container_extent_pointer(
      reinterpret_cast<void*>(kImageContainer), offset, first_index, count);
}

std::uint8_t __fastcall default_action_icon(
    const void* record, void* unused_edx,
    std::uint32_t unit_class) noexcept {
  return record_action_icon(
      static_cast<const std::uint32_t*>(record), unused_edx, unit_class);
}

std::uintptr_t __fastcall default_record_coordinates(
    const void* record, void*) noexcept {
  return pointer_offset_default_coordinates(record);
}

void __fastcall default_refresh_action_map(
    void* record, void*) noexcept {
  refresh_action_map(record, nullptr);
}

void __cdecl default_draw_tile(std::int32_t x, std::int32_t y) noexcept {
  draw_action_form_tile(x, y);
}

void __fastcall default_play_sound(
    void* state, void*, std::int32_t sound,
    std::int32_t restart) noexcept {
  play_sound_reset(static_cast<DirectSoundState*>(state), sound, restart);
}

void __fastcall default_resource_destroy_scene(void* scene, void*) noexcept {
  destroy_scene_members(scene, nullptr);
}

void* __fastcall default_resource_initialize(
    SceneResourceRecord* resource, void*) noexcept {
  return clear_first_u32_and_return(resource);
}

std::uint32_t __fastcall default_resource_open(
    SceneResourceRecord* resource, void*, const char* path) noexcept {
  return read_lzss_resource(resource, path) ? 1U : 0U;
}

std::uint32_t __fastcall default_resource_decode(
    SceneResourceRecord* resource, void*, std::uint32_t index,
    std::uint32_t output) noexcept {
  return decompress_lzss_resource(
      resource, static_cast<std::int32_t>(index),
      reinterpret_cast<std::uint8_t*>(
          static_cast<std::uintptr_t>(output)));
}

std::uint32_t __fastcall default_resource_close(
    SceneResourceRecord* resource, void*) noexcept {
  return close_owned_handle(reinterpret_cast<std::uint32_t*>(resource));
}

std::uint32_t __fastcall default_resource_layout(
    void* scene, void*, const void* output) noexcept {
  return initialize_allocation_layout(scene, output);
}

void __fastcall default_resource_destroy(
    SceneResourceRecord* resource, void*) noexcept {
  (void)destroy_action_record(reinterpret_cast<std::uint32_t*>(resource));
}

constexpr SceneResourceLoadDependencies kResourceDependencies = {
    &default_resource_destroy_scene,
    &default_resource_initialize,
    &default_resource_open,
    &default_resource_decode,
    &default_resource_close,
    &default_resource_layout,
    &default_resource_destroy,
};

std::uint32_t __cdecl default_load_resource(
    void* scene, const char* path, std::uint32_t index,
    std::uint32_t output, std::uint32_t limit) noexcept {
  return load_scene_resource(
      scene, path, index, output, limit, kResourceDependencies);
}

std::uint8_t __fastcall default_add_record(
    void* scene, void*, std::uint32_t unit_index) noexcept {
  using Entry = std::uint8_t(__fastcall*)(void*, void*, std::uint32_t);
  return reinterpret_cast<Entry>(
      static_cast<std::uintptr_t>(0x00401E3CU))(
          scene, nullptr, unit_index);
}

void __fastcall default_present_scene(
    void* scene, void*, std::uint32_t render_context,
    std::uint32_t finalize_presentation) noexcept {
  using Entry = void(__fastcall*)(
      void*, void*, std::uint32_t, std::uint32_t);
  reinterpret_cast<Entry>(
      static_cast<std::uintptr_t>(0x00401E5CU))(
          scene, nullptr, render_context, finalize_presentation);
}

void __fastcall default_destroy_scene(void* scene, void*) noexcept {
  destroy_scene_members(scene, nullptr);
}

constexpr ActionUnitImageEffectDependencies kDefaultDependencies = {
    &default_reset_resource,
    &default_open_resource,
    &default_decode_resource,
    &default_close_resource,
    &default_lookup_container,
    &default_action_icon,
    &default_record_coordinates,
    &tile_origin_pixels,
    &camera_relative_tile,
    &copy_record_prefix,
    &default_refresh_action_map,
    &retain_render_frame,
    &default_draw_tile,
    &render_unit_image,
    &capture_surface_bitmap,
    &blend_indexed_bitmap,
    &draw_map_offset_bitmap,
    &release_render_frame,
    &set_timing_deadline_default_set_deadline,
    &wait_for_timing,
    &default_play_sound,
    &default_load_resource,
    &default_add_record,
    &default_present_scene,
    &default_destroy_scene,
};

ActionUnitImageEffectDependencies dependencies = kDefaultDependencies;

std::uint32_t lookup(
    ActionUnitImageEffectDependencies& hooks,
    std::uint32_t offset) noexcept {
  return hooks.lookup_container(
      reinterpret_cast<void*>(kImageContainer), nullptr, offset, 0U, 4U);
}

std::uint64_t resolve_origin(
    ActionUnitImageEffectDependencies& hooks, const void* record,
    std::uint32_t& packed_coordinates) noexcept {
  const auto coordinates = hooks.record_coordinates(record, nullptr);
  std::uint16_t pair = 0U;
  std::memcpy(&pair, reinterpret_cast<const void*>(coordinates),
              sizeof(pair));
  packed_coordinates =
      (static_cast<std::uint32_t>(coordinates) & 0xFFFF0000U) |
      static_cast<std::uint32_t>(pair);
  return hooks.tile_origin(
      static_cast<std::uint16_t>(packed_coordinates));
}

std::uint16_t resolve_relative(
    ActionUnitImageEffectDependencies& hooks,
    const void* record, std::uint16_t* storage) noexcept {
  const auto coordinates = hooks.record_coordinates(record, nullptr);
  std::uint16_t pair = 0U;
  std::memcpy(&pair, reinterpret_cast<const void*>(coordinates),
              sizeof(pair));
  const auto packed =
      (static_cast<std::uint32_t>(coordinates) & 0xFFFF0000U) |
      static_cast<std::uint32_t>(pair);
  (void)hooks.camera_relative_tile(storage, packed);
  return *storage;
}

void wait_ticks(
    ActionUnitImageEffectDependencies& hooks,
    std::uint32_t amount) noexcept {
  hooks.set_deadline(
      reinterpret_cast<void*>(kTimingState), nullptr, amount);
  hooks.wait();
}

void draw_overlay(
    ActionUnitImageEffectDependencies& hooks, std::int32_t x,
    std::int32_t y, std::uint32_t offset,
    std::uint32_t surface_state) noexcept {
  hooks.draw_offset(
      x, y, 0x20U, 0x20, container_pixels(lookup(hooks, offset)),
      surface_state);
}

}  // namespace

ActionUnitImageEffectDependencies&
action_unit_image_effect_dependencies() noexcept {
  return dependencies;
}

void reset_action_unit_image_effect_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall show_action_unit_image_effect(
    void* object, void* unused_edx, char effect) noexcept {
  (void)unused_edx;
  auto& hooks = dependencies;
  const auto effect_code = static_cast<std::uint8_t>(effect);
  std::array<std::uint32_t, 0x41> resource{};
  hooks.reset_resource(resource.data(), nullptr);

  (void)hooks.open_resource(
      resource.data(), nullptr, kUnitSpecialResource);
  auto unit_pixels = lookup(hooks, 0x6900U);
  const auto action_icon = hooks.action_icon(
      load_value<const void*>(object, 4U), nullptr,
      load_value<std::uint8_t>(object, 2U));
  (void)hooks.decode_resource(
      resource.data(), nullptr, action_icon,
      container_pixels(unit_pixels));
  (void)hooks.close_resource(resource.data());

  const auto item_source = lookup(hooks, 0U);
  const auto item_workspace = lookup(hooks, 0x8D00U);
  copy_bytes(container_pixels(item_source),
             container_pixels(item_workspace), 0x900U);

  (void)hooks.open_resource(resource.data(), nullptr, kItemResource);
  unit_pixels = lookup(hooks, 0x6900U);
  (void)hooks.decode_resource(
      resource.data(), nullptr,
      load_value<std::uint8_t>(object, 0U),
      container_pixels(unit_pixels));
  (void)hooks.close_resource(resource.data());

  const auto item_mask = lookup(hooks, 0x900U);
  const auto item_mask_destination = lookup(hooks, 0x6900U);
  copy_bytes(container_pixels(item_mask),
             container_pixels(item_mask_destination), 0x400U);

  std::uint32_t first_packed = 0U;
  const auto first_origin = resolve_origin(
      hooks, load_value<const void*>(object, 4U), first_packed);
  std::uint16_t first_relative_storage = 0U;
  const auto first_relative = resolve_relative(
      hooks, load_value<const void*>(object, 4U), &first_relative_storage);
  const auto x = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(first_origin));
  const auto y = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(first_origin >> 32U));

  hooks.retain_frame();
  hooks.draw_tile(
      static_cast<std::uint8_t>(first_relative),
      static_cast<std::uint8_t>(first_relative >> 8U));
  const auto unit_class = load_value<std::uint8_t>(object, 2U);
  const auto sprite = hooks.lookup_container(
      reinterpret_cast<void*>(kSpriteContainer), nullptr,
      static_cast<std::uint32_t>(unit_class) * 0x6300U + 0x3600U,
      0U, 4U);
  hooks.render_image(
      x, y, 0x30U, 0x30U, unit_class, container_pixels(sprite));
  draw_overlay(hooks, x + 8, y + 0x10, 0x900U, 4U);
  hooks.release_frame();
  wait_ticks(hooks, 5U);

  hooks.play_sound(
      reinterpret_cast<void*>(kSoundState), nullptr, 0x29, 1);
  hooks.retain_frame();
  hooks.draw_tile(
      static_cast<std::uint8_t>(first_relative),
      static_cast<std::uint8_t>(first_relative >> 8U));
  const auto restored_pixels = lookup(hooks, 0U);
  hooks.render_image(
      x, y, 0x30U, 0x30U, unit_class,
      container_pixels(restored_pixels));
  draw_overlay(hooks, x + 8, y, 0x900U, 4U);
  hooks.release_frame();
  wait_ticks(hooks, 10U);

  hooks.retain_frame();
  hooks.draw_tile(
      static_cast<std::uint8_t>(first_relative),
      static_cast<std::uint8_t>(first_relative >> 8U));
  const auto final_restored_pixels = lookup(hooks, 0U);
  hooks.render_image(
      x, y, 0x30U, 0x30U, unit_class,
      container_pixels(final_restored_pixels));
  hooks.release_frame();

  const auto second_record = load_value<const void*>(object, 8U);
  std::uint32_t second_packed = 0U;
  const auto second_origin = resolve_origin(
      hooks, second_record, second_packed);
  std::uint16_t second_relative_storage = 0U;
  const auto second_relative = resolve_relative(
      hooks, second_record, &second_relative_storage);
  (void)hooks.copy_record_prefix(
      reinterpret_cast<std::uint8_t*>(&first_relative_storage),
      reinterpret_cast<const std::uint8_t*>(&second_relative));
  const auto second_x = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(second_origin));
  const auto second_y = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(second_origin >> 32U));

  for (std::uint8_t frame = 0U; frame < 0x10U; ++frame) {
    hooks.retain_frame();
    hooks.refresh_action_map(
        load_value<void*>(object, 8U), nullptr);
    const auto captured = lookup(hooks, 0x7200U);
    hooks.capture_surface(
        second_x + 8, second_y, 0x20U, 0x20,
        container_pixels(captured));

    const auto destination = lookup(hooks, 0x6900U);
    const auto source = lookup(hooks, 0x7200U);
    const auto mask = lookup(hooks, 0x900U);
    hooks.blend(
        0x20, 0x20, container_pixels(mask),
        container_pixels(source), container_pixels(destination),
        frame, 1, nullptr, 0U);
    draw_overlay(hooks, second_x + 8, second_y, 0x6900U, 4U);
    hooks.release_frame();
    wait_ticks(hooks, 1U);
  }

  if (effect_code != 0xFFU) {
    const auto effect_output = lookup(hooks, 0U);
    (void)hooks.load_resource(
        reinterpret_cast<void*>(kEffectScene), kEffectResource, effect_code,
        effect_output, kEffectOutputLimit);
    if (hooks.add_record(
            reinterpret_cast<void*>(kEffectScene), nullptr,
            load_value<std::uint8_t>(object, 3U)) != 0U) {
      hooks.present_scene(
          reinterpret_cast<void*>(kEffectScene), nullptr, 0U, 1U);
    }
    hooks.destroy_scene(
        reinterpret_cast<void*>(kEffectScene), nullptr);
  }

  store_value<std::uint32_t>(object, 0x1CU, 1U);
  hooks.reset_resource(resource.data(), nullptr);
}

}  // namespace caocao::native
