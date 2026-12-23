#include <caocao/native/packed_scene_effect.hpp>

#include <caocao/native/event_scene_helpers.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/map_camera_alignment.hpp>
#include <caocao/native/runtime_bridge_helpers.hpp>
#include <caocao/native/scene_lifecycle_members.hpp>
#include <caocao/native/scene_record_addition.hpp>
#include <caocao/native/scene_render_loop.hpp>
#include <caocao/native/scene_resource_loading.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/startup_allocation_layout.hpp>
#include <caocao/native/tile_lookup.hpp>
#include <caocao/native/trivial_calls.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kCamera = 0x004B4250U;
constexpr std::uintptr_t kResourceScene = 0x004917B0U;
constexpr std::uintptr_t kBitmapContainer = 0x004AE4C8U;
constexpr std::uintptr_t kEventReceiver = 0x00497AF8U;
constexpr const char kEffectResource[] = "MEFF.E5";
constexpr std::uint32_t kEffectLimit = 0x44C00U;

std::uint32_t __fastcall default_select(
    void* command, void* unused_edx, std::uint32_t selector) noexcept {
  return select_packed_value(command, unused_edx, selector);
}

void __fastcall default_set_origin(
    void* camera, void* unused_edx, std::uint32_t x,
    std::uint32_t y) noexcept {
  set_map_origin(camera, unused_edx, static_cast<std::uint8_t>(x),
                 static_cast<std::uint8_t>(y));
}

std::uint32_t __fastcall default_map_width(
    const void* camera, void*) noexcept {
  return field_u32_default_width(camera);
}

std::uint32_t __fastcall default_map_height(
    const void* camera, void*) noexcept {
  return field_u32_default_height(camera);
}

void __cdecl default_present_event(std::int32_t x, std::int32_t y) noexcept {
  present_scene_event(nullptr, nullptr, x, y);
}

void __fastcall default_load_event(
    void* receiver, void*, std::uint32_t request) noexcept {
  (void)load_event_scene(receiver, nullptr, request);
}

std::uint32_t __cdecl default_lookup_output() noexcept {
  return container_extent_pointer(
      reinterpret_cast<void*>(kBitmapContainer), 0U, 0U, 4U);
}

void __fastcall resource_destroy_scene(void* scene, void*) noexcept {
  destroy_scene_members(scene, nullptr);
}

void* __fastcall resource_initialize(SceneResourceRecord* record, void*) noexcept {
  return clear_first_u32_and_return(record);
}

std::uint32_t __fastcall resource_open(
    SceneResourceRecord* record, void*, const char* path) noexcept {
  return read_lzss_resource(record, path) ? 1U : 0U;
}

std::uint32_t __fastcall resource_decode(
    SceneResourceRecord* record, void*, std::uint32_t index,
    std::uint32_t output) noexcept {
  return decompress_lzss_resource(
      record, static_cast<std::int32_t>(index),
      reinterpret_cast<std::uint8_t*>(
          static_cast<std::uintptr_t>(output)));
}

std::uint32_t __fastcall resource_close(
    SceneResourceRecord* record, void*) noexcept {
  return close_owned_handle(reinterpret_cast<std::uint32_t*>(record));
}

std::uint32_t __fastcall resource_layout(
    void* scene, void*, const void* output) noexcept {
  return initialize_allocation_layout(scene, output);
}

void __fastcall resource_destroy_record(
    SceneResourceRecord* record, void*) noexcept {
  (void)destroy_action_record(reinterpret_cast<std::uint32_t*>(record));
}

constexpr SceneResourceLoadDependencies kResourceDependencies = {
    &resource_destroy_scene,
    &resource_initialize,
    &resource_open,
    &resource_decode,
    &resource_close,
    &resource_layout,
    &resource_destroy_record,
};

std::uint32_t __cdecl default_load_resource(
    void* scene, const char* path, std::uint32_t index,
    std::uint32_t output, std::uint32_t limit) noexcept {
  return load_scene_resource(
      scene, path, index, output, limit, kResourceDependencies);
}

std::uint8_t __cdecl default_append_position(
    void* scene, std::int32_t x, std::int32_t y) noexcept {
  const std::array<std::int32_t, 2> positions{x, y};
  return add_scene_records(scene, 1U, positions.data());
}

