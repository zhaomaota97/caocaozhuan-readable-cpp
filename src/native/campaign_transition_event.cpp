#include <caocao/native/campaign_transition_event.hpp>

#include <caocao/native/action_form_tile.hpp>
#include <caocao/native/action_map_refresh.hpp>
#include <caocao/native/action_record_operations.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/dialog_support.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/item_card_overlay.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/map_camera_alignment.hpp>
#include <caocao/native/map_region_render.hpp>
#include <caocao/native/memory_copy.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/unit_sprite_render.hpp>
#include <caocao/native/window_startup_forwarders.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstdint>
#include <cstdio>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kMap = 0x004B4250U;
constexpr std::uintptr_t kSpriteContainer = 0x004AE4C8U;
constexpr std::uintptr_t kSoundState = 0x004B69B0U;
constexpr std::uintptr_t kTimingState = 0x004B1B18U;

constexpr const char* kSpecialSpriteArchive = "UNIT_SPC.E5";
constexpr const char* kMovementSpriteArchive = "UNIT_MOV.E5";
constexpr const char* kAttackSpriteArchive = "UNIT_ATK.E5";

constexpr std::uint32_t kTilePixels = 0x900U;
constexpr std::uint32_t kTileWidth = 0x30U;
constexpr std::uint32_t kTileHeight = 0x30U;
constexpr std::uint32_t kEffectWidth = 0x40U;
constexpr std::uint32_t kEffectHeight = 0x40U;
constexpr std::uint32_t kEffectFramePixels = 0x1000U;

CampaignTransitionUnit __cdecl find_transition_unit(
    std::uint32_t identity) noexcept {
  for (std::uint8_t index = 0U; index < 0x73U; ++index) {
    auto* const record = differential_unit_record(index);
    if (record != nullptr &&
        field_u32_add_available_actions(record) == identity) {
      return {index, record};
    }
  }
  return {};
}

void __cdecl initialize_transition_resource(void* resource) noexcept {
  (void)clear_first_u32_and_return(resource);
}

void __fastcall destroy_transition_resource(
    void* resource, void* unused_edx) noexcept {
  (void)unused_edx;
  (void)destroy_action_record(static_cast<std::uint32_t*>(resource));
}

void __cdecl load_transition_sprite(
    void* resource, const char* archive, std::int32_t index,
    std::uint8_t* pixels) noexcept {
  if (load_lzss_window(resource, archive)) {
    (void)decode_lzss_resource(resource, nullptr, index, pixels);
  }
  (void)destroy_action_record(static_cast<std::uint32_t*>(resource));
}

std::uint8_t* __cdecl copy_transition_coordinates(
    std::uint8_t* destination, const std::uint8_t* source) noexcept {
  return copy_record_prefix(destination, source);
}

void __fastcall set_transition_camera_origin(
    void* map, void* unused_edx, std::uint8_t x,
    std::uint8_t y) noexcept {
  set_map_origin(map, unused_edx, x, y);
}

std::uintptr_t __fastcall transition_coordinates(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return pointer_offset_default_coordinates(record);
}

std::int32_t __fastcall transition_camera_x(
    const void* map, void* unused_edx) noexcept {
  (void)unused_edx;
  return static_cast<std::int32_t>(
      field_u32_default_camera_x_slot_2(map));
}

std::int32_t __fastcall transition_camera_y(
    const void* map, void* unused_edx) noexcept {
  (void)unused_edx;
  return static_cast<std::int32_t>(
      field_u32_default_camera_y_slot_2(map));
}

std::uint8_t __fastcall transition_score(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return action_record_adjusted_score(
      static_cast<const std::uint32_t*>(record));
}

std::uint8_t __fastcall transition_variant(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u8_default_state(record);
}

std::uint8_t* __fastcall lookup_transition_pixels(
    void* container, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  (void)unused_edx;
  return reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(container_extent_pointer(
          container, offset, first_index, count)));
}

