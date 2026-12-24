#include <caocao/native/action_attack_effect_presentation.hpp>

#include <caocao/native/action_form_tile.hpp>
#include <caocao/native/action_map_refresh.hpp>
#include <caocao/native/action_unit_selection.hpp>
#include <caocao/native/dialog_support.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/game_time.hpp>
#include <caocao/native/item_card_overlay.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/map_camera_alignment.hpp>
#include <caocao/native/map_camera_origin_motion.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/startup_title_scene.hpp>
#include <caocao/native/tile_lookup.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/unit_sprite_render.hpp>
#include <caocao/native/window_startup_forwarders.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uintptr_t kImageContainer = 0x004AE4C8U;
constexpr std::uintptr_t kTimingObject = 0x004B1B18U;
constexpr std::uintptr_t kSoundState = 0x004B69B0U;
constexpr std::uintptr_t kCameraObject = 0x004B4250U;
constexpr std::uintptr_t kActionStateBase = 0x004AF4C0U;
constexpr std::uint32_t kActionStateStride = 0x46U;
constexpr std::uintptr_t kTitleActionFormat = 0x0048B8A8U;
constexpr char kUnitAttackPath[] = "UNIT_ATK.E5";

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0U;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void* unit_record(std::uint8_t index) noexcept {
  return reinterpret_cast<void*>(
      kUnitRecordBase + static_cast<std::uint32_t>(index) * kUnitRecordStride);
}

void* __fastcall default_construct_resource(void* resource, void*) noexcept {
  return clear_first_u32_and_return(resource);
}

bool __fastcall default_open_resource(
    void* resource, void*, const char* path) noexcept {
  return load_lzss_window(resource, path);
}

std::uint32_t __fastcall default_decode_resource(
    void* resource, void*, std::int32_t index, void* output) noexcept {
  return decompress_lzss_resource(
      resource, index, static_cast<std::uint8_t*>(output));
}

std::uint32_t __fastcall default_close_resource(
    std::uint32_t* resource) noexcept {
  return close_owned_handle(resource);
}

std::uint32_t __fastcall default_lookup_container(
    void* container, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  return container_extent_pointer(container, offset, first_index, count);
}

std::uint8_t __fastcall default_action_icon(
    const void* record, void* unused_edx, std::uint32_t source) noexcept {
  return record_action_icon(
      static_cast<const std::uint32_t*>(record), unused_edx, source);
}

void __fastcall default_set_deadline(
    void* timing, void*, std::uint32_t amount) noexcept {
  set_timing_deadline_default_set_deadline(timing, nullptr, amount);
}

void __fastcall default_play_sound(
    void* state, std::int32_t sound, std::int32_t restart) noexcept {
  play_sound_reset(static_cast<DirectSoundState*>(state), sound, restart);
}

std::uint8_t* __fastcall default_coordinates(
    const void* record, void*) noexcept {
  return reinterpret_cast<std::uint8_t*>(
      pointer_offset_default_coordinates(record));
}

std::uint8_t* __fastcall default_copy_coordinates(
    std::uint8_t* destination, void*, const std::uint8_t* source) noexcept {
  return copy_record_prefix(destination, source);
}

void __fastcall default_set_map_origin(
    void* camera, void*, std::uint32_t x, std::uint32_t y) noexcept {
  set_map_origin(camera, nullptr, static_cast<std::uint8_t>(x),
                 static_cast<std::uint8_t>(y));
}

void __fastcall default_prepare_map_origin(void* camera, void*) noexcept {
  prepare_map_origin_motion(camera, nullptr);
}

void __fastcall default_store_record_byte_0f(
    void* record, void*, std::uint32_t value) noexcept {
  set_record_byte_0f(static_cast<std::uint8_t*>(record), value);
}

void __cdecl default_select_unit_image(
    std::uint8_t unit, std::uint8_t mode) noexcept {
  select_unit_action_image(unit, mode);
}

void __fastcall default_refresh_action_map(void* record, void*) noexcept {
  refresh_action_map(record, nullptr);
}

