#include <caocao/native/initialize_selected_action_display.hpp>

#include <caocao/native/action_condition_weight.hpp>
#include <caocao/native/action_effect_score.hpp>
#include <caocao/native/action_visual_preparation.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/scene_group_record_addition.hpp>
#include <caocao/native/scene_lifecycle_members.hpp>
#include <caocao/native/scene_render_loop.hpp>
#include <caocao/native/scene_resource_loading.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/startup_allocation_layout.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/weather_selection_update.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kDisplayState = 0x004B3D08U;
constexpr std::uintptr_t kResourceContainer = 0x004AE4C8U;
constexpr std::uintptr_t kResourceScene = 0x004917B0U;
constexpr std::uintptr_t kResourcePath = 0x0048BBF8U;
constexpr std::uintptr_t kSoundState = 0x004B69B0U;
constexpr std::uintptr_t kTimingDeadline = 0x004B1B18U;
constexpr std::uint32_t kEffectLimit = 0x44C00U;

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

std::uint8_t __fastcall default_direction_index(
    void* object, void*, std::uint32_t requested) noexcept {
  return direction_choice(object, requested);
}

std::uint8_t __fastcall default_current_direction(
    void* object, void*) noexcept {
  return direction_table_entry(object);
}

void __fastcall default_prepare_visual(void* object, void*) noexcept {
  prepare_action_visual_state(
      static_cast<ActionVisualState*>(object), nullptr);
}

std::int32_t __fastcall default_resource_handle(
    void* container, void*, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  return static_cast<std::int32_t>(container_extent_pointer(
      container, offset, first_index, count));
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

std::uint32_t __fastcall default_load_resource(
    void* scene, void*, std::uint32_t path, std::uint32_t index,
    std::uint32_t output, std::uint32_t limit) noexcept {
  return load_scene_resource(
      scene, reinterpret_cast<const char*>(
                 static_cast<std::uintptr_t>(path)),
      index, output, limit, kResourceDependencies);
}

std::uint8_t __fastcall default_add_record(
    void* scene, void*, std::uint32_t id) noexcept {
  return add_single_scene_group_record(
      scene, id, scene_group_record_addition_dependencies());
}

void __fastcall default_render_scene(
    void* scene, void*, std::uint32_t context,
    std::uint32_t finalize_presentation) noexcept {
  present_scene_render_loop(
      scene, reinterpret_cast<void*>(static_cast<std::uintptr_t>(context)),
      finalize_presentation);
}

void __fastcall default_destroy_scene(void* scene, void*) noexcept {
  destroy_scene_members(scene, nullptr);
}

void __fastcall default_play_sound(
    void* state, void*, std::int32_t sound,
    std::int32_t restart) noexcept {
  play_sound_reset(static_cast<DirectSoundState*>(state), sound, restart);
}

void __fastcall default_set_deadline(
    void* deadline, void*, std::uint32_t amount) noexcept {
  set_timing_deadline_default_set_deadline(deadline, nullptr, amount);
}

void __fastcall default_update_weather(
    void* state, void*, std::uint32_t requested) noexcept {
  update_weather_selection(state, nullptr, requested);
}

std::uint32_t __fastcall default_effect_score(
    const std::uint8_t* object, void*, std::uint32_t candidate) noexcept {
  return calculate_action_effect_score(object, nullptr, candidate);
}

std::uint32_t __fastcall default_condition_weight(
    const std::uint8_t* object, void*) noexcept {
  return action_condition_weight(object, nullptr);
}

constexpr SelectedActionDisplayDependencies kDefaultDependencies = {
    &default_direction_index,
    &default_current_direction,
    &default_prepare_visual,
    &default_resource_handle,
    &default_load_resource,
    &default_add_record,
    &default_render_scene,
    &default_destroy_scene,
    &default_play_sound,
    &default_set_deadline,
    &wait_for_timing,
    &default_update_weather,
    &default_effect_score,
    &default_condition_weight,
};

SelectedActionDisplayDependencies dependencies = kDefaultDependencies;

}  // namespace

SelectedActionDisplayDependencies&
selected_action_display_dependencies() noexcept {
  return dependencies;
}

void reset_selected_action_display_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall initialize_selected_action_display(
    void* object, void*) noexcept {
  auto& hooks = dependencies;
  auto* const bytes = static_cast<std::uint8_t*>(object);

  bytes[0x255U] = 0U;
  const auto action = bytes[0x00U];
  if (action == 0x3AU) {
    store_value<std::uint32_t>(
        object, 0x84U,
        hooks.direction_index(
            reinterpret_cast<void*>(kDisplayState), nullptr, 2U) & 0xFFU);
    bytes[0x255U] = 0xC0U;
  } else if (action == 0x3BU) {
    store_value<std::uint32_t>(
        object, 0x84U,
        hooks.direction_index(
            reinterpret_cast<void*>(kDisplayState), nullptr, 0U) & 0xFFU);
    bytes[0x255U] = 0xC1U;
  } else if (action == 0x3CU) {
    store_value<std::uint32_t>(
        object, 0x84U,
        hooks.direction_index(
            reinterpret_cast<void*>(kDisplayState), nullptr, 1U) & 0xFFU);
    bytes[0x255U] = 0xC2U;
  }

  hooks.prepare_visual(object, nullptr);
  if (bytes[0x255U] == 0U ||
      load_value<std::uint32_t>(object, 0x84U) ==
          hooks.current_direction(
              reinterpret_cast<void*>(kDisplayState), nullptr)) {
    const auto handle = hooks.resource_handle(
        reinterpret_cast<void*>(kResourceContainer), nullptr,
        0U, 0U, 4U);
    (void)hooks.load_resource(
        reinterpret_cast<void*>(kResourceScene), nullptr,
        static_cast<std::uint32_t>(kResourcePath), 0x2DU,
        static_cast<std::uint32_t>(handle), kEffectLimit);
    if (hooks.add_record(
            reinterpret_cast<void*>(kResourceScene), nullptr,
            bytes[0x01U]) != 0U) {
      hooks.render_scene(
          reinterpret_cast<void*>(kResourceScene), nullptr, 0U, 1U);
    }
    hooks.destroy_scene(
        reinterpret_cast<void*>(kResourceScene), nullptr);
  } else {
    hooks.play_sound(
        reinterpret_cast<void*>(kSoundState), nullptr, 0x86, 1);
    hooks.set_deadline(
        reinterpret_cast<void*>(kTimingDeadline), nullptr, 0x1EU);
    hooks.wait_for_timing();
    hooks.update_weather(
        reinterpret_cast<void*>(kDisplayState), nullptr,
        load_value<std::uint32_t>(object, 0x84U) & 0xFFU);
  }

  store_value<std::uint32_t>(
      object, 0x2D0U, hooks.effect_score(bytes, nullptr, 0U));
  store_value<std::uint32_t>(
      object, 0x2D4U, hooks.condition_weight(bytes, nullptr));
  store_value<std::uint32_t>(object, 0x4ACU, 1U);
}

}  // namespace caocao::native
