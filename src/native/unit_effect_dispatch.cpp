#include <caocao/native/unit_effect_dispatch.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/map_camera_alignment.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/scene_group_record_addition.hpp>
#include <caocao/native/scene_lifecycle_members.hpp>
#include <caocao/native/scene_record_addition.hpp>
#include <caocao/native/scene_render_loop.hpp>
#include <caocao/native/scene_resource_loading.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/startup_allocation_layout.hpp>
#include <caocao/native/tile_lookup.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kEffectScene = 0x004917B0U;
constexpr std::uintptr_t kEffectBitmapContainer = 0x004AE4C8U;
constexpr std::uintptr_t kCamera = 0x004B4250U;
constexpr const char* kEffectResource = "MEFF.E5";
constexpr std::uint32_t kEffectOutputLimit = 0x44C00U;

std::uint8_t* effect_probe_record(std::uint32_t unit_index) noexcept {
  auto* record = differential_unit_record(unit_index & 0xffU);
  if (record != nullptr) return record;
  static std::array<std::uint8_t, 0x24> fallback{};
  return fallback.data();
}

const std::uint8_t* __cdecl default_record_for_unit(
    std::uint32_t unit_index) noexcept {
  return effect_probe_record(unit_index);
}

const std::uint8_t* __fastcall default_record_coordinates(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return reinterpret_cast<const std::uint8_t*>(
      pointer_offset_default_coordinates(record));
}

std::uint8_t __fastcall default_attack(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u8_default_field_18(record);
}

std::uint8_t __fastcall default_defense(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u8_default_field_19(record);
}

std::uint8_t __fastcall default_spirit(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u8_default_byte_1a(record);
}

std::uint8_t __fastcall default_burst(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u8_default_byte_1b(record);
}

std::uint8_t __fastcall default_morale(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u8_default_byte_1c(record);
}

std::uint8_t __fastcall default_movement(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u8_default_byte_1d(record);
}

void __cdecl default_configure_camera(
    std::uint32_t x, std::uint32_t y) noexcept {
  set_map_origin(
      reinterpret_cast<void*>(kCamera), nullptr,
      static_cast<std::uint8_t>(x), static_cast<std::uint8_t>(y));
}

std::uintptr_t __fastcall default_lookup(
    void*, void*, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  return static_cast<std::uintptr_t>(container_extent_pointer(
      reinterpret_cast<void*>(kEffectBitmapContainer), offset, first_index,
      count));
}

void __fastcall default_resource_destroy_scene(
    void* scene, void* unused_edx) noexcept {
  destroy_scene_members(scene, unused_edx);
}

void* __fastcall default_resource_initialize(
    SceneResourceRecord* resource, void* unused_edx) noexcept {
  (void)unused_edx;
  return clear_first_u32_and_return(resource);
}

std::uint32_t __fastcall default_resource_open(
    SceneResourceRecord* resource, void* unused_edx,
    const char* path) noexcept {
  (void)unused_edx;
  return read_lzss_resource(resource, path) ? 1U : 0U;
}

std::uint32_t __fastcall default_resource_decode(
    SceneResourceRecord* resource, void* unused_edx, std::uint32_t index,
    std::uint32_t output) noexcept {
  (void)unused_edx;
  return decompress_lzss_resource(
      resource, static_cast<std::int32_t>(index),
      reinterpret_cast<std::uint8_t*>(
          static_cast<std::uintptr_t>(output)));
}

std::uint32_t __fastcall default_resource_close(
    SceneResourceRecord* resource, void* unused_edx) noexcept {
  (void)unused_edx;
  return close_owned_handle(
      reinterpret_cast<std::uint32_t*>(resource));
}

std::uint32_t __fastcall default_resource_layout(
    void* scene, void* unused_edx, const void* output) noexcept {
  (void)unused_edx;
  return initialize_allocation_layout(scene, output);
}

void __fastcall default_resource_destroy(
    SceneResourceRecord* resource, void* unused_edx) noexcept {
  (void)unused_edx;
  (void)destroy_action_record(
      reinterpret_cast<std::uint32_t*>(resource));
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

std::uint8_t __cdecl default_add_record(
    void* scene, std::uint32_t unit_index) noexcept {
  return add_single_scene_group_record(
      scene, unit_index, scene_group_record_addition_dependencies());
}

void __cdecl default_present_scene(
    void* scene, std::uint32_t render_context,
    std::uint32_t finalize_presentation) noexcept {
  present_scene_render_loop(
      scene,
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(render_context)),
      finalize_presentation);
}

void __cdecl default_destroy_scene(void* scene) noexcept {
  destroy_scene_members(scene, nullptr);
}

std::uint32_t __fastcall default_action_index(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_add_available_actions(record);
}

void __cdecl default_toggle_action(std::uint32_t action) noexcept {
  toggle_action_selection(action);
}

constexpr UnitEffectDependencies kDefaultDependencies = {
    &default_record_for_unit,
    &default_record_coordinates,
    &default_configure_camera,
    &tile_origin_pixels,
    &default_attack,
    &default_defense,
    &default_spirit,
    &default_burst,
    &default_morale,
    &default_movement,
    &default_lookup,
    &default_load_resource,
    &default_add_record,
    &default_present_scene,
    &default_destroy_scene,
    &default_action_index,
    &default_toggle_action,
};

UnitEffectDependencies dependencies = kDefaultDependencies;

