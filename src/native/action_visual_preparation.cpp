#include <caocao/native/action_visual_preparation.hpp>

#include <caocao/native/action_effect_sequence.hpp>
#include <caocao/native/action_attack_effect_presentation.hpp>
#include <caocao/native/action_map_refresh.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/map_camera_alignment.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/runtime_bridge_helpers.hpp>
#include <caocao/native/scene_group_record_addition.hpp>
#include <caocao/native/scene_lifecycle_members.hpp>
#include <caocao/native/scene_render_loop.hpp>
#include <caocao/native/scene_resource_loading.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/startup_allocation_layout.hpp>
#include <caocao/native/tile_lookup.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kRecordTable = 0x004B2C50U;
constexpr std::uintptr_t kCamera = 0x004B4250U;
constexpr std::uintptr_t kBitmapContainer = 0x004AE4C8U;
constexpr std::uintptr_t kResourceScene = 0x004917B0U;
constexpr std::uint32_t kEffectLimit = 0x44C00U;
constexpr char kEffectResource[] = {'M', 'E', 'F', 'F', '.', 'E', '5', 0};

// Native bytes beginning at 0x004866C0. The first 0x44 entries are the action
// class table exercised by every valid action type.
constexpr std::array<std::uint8_t, 256> kActionClassBytes{
    0x00, 0x01, 0x00, 0x64, 0x39, 0x02, 0x03, 0x02,
    0x65, 0x03, 0x04, 0x05, 0x04, 0x66, 0x04, 0x06,
    0x07, 0x06, 0x67, 0x08, 0x1F, 0x18, 0x20, 0x14,
    0x14, 0x15, 0x15, 0x12, 0x12, 0x13, 0x13, 0x19,
    0x19, 0x17, 0x17, 0x1A, 0x1A, 0x1B, 0x68, 0x09,
    0x0A, 0x09, 0x0A, 0x0A, 0x0B, 0x0C, 0x1C, 0x1C,
    0x1E, 0x0F, 0x0F, 0x10, 0x10, 0x0D, 0x0D, 0x0E,
    0x0E, 0x1D, 0xFF, 0xFF, 0xFF, 0x0D, 0x1F, 0x11,
    0x6A, 0x69, 0x6B, 0x6C, 0x00, 0x00, 0x00, 0x00,
    0x40, 0x71, 0x72, 0x74, 0x70, 0x6F, 0xAF, 0x80,
    0x1A, 0xEB, 0x46, 0x00, 0x1F, 0xE8, 0x46, 0x00,
    0x82, 0xE9, 0x46, 0x00, 0x6B, 0xEB, 0x46, 0x00,
    0xF0, 0xE2, 0x40, 0x00, 0xDB, 0xE9, 0x46, 0x00,
    0x10, 0xE3, 0x40, 0x00, 0x40, 0xE3, 0x40, 0x00,
    0x70, 0xE3, 0x40, 0x00, 0xD0, 0xE3, 0x40, 0x00,
    0x53, 0x50, 0x46, 0x00, 0xDF, 0x29, 0x46, 0x00,
    0xF7, 0x51, 0x46, 0x00, 0x30, 0xE2, 0x40, 0x00,
    0xA6, 0x44, 0x46, 0x00, 0xAF, 0x6E, 0x46, 0x00,
    0xB5, 0x70, 0x46, 0x00, 0xA5, 0x71, 0x46, 0x00,
    0x46, 0x71, 0x46, 0x00, 0x97, 0x4A, 0x46, 0x00,
    0x57, 0x7E, 0x46, 0x00, 0x6A, 0x77, 0x46, 0x00,
    0x40, 0xE2, 0x40, 0x00, 0xF5, 0x7E, 0x46, 0x00,
    0x21, 0x77, 0x46, 0x00, 0x1F, 0x4E, 0x46, 0x00,
    0x8E, 0x4F, 0x46, 0x00, 0xEF, 0x4F, 0x46, 0x00,
    0x90, 0x4E, 0x46, 0x00, 0x25, 0x52, 0x46, 0x00,
    0xB9, 0x52, 0x46, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xCB, 0xB3, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x2C, 0x01, 0x00, 0x00, 0xF4, 0x00, 0x00, 0x00,
    0x84, 0x01, 0x00, 0x00, 0x04, 0x01, 0x00, 0x00,
    0x2C, 0x01, 0x00, 0x00, 0x0A, 0x01, 0x00, 0x00,
    0x84, 0x01, 0x00, 0x00, 0x1A, 0x01, 0x00, 0x00,
    0xC8, 0x6A, 0x48, 0x00, 0xE0, 0x6A, 0x48, 0x00,
};

