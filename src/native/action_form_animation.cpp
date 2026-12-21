#include <caocao/native/action_form_animation.hpp>

#include <caocao/native/action_map_refresh.hpp>
#include <caocao/native/bitmap_surface.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/item_card_overlay.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/memory_copy.hpp>
#include <caocao/native/palette_blend.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/small_forwarder_variants.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/tile_lookup.hpp>
#include <caocao/native/unit_sprite_render.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kAnimationContainer = 0x004AE4C8U;
constexpr std::uintptr_t kSpriteContainer = 0x004AAB80U;
constexpr std::uintptr_t kTileContainer = 0x004AE4A8U;
constexpr std::uintptr_t kCamera = 0x004B4250U;
constexpr std::uintptr_t kSoundState = 0x004B69B0U;
constexpr std::uintptr_t kTimingState = 0x004B1B18U;
constexpr const char* kUnitSpecialResource = "UNIT_SPC.E5";

std::uint8_t* container_pixels(std::uint32_t address) noexcept {
  return reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(address));
}

std::uint64_t __cdecl default_tile_origin(std::uint32_t coordinates) noexcept {
  return tile_origin_pixels_44fa7e(
      static_cast<std::uint16_t>(coordinates));
}

std::uint8_t __fastcall default_action_icon(
    const void* record, void*, std::uint32_t unit_class) noexcept {
  return record_action_icon_43fc48(
      static_cast<const std::uint32_t*>(record), nullptr, unit_class);
}

void __fastcall default_reset_resource(
    void* resource, void*) noexcept {
  (void)clear_first_u32_and_return_4032b0(resource);
}

std::uint32_t __fastcall default_destroy_resource(void* resource) noexcept {
  return destroy_action_record_4032d0(
      static_cast<std::uint32_t*>(resource));
}

std::uint32_t __fastcall default_refresh_map(
    void* object, void*) noexcept {
  return forward_442ae4(object, nullptr);
}

void __fastcall default_refresh_action_map(
    void* object, void*) noexcept {
  refresh_action_map_43fcc9(object, nullptr);
}

std::uint32_t __fastcall default_refresh_forwarded_map(
    void* object, void*) noexcept {
  return refresh_forwarded_record_442abb(object, nullptr);
}

bool __fastcall default_open_resource(
    void* resource, void*, const char* path) noexcept {
  return read_lzss_resource_41fb35(resource, path);
}

std::uint32_t __fastcall default_lookup_container(
    void* object, void*, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  return container_extent_pointer_47fa40(
      object, offset, first_index, count);
}

std::uint32_t __fastcall default_decode_resource(
    void* resource, void*, std::int32_t index, void* output) noexcept {
  return decompress_lzss_resource_41fc89(
      resource, index, static_cast<std::uint8_t*>(output));
}

std::uint32_t __fastcall default_close_resource(void* resource) noexcept {
  return close_owned_handle_4192c5(static_cast<std::uint32_t*>(resource));
}

void __fastcall default_play_sound(
    void* state, void*, std::int32_t sound,
    std::int32_t restart) noexcept {
  play_sound_reset_47467a(
      static_cast<DirectSoundState*>(state), sound, restart);
}

void __cdecl default_draw_tile(std::int32_t x, std::int32_t y) noexcept {
  const auto* const camera = reinterpret_cast<const void*>(kCamera);
  const auto camera_x = static_cast<std::int32_t>(field_u32_451a93(camera));
  const auto camera_y = static_cast<std::int32_t>(field_u32_451aa4(camera));
  const auto dimensions = global_state_snapshot();
  const auto cell_x = static_cast<std::uint32_t>(
      static_cast<std::int64_t>(x) + camera_x / 0x30);
  const auto cell_y = static_cast<std::uint32_t>(
      static_cast<std::int64_t>(y) + camera_y / 0x30);
  const auto index = cell_x +
      cell_y * static_cast<std::uint32_t>(dimensions.value_4b422c);
  const auto pixels = reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(container_extent_pointer_47fa40(
          reinterpret_cast<void*>(kTileContainer),
          index * 0x900U, 0U, 4U)));

  retain_render_frame_41e5db();
  draw_map_offset_bitmap_451913(
      x * 0x30, y * 0x30 + 0x38, 0x30U, 0x30, pixels, 0U);
  release_render_frame_41e5f6();
}

void __cdecl default_render_image(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t unit_class,
    const std::uint8_t* pixels) noexcept {
  render_unit_image_45137c(
      x, y, width, height, unit_class, pixels);
}

void __fastcall default_set_object_bits(
    void* object, void*, std::uint32_t bits) noexcept {
  set_byte_bits_442718(object, bits);
}

void __fastcall default_clear_object_bits(
    void* object, void*, std::uint32_t bits) noexcept {
  clear_record_bits_0d(static_cast<std::uint8_t*>(object), bits);
}