void __cdecl copy_transition_pixels(
    void* destination, const void* source, std::uint32_t bytes) noexcept {
  (void)move_bytes_copy_bytes(destination, source, bytes);
}

void __cdecl reverse_transition_rows(
    std::uint16_t width, std::int32_t rows, std::uintptr_t source,
    std::uintptr_t destination) noexcept {
  reverse_dialog_rows(
      width, rows, source, destination);
}

void __fastcall play_transition_sound(
    void* state, void* unused_edx, std::int32_t sound,
    std::int32_t restart) noexcept {
  (void)unused_edx;
  play_sound_reset(
      static_cast<DirectSoundState*>(state), sound, restart);
}

void __fastcall set_transition_deadline(
    void* timing, void* unused_edx, std::uint32_t ticks) noexcept {
  set_timing_deadline_default_set_deadline(timing, unused_edx, ticks);
}

void __cdecl wait_for_transition_timing() noexcept {
  wait_for_timing();
}

void __cdecl draw_transition_tile(std::int32_t x, std::int32_t y) noexcept {
  draw_action_form_tile(x, y);
}

void __cdecl render_transition_unit(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t unit_index,
    const std::uint8_t* pixels) noexcept {
  render_unit_image(x, y, width, height, unit_index, pixels);
}

void __cdecl draw_transition_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* pixels,
    std::uint32_t surface_state) noexcept {
  draw_map_offset_bitmap(x, y, width, height, pixels, surface_state);
}

void __cdecl capture_transition_surface(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* pixels) noexcept {
  capture_surface_forward(x, y, width, height, pixels);
}

void __cdecl draw_transition_map_unit(
    std::int32_t x, std::int32_t y, std::uint32_t unit_index) noexcept {
  draw_map_unit(x, y, unit_index);
}

void __fastcall render_transition_map_region(
    void* map, void* unused_edx, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height) noexcept {
  render_map_region(map, unused_edx, x, y, width, height);
}

void __fastcall refresh_transition_map(
    void* record, void* unused_edx) noexcept {
  refresh_action_map(record, unused_edx);
}

const CampaignTransitionEventDependencies kDefaultDependencies = {
    reinterpret_cast<void*>(kMap),
    reinterpret_cast<void*>(kSpriteContainer),
    reinterpret_cast<void*>(kSoundState),
    reinterpret_cast<void*>(kTimingState),
    &find_transition_unit,
    &initialize_transition_resource,
    &destroy_transition_resource,
    &load_transition_sprite,
    &transition_coordinates,
    &copy_transition_coordinates,
    &set_transition_camera_origin,
    &transition_camera_x,
    &transition_camera_y,
    &transition_score,
    &transition_variant,
    &lookup_transition_pixels,
    &copy_transition_pixels,
    &reverse_transition_rows,
    &play_transition_sound,
    &retain_render_frame,
    &release_render_frame,
    &set_transition_deadline,
    &wait_for_transition_timing,
    &draw_transition_tile,
    &render_transition_unit,
    &draw_transition_bitmap,
    &capture_transition_surface,
    &draw_transition_map_unit,
    &render_transition_map_region,
    &refresh_transition_map,
};

CampaignTransitionEventDependencies dependencies = kDefaultDependencies;

std::uint8_t* pixels_at(
    CampaignTransitionEventDependencies& hooks,
    std::uint32_t offset) noexcept {
  return hooks.lookup(hooks.container, nullptr, offset, 0U, 4U);
}

void copy_asset(
    CampaignTransitionEventDependencies& hooks,
    std::uint32_t source_offset, std::uint32_t destination_offset,
    std::uint32_t bytes) noexcept {
  hooks.copy(
      pixels_at(hooks, destination_offset),
      pixels_at(hooks, source_offset), bytes);
}