void __cdecl default_prepare_attack_animation(void* state) noexcept {
  present_action_attack_effect(static_cast<std::uint8_t*>(state), nullptr);
}

std::uint8_t* __cdecl default_record_coordinates(void* record) noexcept {
  return static_cast<std::uint8_t*>(record) + 6;
}

std::uint8_t* __cdecl default_copy_coordinates(
    std::uint8_t* destination, const std::uint8_t* source) noexcept {
  return copy_record_prefix(destination, source);
}

std::int32_t __cdecl default_camera_width(const void* camera) noexcept {
  return static_cast<std::int32_t>(field_u32_default_width(camera));
}

std::int32_t __cdecl default_camera_height(const void* camera) noexcept {
  return static_cast<std::int32_t>(field_u32_default_height(camera));
}

void __cdecl default_set_origin(
    void* camera, std::uint32_t x, std::uint32_t y) noexcept {
  set_map_origin(camera, nullptr, static_cast<std::uint8_t>(x),
                 static_cast<std::uint8_t>(y));
}

void __cdecl default_present_event(
    std::int32_t x, std::int32_t y) noexcept {
  present_scene_event(nullptr, nullptr, x, y);
}

void __cdecl default_play_effect_sequence(void* state) noexcept {
  play_action_effect_sequence(state, nullptr);
}

std::uint32_t __cdecl default_lookup_output(
    void* container, std::uint32_t offset, std::uint32_t first,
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
      reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(output)));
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

std::uint32_t __cdecl default_load_resource(
    void* scene, const char* path, std::uint32_t index,
    std::uint32_t output, std::uint32_t limit) noexcept {
  return load_scene_resource(
      scene, path, index, output, limit, kResourceDependencies);
}

std::uint8_t __cdecl default_append_records(
    void* scene, std::uint32_t count,
    const std::uint8_t* records) noexcept {
  return add_scene_group_records(
      scene, count, records, scene_group_record_addition_dependencies());
}

void __cdecl default_present_scene(
    void* scene, void* state, std::uint32_t finalize) noexcept {
  present_scene_render_loop(scene, state, finalize);
}

void __cdecl default_destroy_scene(void* scene) noexcept {
  destroy_scene_members(scene, nullptr);
}

void __cdecl default_retain_frame() noexcept {
  retain_render_frame();
}

void __cdecl default_refresh_record(void* record) noexcept {
  refresh_action_map(record, nullptr);
}

void __cdecl default_set_deadline(
    void* timing, std::uint32_t amount) noexcept {
  set_timing_deadline_default_set_deadline(timing, nullptr, amount);
}

constexpr ActionVisualDependencies kDefaults = {
    &default_prepare_attack_animation,
    &default_record_coordinates,
    &default_copy_coordinates,
    &default_camera_width,
    &default_camera_height,
    &default_set_origin,
    &tile_origin_pixels,
    &default_present_event,
    &default_play_effect_sequence,
    &default_lookup_output,
    &default_load_resource,
    &default_append_records,
    &default_present_scene,
    &default_destroy_scene,
    &default_retain_frame,
    &default_refresh_record,
    &default_set_deadline,
    &wait_for_timing,
    &release_render_frame,
};

ActionVisualDependencies dependencies = kDefaults;

std::uint8_t select_effect_class(
    ActionVisualDependencies& hooks, ActionVisualState* state,
    std::uint8_t effect_class) noexcept {
  if (effect_class <= 99U || effect_class == 0xFFU) {
    return effect_class;
  }
  switch (state->action) {
    case 0x03: return 1U;
    case 0x08: return 3U;
    case 0x0D: return 5U;
    case 0x12: return 7U;
    case 0x26:
      hooks.play_effect_sequence(state);
      return 0xFFU;
    case 0x40: return 0x16U;
    case 0x41: return 0x39U;
    case 0x42: return 0xFFU;
    case 0x43: return 0x0AU;
    default: return effect_class;
  }
}