std::uint8_t __fastcall default_state_byte(
    const void* record, void*) noexcept {
  return field_u8_default_state(record);
}

void __cdecl default_reverse_rows(
    std::uint16_t width, std::int32_t rows, std::uintptr_t source,
    std::uintptr_t destination) noexcept {
  reverse_dialog_rows(width, rows, source, destination);
}

std::uint16_t* __cdecl default_camera_relative_tile(
    std::uint16_t* output, std::uint32_t packed) noexcept {
  return camera_relative_tile(output, packed);
}

void __cdecl default_capture_surface(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept {
  capture_surface_forward(x, y, width, height, bitmap);
}

void __cdecl default_draw_tile(std::int32_t x, std::int32_t y) noexcept {
  draw_action_form_tile(x, y);
}

void __cdecl default_render_unit(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t unit,
    const std::uint8_t* bitmap) noexcept {
  render_unit_image(x, y, width, height, unit, bitmap);
}

std::uint32_t __cdecl default_run_title_action(
    std::uint32_t mode, const void* format,
    std::uintptr_t argument) noexcept {
  const std::array<std::uint32_t, 2> arguments = {
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(format)),
      static_cast<std::uint32_t>(argument)};
  return execute_title_menu_action(mode, arguments.data());
}

std::uintptr_t __fastcall default_pointer_self(
    const void* object, void*) noexcept {
  return pointer_self(object);
}

void __cdecl default_draw_offset_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap,
    std::uint32_t surface_state) noexcept {
  draw_map_offset_bitmap(x, y, width, height, bitmap, surface_state);
}

const AttackEffectPresentationDependencies kDefaultDependencies = {
    &default_construct_resource,
    &default_open_resource,
    &default_decode_resource,
    &default_close_resource,
    &default_lookup_container,
    &default_action_icon,
    &default_set_deadline,
    &default_play_sound,
    &default_coordinates,
    &default_copy_coordinates,
    &default_set_map_origin,
    &retain_render_frame,
    &default_prepare_map_origin,
    &default_store_record_byte_0f,
    &default_select_unit_image,
    &default_refresh_action_map,
    &default_state_byte,
    &default_reverse_rows,
    &default_camera_relative_tile,
    &tile_origin_pixels,
    &default_capture_surface,
    &default_draw_tile,
    &default_render_unit,
    &release_render_frame,
    &wait_for_timing,
    &tick_count_divided_by_50,
    &default_run_title_action,
    &default_pointer_self,
    &default_draw_offset_bitmap,
    &default_close_resource,
    reinterpret_cast<void*>(kImageContainer),
    reinterpret_cast<void*>(kTimingObject),
    reinterpret_cast<void*>(kSoundState),
    reinterpret_cast<void*>(kCameraObject),
    reinterpret_cast<void*>(kActionStateBase),
    kUnitAttackPath,
};

AttackEffectPresentationDependencies dependencies = kDefaultDependencies;

std::uintptr_t lookup(
    AttackEffectPresentationDependencies& hooks,
    std::uint32_t offset) noexcept {
  return static_cast<std::uintptr_t>(hooks.lookup_container(
      hooks.image_container, offset, 0U, 4U));
}

} // namespace

AttackEffectPresentationDependencies&
attack_effect_presentation_dependencies() noexcept {
  return dependencies;
}