constexpr ActionFormAnimationDependencies kDefaultDependencies = {
    &default_tile_origin,
    &camera_relative_tile_44fa1f,
    &default_action_icon,
    &default_reset_resource,
    &default_refresh_map,
    &default_refresh_action_map,
    &set_timing_deadline_403340,
    &wait_for_timing_42c4e0,
    &default_refresh_forwarded_map,
    &default_open_resource,
    &default_lookup_container,
    &default_decode_resource,
    &default_close_resource,
    &default_play_sound,
    &retain_render_frame_41e5db,
    &default_draw_tile,
    &default_render_image,
    &release_render_frame_41e5f6,
    &copy_bytes_47fcfd,
    &default_set_object_bits,
    &default_clear_object_bits,
    &add_tint_palette_bitmap_4303c0,
    &capture_surface_bitmap_47e251,
    &blend_indexed_bitmap_42fd5a,
    &default_destroy_resource,
};

ActionFormAnimationDependencies dependencies = kDefaultDependencies;

void run_fade_pair(
    ActionFormAnimationDependencies& hooks, void* receiver,
    std::uint32_t delay) noexcept {
  (void)hooks.refresh_map_442ae4(receiver, nullptr);
  hooks.refresh_action_map_43fcc9(receiver, nullptr);
  hooks.set_deadline_403340(
      reinterpret_cast<void*>(kTimingState), nullptr, delay);
  hooks.wait_42c4e0();
  (void)hooks.refresh_forwarded_map_442abb(receiver, nullptr);
  hooks.refresh_action_map_43fcc9(receiver, nullptr);
  hooks.set_deadline_403340(
      reinterpret_cast<void*>(kTimingState), nullptr, delay);
  hooks.wait_42c4e0();
}

void render_animation_image(
    ActionFormAnimationDependencies& hooks, std::int32_t x,
    std::int32_t y, std::uint32_t height, std::uint32_t unit_class,
    std::uint32_t pixels) noexcept {
  hooks.render_image_45137c(
      x, y, 0x30U, height, unit_class, container_pixels(pixels));
}

void wait_one_frame(ActionFormAnimationDependencies& hooks) noexcept {
  hooks.set_deadline_403340(
      reinterpret_cast<void*>(kTimingState), nullptr, 1U);
  hooks.wait_42c4e0();
}

}  // namespace

ActionFormAnimationDependencies&
action_form_animation_dependencies() noexcept {
  return dependencies;
}