void __cdecl default_render_resource_scene(void* scene) noexcept {
  present_scene_render_loop(scene, nullptr, 0U);
}

void __cdecl default_reset_resource_scene(void* scene) noexcept {
  destroy_scene_members(scene, nullptr);
}

PackedSceneEffectDependencies kDefaultDependencies = {
    &default_select,
    &default_set_origin,
    &tile_origin_pixels,
    &default_map_width,
    &default_map_height,
    &default_present_event,
    &default_load_event,
    &default_lookup_output,
    &default_load_resource,
    &default_append_position,
    &default_render_resource_scene,
    &default_reset_resource_scene,
};

PackedSceneEffectDependencies dependencies = kDefaultDependencies;

std::int32_t signed_value(std::uint32_t value) noexcept {
  std::int32_t result = 0;
  std::memcpy(&result, &value, sizeof(result));
  return result;
}

void dispatch_effect(
    const PackedSceneEffectDependencies& hooks, std::uint16_t effect,
    std::int32_t x, std::int32_t y) noexcept {
  if (effect == 0x6DU) {
    hooks.present_event(x, y);
    return;
  }

  if (effect < 100U) {
    const auto output = hooks.lookup_output();
    (void)hooks.load_resource(
        reinterpret_cast<void*>(kResourceScene), kEffectResource,
        static_cast<std::uint8_t>(effect),
        output, kEffectLimit);
    if (hooks.append_position(
            reinterpret_cast<void*>(kResourceScene), x, y) != 0U) {
      hooks.render_resource_scene(
          reinterpret_cast<void*>(kResourceScene));
    }
    hooks.reset_resource_scene(
        reinterpret_cast<void*>(kResourceScene));
    return;
  }

  hooks.load_event(
      reinterpret_cast<void*>(kEventReceiver), nullptr,
      static_cast<std::uint8_t>(effect));
}

}  // namespace

PackedSceneEffectDependencies& packed_scene_effect_dependencies() noexcept {
  return dependencies;
}

void reset_packed_scene_effect_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl dispatch_packed_scene_effect(void* command) noexcept {
  return dispatch_packed_scene_effect_with_hooks(command, dependencies);
}

std::uint32_t __cdecl dispatch_packed_scene_effect_with_hooks(
    void* command, const PackedSceneEffectDependencies& hooks) noexcept {
  constexpr std::array<std::uint32_t, 4> kSelectors{
      4U, 4U, 0x4BU, 0x26U};
  std::array<std::uint16_t, 4> values{};
  for (std::size_t index = 0; index < values.size(); ++index) {
    values[index] = static_cast<std::uint16_t>(
        hooks.select_value(command, nullptr, kSelectors[index]));
    if (values[index] == 0x8000U) return 5U;
  }

  const auto effect = values[2];
  if (effect == 0xFFFFU) return 0U;

  const auto x = static_cast<std::uint8_t>(values[0]);
  const auto y = static_cast<std::uint8_t>(values[1]);
  if (values[3] != 0U) {
    hooks.set_origin(
        reinterpret_cast<void*>(kCamera), nullptr, x, y);
  }

  const auto packed = static_cast<std::uint16_t>(
      static_cast<std::uint16_t>(x) |
      static_cast<std::uint16_t>(static_cast<std::uint16_t>(y) << 8U));
  const auto origin = hooks.tile_origin(packed);
  const auto screen_x = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(origin) + 0x18U);
  const auto screen_y = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(origin >> 32U) + 0x18U);
  if (screen_x < 0) return 1U;

  const auto width = signed_value(
      hooks.map_width(reinterpret_cast<void*>(kCamera), nullptr));
  if (screen_x >= width || screen_y <= 0x37) return 1U;

  const auto height_bits =
      hooks.map_height(reinterpret_cast<void*>(kCamera), nullptr);
  const auto height_limit = signed_value(height_bits + 0x38U);
  if (screen_y >= height_limit) return 1U;

  dispatch_effect(hooks, effect, screen_x, screen_y);
  return 1U;
}

}  // namespace caocao::native