void reset_attack_effect_presentation_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall present_action_attack_effect(
    std::uint8_t* object, void*) noexcept {
  auto& hooks = dependencies;
  const auto source = object[1U];
  auto* const source_record = unit_record(source);

  std::array<std::uint32_t, 65U> resource{};
  (void)hooks.construct_resource(resource.data(), nullptr);
  (void)hooks.open_resource(
      resource.data(), nullptr, hooks.unit_attack_path);
  const auto output = lookup(hooks, 0x1000U);
  const auto icon = hooks.action_icon(source_record, nullptr, source);
  (void)hooks.decode_resource(
      resource.data(), nullptr, icon,
      reinterpret_cast<void*>(output));
  (void)hooks.close_resource(
      reinterpret_cast<std::uint32_t*>(resource.data()));
  hooks.set_deadline(hooks.timing_object, nullptr, 8U);
  hooks.play_sound(hooks.sound_state, 8, 1);

  if ((object[0x254U] & 0xC0U) != 0xC0U) {
    const auto candidate = object[0x0DU];
    auto* const candidate_coordinates =
        hooks.coordinates(unit_record(candidate), nullptr);
    (void)hooks.copy_coordinates(object + 0x2CBU, nullptr,
                                 candidate_coordinates);
    hooks.set_map_origin(hooks.camera, nullptr, object[0x2CBU],
                         object[0x2CCU]);
  }

  hooks.retain_frame();
  hooks.prepare_map_origin(hooks.camera, nullptr);
  if (object[0U] == 0x43U || object[0U] == 0x42U) {
    hooks.store_record_byte_0f(source_record, nullptr, 2U);
  } else {
    hooks.select_unit_image(source, object[0x0DU]);
  }
  hooks.refresh_action_map(source_record, nullptr);

  const auto state = hooks.state_byte(source_record, nullptr);
  std::uint32_t image_offset = 0x1000U;
  switch (state) {
    case 0U:
      image_offset += 0x4000U;
      break;
    case 1U: {
      image_offset += 0x8000U;
      const auto destination = lookup(hooks, image_offset + 0x1000U);
      const auto source_block = lookup(hooks, image_offset);
      hooks.reverse_rows(0x40U, 0x40, source_block, destination);
      image_offset += 0x1000U;
      break;
    }
    case 2U:
      break;
    case 3U:
      image_offset += 0x8000U;
      break;
    default:
      break;
  }

  const auto* const source_coordinates = hooks.coordinates(source_record, nullptr);
  std::uint16_t packed = 0U;
  std::memcpy(&packed, source_coordinates, sizeof(packed));
  std::uint16_t relative = 0U;
  (void)hooks.camera_relative_tile(&relative, packed);
  const auto origin = hooks.tile_origin(packed);
  const auto x = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(origin) - 8U);
  const auto y = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(origin >> 32U) - 8U);
  const auto capture_bitmap = lookup(hooks, 0U);
  hooks.capture_surface(
      x, y, 0x40U, 0x40,
      reinterpret_cast<std::uint8_t*>(capture_bitmap));
  hooks.draw_tile(relative & 0xFFU, relative >> 8U);
  const auto effect_bitmap = lookup(hooks, image_offset);
  hooks.render_unit(
      x, y, 0x40U, 0x40, source,
      reinterpret_cast<const std::uint8_t*>(effect_bitmap));
  hooks.release_frame();
  hooks.wait_for_timing();

  const auto started = hooks.clock();
  hooks.play_sound(hooks.sound_state, 0x27, 1);
  const auto action_state = reinterpret_cast<const void*>(
      reinterpret_cast<std::uintptr_t>(hooks.action_state_base) +
      static_cast<std::uint32_t>(object[0U]) * kActionStateStride);
  const auto action_pointer = hooks.pointer_self(action_state, nullptr);
  (void)hooks.run_title_action(
      2U, reinterpret_cast<const void*>(kTitleActionFormat), action_pointer);
  const auto elapsed = hooks.clock() - started;
  const auto remaining = static_cast<std::int32_t>(0x14U - elapsed);
  if (remaining > 0) {
    hooks.set_deadline(
        hooks.timing_object, nullptr, static_cast<std::uint32_t>(remaining));
  }
  hooks.wait_for_timing();

  const auto final_bitmap = lookup(hooks, 0U);
  hooks.draw_offset_bitmap(
      x, y, 0x40U, 0x40,
      reinterpret_cast<const std::uint8_t*>(final_bitmap), 0U);
  (void)hooks.destroy_resource(
      reinterpret_cast<std::uint32_t*>(resource.data()));
}

} // namespace caocao::native