void reverse_asset_rows(
    CampaignTransitionEventDependencies& hooks,
    std::uint32_t source_offset, std::uint32_t destination_offset,
    std::uint16_t width, std::int32_t rows,
    std::uint32_t bytes) noexcept {
  (void)bytes;
  hooks.reverse_rows(
      width, rows,
      reinterpret_cast<std::uintptr_t>(pixels_at(hooks, source_offset)),
      reinterpret_cast<std::uintptr_t>(
          pixels_at(hooks, destination_offset)));
}

void load_sprite(
    CampaignTransitionEventDependencies& hooks, void* resource,
    const char* archive, std::uint8_t index,
    std::uint32_t destination_offset) noexcept {
  hooks.load_sprite(
      resource, archive, index, pixels_at(hooks, destination_offset));
}

void play_sound(
    CampaignTransitionEventDependencies& hooks,
    std::int32_t sound) noexcept {
  hooks.play_sound(hooks.sound_state, nullptr, sound, 1);
}

void wait_ticks(
    CampaignTransitionEventDependencies& hooks,
    std::uint32_t ticks) noexcept {
  if (readable_runtime_trace_enabled()) {
    std::fprintf(stderr, "campaign-event wait-begin ticks=%lu\n",
                 static_cast<unsigned long>(ticks));
    std::fflush(stderr);
  }
  hooks.set_deadline(hooks.timing_state, nullptr, ticks);
  hooks.wait();
  if (readable_runtime_trace_enabled()) {
    std::fprintf(stderr, "campaign-event wait-end ticks=%lu\n",
                 static_cast<unsigned long>(ticks));
    std::fflush(stderr);
  }
}

void render_tile_unit(
    CampaignTransitionEventDependencies& hooks,
    std::int32_t x, std::int32_t y, std::uint32_t unit_index,
    std::uint32_t pixels_offset) noexcept {
  hooks.render_unit(
      x, y, kTileWidth, kTileHeight, unit_index,
      pixels_at(hooks, pixels_offset));
}

void render_effect_unit(
    CampaignTransitionEventDependencies& hooks,
    std::int32_t x, std::int32_t y, std::uint32_t unit_index,
    std::uint32_t pixels_offset) noexcept {
  hooks.render_unit(
      x, y, kEffectWidth, kEffectHeight, unit_index,
      pixels_at(hooks, pixels_offset));
}

void render_space_event(
    CampaignTransitionEventDependencies& hooks, std::uint32_t variant) noexcept {
  switch (variant) {
    case 0U:
      copy_asset(hooks, 0x7200U, 0x4000U, kTilePixels);
      break;
    case 1U: {
      auto* const source = pixels_at(hooks, 0x7B00U);
      auto* const destination = pixels_at(hooks, 0x4000U);
      hooks.reverse_rows(
          static_cast<std::uint16_t>(kTileWidth),
          static_cast<std::int32_t>(kTileHeight),
          reinterpret_cast<std::uintptr_t>(source),
          reinterpret_cast<std::uintptr_t>(destination));
      break;
    }
    case 2U:
      copy_asset(hooks, 0x6900U, 0x4000U, kTilePixels);
      break;
    case 3U:
      copy_asset(hooks, 0x7B00U, 0x4000U, kTilePixels);
      break;
    default:
      break;
  }
}

void prepare_attack_frames(
    CampaignTransitionEventDependencies& hooks, std::uint32_t variant,
    std::uint32_t bytes) noexcept {
  switch (variant) {
    case 0U:
      copy_asset(hooks, 0xA900U, 0U, bytes);
      break;
    case 1U: {
      auto* const source = pixels_at(hooks, 0xE900U);
      auto* const destination = pixels_at(hooks, 0U);
      hooks.reverse_rows(
          static_cast<std::uint16_t>(kEffectWidth),
          static_cast<std::int32_t>(kEffectHeight),
          reinterpret_cast<std::uintptr_t>(source),
          reinterpret_cast<std::uintptr_t>(destination));
      break;
    }
    case 2U:
      copy_asset(hooks, 0x6900U, 0U, bytes);
      break;
    case 3U:
      copy_asset(hooks, 0xE900U, 0U, bytes);
      break;
    default:
      break;
  }
}