void prepare_presentation_position(
    ActionVisualDependencies& hooks, ActionVisualState* state) noexcept {
  if (state->presentation_position == 0U) return;

  std::int32_t x = 0;
  std::int32_t y = 0;
  if (state->action == 0x42U || state->action == 0x43U) {
    x = hooks.camera_width(reinterpret_cast<void*>(kCamera)) / 2;
    y = hooks.camera_height(reinterpret_cast<void*>(kCamera)) / 2 + 0x38;
  } else {
    hooks.set_origin(
        reinterpret_cast<void*>(kCamera), state->coordinate_x,
        state->coordinate_y);
    auto* const coordinates = hooks.record_coordinates(
        reinterpret_cast<void*>(kRecordTable +
            static_cast<std::uintptr_t>(state->related_records[0]) * 0x24U));
    std::uint16_t packed = 0;
    packed = static_cast<std::uint16_t>(coordinates[0]) |
        static_cast<std::uint16_t>(
            static_cast<std::uint16_t>(coordinates[1]) << 8U);
    const auto origin = hooks.tile_origin(packed);
    x = static_cast<std::int32_t>(static_cast<std::uint32_t>(origin) + 0x18U);
    y = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(origin >> 32U) + 0x18U);
  }
  hooks.present_event(x, y);
  state->presentation_position = 0U;
}

void refresh_related_records(
    ActionVisualDependencies& hooks, const ActionVisualState* state) noexcept {
  std::uint32_t ticks = 5U;
  for (std::size_t index = 0;
       index < std::size(state->related_records) &&
       state->related_records[index] != 0xFFU;
       ++index) {
    const auto offset = static_cast<std::uintptr_t>(
        state->related_records[index]) * 0x24U;
    hooks.refresh_record(reinterpret_cast<void*>(kRecordTable + offset));
    ticks += 5U;
  }
  hooks.set_deadline(
      reinterpret_cast<void*>(0x004B1B18U),
      ticks < 0x14U ? ticks : 0x14U);
  hooks.wait_for_timing();
}

}  // namespace

ActionVisualDependencies& action_visual_dependencies() noexcept {
  return dependencies;
}

void reset_action_visual_dependencies() noexcept {
  dependencies = kDefaults;
}

void __fastcall prepare_action_visual_state(
    ActionVisualState* state, void*) noexcept {
  auto& hooks = dependencies;
  const auto effect_class = kActionClassBytes[state->action];

  if (state->action != 0x40U) {
    hooks.prepare_attack_animation(state);
  }

  const auto record_address = kRecordTable +
      static_cast<std::uintptr_t>(state->related_records[0]) * 0x24U;
  auto* const record = reinterpret_cast<void*>(record_address);
  (void)hooks.copy_coordinates(
      &state->coordinate_x, hooks.record_coordinates(record));

  prepare_presentation_position(hooks, state);

  const auto selected_class = select_effect_class(
      hooks, state, effect_class);
  if (selected_class != 0xFFU) {
    hooks.set_origin(
        reinterpret_cast<void*>(kCamera), state->coordinate_x,
        state->coordinate_y);
    const auto output = hooks.lookup_output(
        reinterpret_cast<void*>(kBitmapContainer), 0U, 0U, 4U);
    (void)hooks.load_resource(
        reinterpret_cast<void*>(kResourceScene), kEffectResource,
        static_cast<std::uint8_t>(selected_class), output, kEffectLimit);
    if (hooks.append_records(
            reinterpret_cast<void*>(kResourceScene), 0x74U,
            state->related_records) != 0U) {
      hooks.present_scene(
          reinterpret_cast<void*>(kResourceScene), state, 1U);
    }
    hooks.destroy_scene(reinterpret_cast<void*>(kResourceScene));
  }

  hooks.retain_frame();
  refresh_related_records(hooks, state);
  hooks.release_frame();
}

}  // namespace caocao::native