std::uint8_t select_effect(
    const UnitEffectDependencies& hooks, const std::uint8_t* record,
    std::uint8_t comparison_mode, std::uint8_t comparison_value,
    bool unit_is_ff) noexcept {
  std::uint8_t attribute = 0U;
  switch (comparison_mode) {
    case 0:
      attribute = unit_is_ff ? 0U : hooks.attack_unit_effect_dependencies(record, nullptr);
      if (comparison_value < attribute) return 0x27U;
      if (attribute < comparison_value) return 0x22U;
      return 0xffU;
    case 1:
      attribute = unit_is_ff ? 0U : hooks.defense(record, nullptr);
      if (comparison_value < attribute) return 0x28U;
      if (attribute < comparison_value) return 0x23U;
      return 0xffU;
    case 2:
      attribute = unit_is_ff ? 0U : hooks.spirit(record, nullptr);
      if (comparison_value < attribute) return 0x27U;
      if (attribute < comparison_value) return 0x22U;
      return 0xffU;
    case 3:
      attribute = unit_is_ff ? 0U : hooks.burst(record, nullptr);
      if (comparison_value < attribute) return 0x29U;
      if (attribute < comparison_value) return 0x24U;
      return 0xffU;
    case 4:
      attribute = unit_is_ff ? 0U : hooks.morale(record, nullptr);
      if (comparison_value < attribute) return 0x2aU;
      if (attribute < comparison_value) return 0x25U;
      return 0xffU;
    case 5:
      attribute = unit_is_ff ? 0U : hooks.movement_unit_effect_dependencies(record, nullptr);
      if (comparison_value < attribute) return 0x2fU;
      if (attribute < comparison_value) return 0x2eU;
      return 0xffU;
    case 6:
      if ((comparison_value & 0x80U) != 0U) return 0x2cU;
      attribute = 0xffU;
      if ((comparison_value & 2U) != 0U) attribute = 0x32U;
      if ((comparison_value & 4U) != 0U) attribute = 0x33U;
      if ((comparison_value & 8U) != 0U) attribute = 0x30U;
      if ((comparison_value & 0x10U) != 0U) attribute = 0x31U;
      return attribute;
    default:
      return 0xffU;
  }
}

}  // namespace

UnitEffectDependencies& unit_effect_dependencies() noexcept {
  return dependencies;
}

void reset_unit_effect_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl dispatch_unit_effect(
    std::uint32_t unit_index, std::uint32_t comparison_mode,
    std::uint32_t comparison_value) noexcept {
  auto& hooks = dependencies;
  const auto unit = static_cast<std::uint8_t>(unit_index);
  if (readable_runtime_trace_enabled()) {
    std::fprintf(stderr, "unit-effect-start unit=%u mode=%lu value=%lu\n", static_cast<unsigned int>(unit), static_cast<unsigned long>(comparison_mode), static_cast<unsigned long>(comparison_value));
    std::fflush(stderr);
  }
  const auto* const record = hooks.record_for_unit(unit);
  std::uint16_t coordinates = 0U;
  std::memcpy(&coordinates,
              hooks.record_coordinates(record, nullptr),
              sizeof(coordinates));
  const auto x = static_cast<std::uint8_t>(coordinates);
  const auto y = static_cast<std::uint8_t>(coordinates >> 8U);

  hooks.configure_camera(x, y);
  (void)hooks.tile_origin(coordinates);

  const auto effect = select_effect(
      hooks, record, static_cast<std::uint8_t>(comparison_mode),
      static_cast<std::uint8_t>(comparison_value), unit == 0xffU);
  if (readable_runtime_trace_enabled()) {
    std::fprintf(stderr, "unit-effect-stage=selected effect=%u\n", static_cast<unsigned int>(effect));
    std::fflush(stderr);
  }
  if (effect != 0xffU) {
    if (readable_runtime_trace_enabled()) {
      std::fprintf(stderr, "unit-effect-stage=load-start effect=%u\n", static_cast<unsigned int>(effect));
      std::fflush(stderr);
    }
    const auto output = hooks.lookup_container(
        reinterpret_cast<void*>(kEffectBitmapContainer), nullptr, 0U, 0U,
        4U);
    (void)hooks.load_resource(
        reinterpret_cast<void*>(kEffectScene), kEffectResource, effect,
        static_cast<std::uint32_t>(output), kEffectOutputLimit);
    if (readable_runtime_trace_enabled()) {
      std::fprintf(stderr, "unit-effect-stage=load-complete effect=%u\n", static_cast<unsigned int>(effect));
      std::fflush(stderr);
    }
    if (hooks.add_record(reinterpret_cast<void*>(kEffectScene),
                         unit) != 0U) {
      if (readable_runtime_trace_enabled()) {
        std::fprintf(stderr, "unit-effect-stage=present-start effect=%u\n", static_cast<unsigned int>(effect));
        std::fflush(stderr);
      }
      hooks.present_scene(reinterpret_cast<void*>(kEffectScene), 0U, 1U);
      if (readable_runtime_trace_enabled()) {
        std::fprintf(stderr, "unit-effect-stage=present-complete effect=%u\n", static_cast<unsigned int>(effect));
        std::fflush(stderr);
      }
    }
    hooks.destroy_scene(reinterpret_cast<void*>(kEffectScene));
    if (readable_runtime_trace_enabled()) {
      std::fprintf(stderr, "unit-effect-stage=destroy-complete\n");
      std::fflush(stderr);
    }
  }

  const auto action = hooks.action_index(record, nullptr);
  if (readable_runtime_trace_enabled()) {
    std::fprintf(stderr, "unit-effect-stage=toggle-start action=%lu\n", static_cast<unsigned long>(action));
    std::fflush(stderr);
  }
  hooks.toggle_action(action);
  if (readable_runtime_trace_enabled()) {
    std::fprintf(stderr, "unit-effect-stage=complete\n");
    std::fflush(stderr);
  }
}

}  // namespace caocao::native