void render_attack_event(
    CampaignTransitionEventDependencies& hooks, void* resource,
    std::uint8_t sprite_index, std::uint32_t variant,
    std::int32_t x, std::int32_t y, std::uint32_t unit_index) noexcept {
  load_sprite(hooks, resource, kAttackSpriteArchive, sprite_index, 0x6900U);
  prepare_attack_frames(hooks, variant, 0x1000U);
  play_sound(hooks, 8);
  hooks.retain_frame();
  hooks.draw_tile(x / static_cast<std::int32_t>(kTileWidth),
                  y / static_cast<std::int32_t>(kTileHeight));
  render_effect_unit(hooks, x - 8, y + 0x30, unit_index, 0U);
  hooks.release_frame();
}

void render_attack_loop(
    CampaignTransitionEventDependencies& hooks,
    std::int32_t x, std::int32_t y, std::uint32_t unit_index,
    void* record, bool capture_frame, bool refresh_after,
    std::uint32_t rounds, std::uint32_t frame_delay) noexcept {
  for (std::uint32_t round = 0U; round < rounds; ++round) {
    play_sound(hooks, 7);
    for (std::uint32_t frame = 0U; frame < 4U; ++frame) {
      hooks.retain_frame();
      if (capture_frame && round == 0U && frame == 0U) {
        hooks.draw_tile(
            x / static_cast<std::int32_t>(kTileWidth),
            y / static_cast<std::int32_t>(kTileHeight));
        hooks.capture(
            x - 8, y + 0x30, kEffectWidth,
            static_cast<std::int32_t>(kEffectHeight),
            pixels_at(hooks, 0x4900U));
      }
      hooks.draw_bitmap(
          x - 8, y + 0x30, kEffectWidth,
          static_cast<std::int32_t>(kEffectHeight),
          pixels_at(hooks, 0x4900U), 0U);
      render_effect_unit(
          hooks, x - 8, y + 0x30, unit_index,
          frame * kEffectFramePixels);
      hooks.release_frame();
      wait_ticks(hooks, frame_delay);
    }
  }

  if (refresh_after) {
    hooks.retain_frame();
    hooks.draw_bitmap(
        x - 8, y + 0x30, kEffectWidth,
        static_cast<std::int32_t>(kEffectHeight),
        pixels_at(hooks, 0x4900U), 0U);
    hooks.refresh_map(record, nullptr);
    hooks.release_frame();
  }
}

void render_movement_event(
    CampaignTransitionEventDependencies& hooks, void* resource,
    std::uint8_t sprite_index, std::uint32_t unit_index,
    std::int32_t x, std::int32_t y) noexcept {
  load_sprite(hooks, resource, kMovementSpriteArchive, sprite_index, 0x6900U);
  reverse_asset_rows(hooks, 0x8D00U, 0U, 0x30U, 0x60, 0x1200U);
  copy_asset(hooks, 0x8D00U, 0x1200U, 0x1200U);
  play_sound(hooks, 6);

  for (std::uint32_t frame = 0U; frame < 8U; ++frame) {
    hooks.retain_frame();
    hooks.draw_tile(
        x / static_cast<std::int32_t>(kTileWidth),
        (y - 0x38) / static_cast<std::int32_t>(kTileHeight));
    const auto frame_offset =
        (frame >> 2U) * 0x1200U + (frame & 1U) * kTilePixels;
    render_tile_unit(hooks, x, y, unit_index, frame_offset);
    hooks.release_frame();
    wait_ticks(hooks, 2U);
  }

  copy_asset(hooks, 0x7B00U, 0U, 0x1200U);
  copy_asset(hooks, 0x6900U, 0x1200U, 0x1200U);
  play_sound(hooks, 6);
  for (std::uint32_t frame = 0U; frame < 8U; ++frame) {
    hooks.retain_frame();
    hooks.draw_tile(
        x / static_cast<std::int32_t>(kTileWidth),
        (y - 0x38) / static_cast<std::int32_t>(kTileHeight));
    const auto frame_offset =
        (frame >> 2U) * 0x1200U + (frame & 1U) * kTilePixels;
    render_tile_unit(hooks, x, y, unit_index, frame_offset);
    hooks.release_frame();
    wait_ticks(hooks, 2U);
  }
}