void reset_action_form_animation_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall animate_action_form_4419b6(
    void* receiver, void*, std::uint8_t mode) noexcept {
  auto& hooks = action_form_animation_dependencies();
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  const auto packed_coordinate = static_cast<std::uint16_t>(
      static_cast<std::uint16_t>(bytes[6]) |
      (static_cast<std::uint16_t>(bytes[7]) << 8U));
  const auto packed_argument = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(receiver) & 0xFFFF0000U) |
      packed_coordinate;
  const auto origin = hooks.tile_origin_44fa7e(packed_argument);
  const auto x = static_cast<std::int32_t>(static_cast<std::uint32_t>(origin));
  const auto y = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(origin >> 32U));

  std::uint16_t relative_coordinate = 0U;
  (void)hooks.camera_relative_tile_44fa1f(
      &relative_coordinate,
      (static_cast<std::uint32_t>(x) & 0xFFFF0000U) |
          packed_coordinate);

  const auto unit_class = static_cast<std::uint32_t>(bytes[4]);
  const auto action_icon = hooks.action_icon_43fc48(
      receiver, nullptr, unit_class);
  std::array<std::uint32_t, 0x41> resource{};
  hooks.reset_resource_4032b0(resource.data(), nullptr);

  const auto relative_x = static_cast<std::uint32_t>(
      static_cast<std::uint8_t>(relative_coordinate));
  const auto relative_y = static_cast<std::uint32_t>(
      static_cast<std::uint8_t>(relative_coordinate >> 8U));

  if (mode == 0U) {
    for (std::uint8_t index = 0U; index < 2U; ++index) {
      run_fade_pair(hooks, receiver, 3U);
    }
  } else if (mode == 1U) {
    (void)hooks.open_resource_41fb35(
        resource.data(), nullptr, kUnitSpecialResource);
    auto animation_pixels = hooks.lookup_container_47fa40(
        reinterpret_cast<void*>(kAnimationContainer), nullptr,
        0x6900U, 0U, 4U);
    (void)hooks.decode_resource_41fc89(
        resource.data(), nullptr, action_icon,
        container_pixels(animation_pixels));
    (void)hooks.close_resource_4192c5(resource.data());
    hooks.play_sound_47467a(
        reinterpret_cast<void*>(kSoundState), nullptr, 6, 1);

    hooks.retain_frame_41e5db();
    hooks.draw_tile_4036f9(
        static_cast<std::int32_t>(relative_x),
        static_cast<std::int32_t>(relative_y));
    const auto sprite_pixels = hooks.lookup_container_47fa40(
        reinterpret_cast<void*>(kSpriteContainer), nullptr,
        unit_class * 0x6300U + 0x3600U, 0U, 4U);
    render_animation_image(
        hooks, x, y, 0x30U, unit_class, sprite_pixels);
    hooks.release_frame_41e5f6();
    hooks.set_deadline_403340(
        reinterpret_cast<void*>(kTimingState), nullptr, 4U);
    hooks.wait_42c4e0();

    hooks.play_sound_47467a(
        reinterpret_cast<void*>(kSoundState), nullptr, 0x11, 1);
    for (std::uint8_t index = 0U; index < 12U; ++index) {
      hooks.retain_frame_41e5db();
      hooks.draw_tile_4036f9(
          static_cast<std::int32_t>(relative_x),
          static_cast<std::int32_t>(relative_y));
      const auto pixels = hooks.lookup_container_47fa40(
          reinterpret_cast<void*>(kAnimationContainer), nullptr,
          0x6900U, 0U, 4U);
      const auto height = static_cast<std::uint32_t>(
          0x30U - static_cast<std::uint32_t>(index) * 4U);
      hooks.render_image_45137c(
          x, y, 0x30U, height, unit_class, container_pixels(pixels));
      hooks.release_frame_41e5f6();
      wait_one_frame(hooks);
    }
  } else if (mode == 2U) {
    const auto source = hooks.lookup_container_47fa40(
        reinterpret_cast<void*>(kAnimationContainer), nullptr,
        0x6900U, 0U, 4U);
    const auto preserved = hooks.lookup_container_47fa40(
        reinterpret_cast<void*>(kSpriteContainer), nullptr,
        unit_class * 0x6300U + 0x5100U, 0U, 4U);
    hooks.copy_47fcfd(
        container_pixels(source),
        container_pixels(preserved), 0x900U);
    hooks.set_object_bits_442718(receiver, nullptr, 0x20U);

    for (std::uint8_t level = 1U; level < 3U; ++level) {
      const auto delay = static_cast<std::uint32_t>(5U - level * 2U);
      const auto count = static_cast<std::uint8_t>(level * 2U + 2U);
      for (std::uint8_t index = 0U; index < count; ++index) {
        run_fade_pair(hooks, receiver, delay);
      }
    }

    hooks.clear_object_bits_406690(receiver, nullptr, 0x20U);
    hooks.play_sound_47467a(
        reinterpret_cast<void*>(kSoundState), nullptr, 0x16, 1);

    for (std::uint8_t index = 0U; index < 16U; ++index) {
      hooks.retain_frame_41e5db();
      hooks.draw_tile_4036f9(
          static_cast<std::int32_t>(relative_x),
          static_cast<std::int32_t>(relative_y));
      const auto tint_pixels = hooks.lookup_container_47fa40(
          reinterpret_cast<void*>(kAnimationContainer), nullptr,
          0x6900U, 0U, 4U);
      hooks.add_tint_4303c0(
          container_pixels(tint_pixels), 0x30, 0x30,
          static_cast<std::uint8_t>(index / 2U + 1U));
      const auto render_pixels = hooks.lookup_container_47fa40(
          reinterpret_cast<void*>(kAnimationContainer), nullptr,
          0x6900U, 0U, 4U);
      render_animation_image(
          hooks, x, y, 0x30U, unit_class, render_pixels);
      hooks.release_frame_41e5f6();
      wait_one_frame(hooks);
    }

    for (std::uint8_t index = 0U; index < 16U; ++index) {
      hooks.retain_frame_41e5db();
      hooks.draw_tile_4036f9(
          static_cast<std::int32_t>(relative_x),
          static_cast<std::int32_t>(relative_y));
      const auto captured = hooks.lookup_container_47fa40(
          reinterpret_cast<void*>(kAnimationContainer), nullptr,
          0U, 0U, 4U);
      hooks.capture_surface_47e251(
          x, y, 0x30U, 0x30, container_pixels(captured));
      const auto destination = hooks.lookup_container_47fa40(
          reinterpret_cast<void*>(kAnimationContainer), nullptr,
          0x900U, 0U, 4U);
      const auto captured_source = hooks.lookup_container_47fa40(
          reinterpret_cast<void*>(kAnimationContainer), nullptr,
          0U, 0U, 4U);
      const auto source_pixels = hooks.lookup_container_47fa40(
          reinterpret_cast<void*>(kAnimationContainer), nullptr,
          0x6900U, 0U, 4U);
      hooks.blend_42fd5a(
          0x30, 0x30, container_pixels(source_pixels),
          container_pixels(captured_source), container_pixels(destination),
          index, 1, nullptr, 0U);
      const auto result = hooks.lookup_container_47fa40(
          reinterpret_cast<void*>(kAnimationContainer), nullptr,
          0x900U, 0U, 4U);
      render_animation_image(
          hooks, x, y, 0x30U, unit_class, result);
      hooks.release_frame_41e5f6();
      wait_one_frame(hooks);
    }
  }

  (void)hooks.destroy_resource_4032d0(resource.data());
}

}  // namespace caocao::native