void render_charge_event(
    CampaignTransitionEventDependencies& hooks, void* resource,
    std::uint8_t sprite_index, std::uint32_t unit_index,
    std::int32_t x, std::int32_t y) noexcept {
  load_sprite(hooks, resource, kMovementSpriteArchive, sprite_index, 0x6900U);
  copy_asset(hooks, 0xBA00U, 0x4000U, 0x1200U);
  play_sound(hooks, 8);
  for (std::uint32_t frame = 0U; frame < 6U; ++frame) {
    hooks.retain_frame();
    hooks.draw_tile(
        x / static_cast<std::int32_t>(kTileWidth),
        (y - 0x38) / static_cast<std::int32_t>(kTileHeight));
    render_tile_unit(
        hooks, x, y, unit_index,
        0x4000U + (frame & 1U) * kTilePixels);
    hooks.release_frame();
    wait_ticks(hooks, 8U);
  }
}

void render_special_event(
    CampaignTransitionEventDependencies& hooks, void* resource,
    std::uint8_t sprite_index, std::uint32_t unit_index,
    std::int32_t x, std::int32_t y) noexcept {
  load_sprite(hooks, resource, kSpecialSpriteArchive, sprite_index, 0x6900U);
  copy_asset(hooks, 0x8400U, 0x4000U, kTilePixels);
  play_sound(hooks, 8);

  hooks.retain_frame();
  hooks.draw_tile(
      x / static_cast<std::int32_t>(kTileWidth),
      y / static_cast<std::int32_t>(kTileHeight));
  hooks.draw_map_unit(x, y + 0x38, unit_index);
  hooks.release_frame();
  wait_ticks(hooks, 2U);

  hooks.retain_frame();
  hooks.draw_tile(
      x / static_cast<std::int32_t>(kTileWidth),
      y / static_cast<std::int32_t>(kTileHeight));
  hooks.render_unit(
      x, y + 0x34, kTileWidth, kTileHeight, unit_index,
      pixels_at(hooks, 0x4000U));
  hooks.release_frame();
  wait_ticks(hooks, 3U);

  hooks.retain_frame();
  hooks.render_map(
      hooks.map, nullptr,
      unsigned_saturating_subtract(
          static_cast<std::uint32_t>(x / 0x30), 1U),
      unsigned_saturating_subtract(
          static_cast<std::uint32_t>(y / 0x30), 1U),
      3U, 3U);
  hooks.draw_map_unit(x, y + 0x38, unit_index);
  hooks.release_frame();
}

void render_combined_event(
    CampaignTransitionEventDependencies& hooks, void* resource,
    std::uint8_t sprite_index, std::uint32_t unit_index,
    std::int32_t x, std::int32_t y, bool load_special) noexcept {
  load_sprite(hooks, resource, kMovementSpriteArchive, sprite_index, 0x6900U);
  copy_asset(hooks, 0x9F00U, 0U, kTilePixels);
  copy_asset(hooks, 0xB100U, 0x1000U, kTilePixels);
  copy_asset(hooks, 0xA800U, 0x2000U, kTilePixels);
  reverse_asset_rows(
      hooks, 0xB100U, 0x3000U, 0x30U, 0x30, kTilePixels);

  if (load_special) {
    load_sprite(
        hooks, resource, kSpecialSpriteArchive, sprite_index, 0x6900U);
    copy_asset(hooks, 0x8D00U, 0x4000U, kTilePixels);
  }

  const std::uint32_t frames = load_special ? 9U : 5U;
  for (std::uint32_t frame = 0U; frame < frames; ++frame) {
    hooks.retain_frame();
    hooks.draw_tile(
        x / static_cast<std::int32_t>(kTileWidth),
        (y - 0x38) / static_cast<std::int32_t>(kTileHeight));
    render_tile_unit(
        hooks, x, y, unit_index,
        (frame & 3U) * 0x1000U);
    hooks.release_frame();
    wait_ticks(hooks, 2U);
  }

  if (load_special) {
    hooks.retain_frame();
    hooks.draw_tile(
        x / static_cast<std::int32_t>(kTileWidth),
        (y - 0x38) / static_cast<std::int32_t>(kTileHeight));
    hooks.render_unit(
        x, y, kTileWidth, kTileHeight, unit_index,
        pixels_at(hooks, 0x4000U));
    hooks.release_frame();
  }
}

}  // namespace

CampaignTransitionEventDependencies&
campaign_transition_event_dependencies() noexcept {
  return dependencies;
}

void reset_campaign_transition_event_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl play_campaign_transition_action_event(
    std::uint32_t action, std::uint32_t event_code,
    std::uint32_t start_delay, std::uint32_t finish_delay) noexcept {
  auto& hooks = campaign_transition_event_dependencies();
  if (readable_runtime_trace_enabled()) {
    std::fprintf(stderr,
                 "campaign-event begin action=%08lx event=%lu "
                 "start-delay=%lu finish-delay=%lu\n",
                 static_cast<unsigned long>(action),
                 static_cast<unsigned long>(event_code),
                 static_cast<unsigned long>(start_delay),
                 static_cast<unsigned long>(finish_delay));
    std::fflush(stderr);
  }
  alignas(16) std::uint32_t resource[65]{};
  hooks.initialize_resource(resource);

  if (action >= 0x200U) {
    hooks.destroy_resource(resource, nullptr);
    return;
  }

  const auto unit = hooks.find_unit(action);
  if (unit.record == nullptr || unit.index == 0xFFU ||
      configuration_byte_0c(unit.record) != 2U) {
    hooks.destroy_resource(resource, nullptr);
    return;
  }

  std::uint8_t coordinates[2]{};
  (void)hooks.copy_coordinates(
      coordinates,
      reinterpret_cast<const std::uint8_t*>(
          hooks.coordinates(unit.record, nullptr)));
  hooks.set_origin(hooks.map, nullptr, coordinates[0], coordinates[1]);

  const auto camera_x =
      hooks.camera_x(hooks.map, nullptr) /
      static_cast<std::int32_t>(kTileWidth);
  const auto camera_y =
      hooks.camera_y(hooks.map, nullptr) /
      static_cast<std::int32_t>(kTileHeight);
  const std::uint32_t tile_x =
      static_cast<std::uint8_t>(
          static_cast<std::uint32_t>(coordinates[0]) -
          static_cast<std::uint32_t>(camera_x));
  const std::uint32_t tile_y =
      static_cast<std::uint8_t>(
          static_cast<std::uint32_t>(coordinates[1]) -
          static_cast<std::uint32_t>(camera_y));
  const std::int32_t pixel_x =
      static_cast<std::int32_t>(tile_x * kTileWidth);
  const std::int32_t sprite_y =
      static_cast<std::int32_t>(tile_y * kTileHeight);
  const std::int32_t pixel_y =
      sprite_y + 0x38;

  const auto score = hooks.score(unit.record, nullptr);
  const auto variant = hooks.variant(unit.record, nullptr);

  if (start_delay != 0U && event_code != 0U && event_code != 11U) {
    wait_ticks(hooks, 8U);
  }

  switch (event_code) {
    case 0U:
      hooks.render_map(
          hooks.map, nullptr,
          unsigned_saturating_subtract(tile_x, 1U),
          unsigned_saturating_subtract(tile_y, 1U), 3U, 3U);
      break;
    case 1U:
      load_sprite(
          hooks, resource, kSpecialSpriteArchive, score, 0x6900U);
      copy_asset(hooks, 0x8D00U, 0x4000U, kTilePixels);
      play_sound(hooks, 8);
      hooks.retain_frame();
      hooks.draw_tile(
          static_cast<std::int32_t>(tile_x),
          static_cast<std::int32_t>(tile_y));
      render_tile_unit(
          hooks, pixel_x, pixel_y, unit.index, 0x4000U);
      hooks.release_frame();
      break;
    case 2U:
      load_sprite(
          hooks, resource, kSpecialSpriteArchive, score, 0x6900U);
      render_space_event(hooks, variant);
      play_sound(hooks, 8);
      hooks.retain_frame();
      hooks.draw_tile(
          static_cast<std::int32_t>(tile_x),
          static_cast<std::int32_t>(tile_y));
      render_tile_unit(
          hooks, pixel_x, pixel_y, unit.index, 0x4000U);
      hooks.release_frame();
      break;
    case 3U:
      load_sprite(
          hooks, resource, kSpecialSpriteArchive, score, 0x6900U);
      copy_asset(hooks, 0x8400U, 0x4000U, kTilePixels);
      play_sound(hooks, 8);
      hooks.retain_frame();
      hooks.draw_tile(
          static_cast<std::int32_t>(tile_x),
          static_cast<std::int32_t>(tile_y));
      render_tile_unit(
          hooks, pixel_x, pixel_y, unit.index, 0x4000U);
      hooks.release_frame();
      break;
    case 4U:
      load_sprite(
          hooks, resource, kMovementSpriteArchive, score, 0x6900U);
      copy_asset(hooks, 0xBA00U, 0x4000U, kTilePixels);
      play_sound(hooks, 8);
      hooks.retain_frame();
      hooks.draw_tile(
          static_cast<std::int32_t>(tile_x),
          static_cast<std::int32_t>(tile_y));
      render_tile_unit(
          hooks, pixel_x, pixel_y, unit.index, 0x4000U);
      hooks.release_frame();
      break;
    case 5U:
      render_attack_event(
          hooks, resource, score, variant, pixel_x, sprite_y, unit.index);
      break;
    case 6U:
      load_sprite(
          hooks, resource, kAttackSpriteArchive, score, 0x6900U);
      prepare_attack_frames(hooks, variant, 0x4000U);
      render_attack_loop(
          hooks, pixel_x, sprite_y, unit.index, unit.record,
          true, false, 1U, 1U);
      break;
    case 7U:
      load_sprite(
          hooks, resource, kAttackSpriteArchive, score, 0x6900U);
      prepare_attack_frames(hooks, variant, 0x4000U);
      render_attack_loop(
          hooks, pixel_x, sprite_y, unit.index, unit.record,
          true, true, 2U, 2U);
      break;
    case 8U:
      render_movement_event(
          hooks, resource, score, unit.index, pixel_x, pixel_y);
      break;
    case 9U:
      render_charge_event(
          hooks, resource, score, unit.index, pixel_x, pixel_y);
      break;
    case 10U:
      render_special_event(
          hooks, resource, score, unit.index, pixel_x, sprite_y);
      break;
    case 11U:
      render_combined_event(
          hooks, resource, score, unit.index, pixel_x, pixel_y, true);
      break;
    case 12U:
      render_combined_event(
          hooks, resource, score, unit.index, pixel_x, pixel_y, false);
      break;
    default:
      break;
  }

  if (finish_delay != 0U && event_code != 0U && event_code != 11U) {
    wait_ticks(hooks, 8U);
  }

  if (readable_runtime_trace_enabled()) {
    std::fprintf(stderr, "campaign-event end event=%lu\n",
                 static_cast<unsigned long>(event_code));
    std::fflush(stderr);
  }
  hooks.destroy_resource(resource, nullptr);
}

}  // namespace caocao::native
