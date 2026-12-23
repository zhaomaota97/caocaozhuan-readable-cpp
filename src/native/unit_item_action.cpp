#include <caocao/native/unit_item_action.hpp>

#include <caocao/native/action_form_tile.hpp>
#include <caocao/native/action_image_refresh.hpp>
#include <caocao/native/action_map_refresh.hpp>
#include <caocao/native/action_record_operations.hpp>
#include <caocao/native/action_range.hpp>
#include <caocao/native/action_records.hpp>
#include <caocao/native/action_unit_image_effect.hpp>
#include <caocao/native/action_upgrade_requirement.hpp>
#include <caocao/native/action_value_display.hpp>
#include <caocao/native/bitmap_surface.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/memory_copy.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/startup_title_scene.hpp>
#include <caocao/native/tile_lookup.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/unit_action_selection.hpp>
#include <caocao/native/unit_sprite_render.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint8_t kInvalidUnit = 0xFFU;
constexpr std::uintptr_t kActionWindow = 0x004B5DF0U;
constexpr std::uintptr_t kImageContainer = 0x004AE4C8U;
constexpr std::uintptr_t kSoundState = 0x004B69B0U;
constexpr std::uintptr_t kTimingState = 0x004B1B18U;
constexpr std::uintptr_t kActionNames = 0x0048BEA8U;
constexpr std::uintptr_t kRequirementRows = 0x004AF4C0U;
constexpr std::uint32_t kRequirementStride = 0x46U;
constexpr const char* kUnitSpecialResource = "UNIT_SPC.E5";

std::uint8_t __fastcall default_select_unit(
    void* window, void* unused_edx, std::uint32_t source,
    std::uint32_t range, std::uint32_t interaction,
    std::uint32_t class_index) noexcept {
  return select_unit_action(
      window, unused_edx, static_cast<std::uint8_t>(source),
      static_cast<std::uint8_t>(range),
      static_cast<std::uint8_t>(interaction),
      static_cast<std::uint8_t>(class_index));
}

std::uint32_t __fastcall default_action_record_index(
    const void* unit_record, void*) noexcept {
  return field_u32_add_available_actions(unit_record);
}

void __fastcall default_render_effect(
    void* object, void* unused_edx, char effect) noexcept {
  show_action_unit_image_effect(object, unused_edx, effect);
}

std::uint8_t __fastcall default_action_class(
    const void* record, void*) noexcept {
  return record_byte_2b(static_cast<const std::uint8_t*>(record));
}

std::uint8_t __fastcall default_unit_action_class(
    const void* unit_record, void*) noexcept {
  return static_cast<std::uint8_t>(
      action_class_default_action_class(unit_record, nullptr));
}

std::uint8_t __fastcall default_class_table_byte(
    const void* record, void*, std::int32_t index) noexcept {
  return record_indexed_byte_02(
      static_cast<const std::uint8_t*>(record), index);
}

std::uint8_t __fastcall default_requirement_byte(
    const void* record, void*, std::int32_t index) noexcept {
  return record_indexed_byte_11(
      static_cast<const std::uint8_t*>(record), index);
}

std::uint8_t __fastcall default_action_level(
    const void* record, void*) noexcept {
  return record_byte_2c(static_cast<const std::uint8_t*>(record));
}

std::uint8_t __fastcall default_action_icon(
    const void* unit_record, void*, std::uint32_t selected_unit) noexcept {
  return record_action_icon(
      static_cast<const std::uint32_t*>(unit_record), nullptr,
      selected_unit);
}

const void* __fastcall default_action_name_text(
    void* action_record, void*) noexcept {
  return copy_nondigits(action_record);
}

void __fastcall default_apply_limit_500(
    void* unit_record, void* unused_edx, std::uint32_t limit) noexcept {
  action_record_apply_score_cap_500(
      static_cast<std::uint32_t*>(unit_record), unused_edx, limit);
}

void __fastcall default_apply_limit_250(
    void* unit_record, void* unused_edx, std::uint32_t limit) noexcept {
  action_record_apply_score_cap(
      static_cast<std::uint32_t*>(unit_record), unused_edx, limit);
}

std::uint16_t __fastcall default_action_word(
    const void* record, void*) noexcept {
  return record_word_mask_0fff(static_cast<const std::uint8_t*>(record));
}

void __fastcall default_transition(
    void* receiver, void*, std::uint32_t value,
    std::uint32_t action, std::uint32_t first,
    std::uint32_t second) noexcept {
  using Entry = void(__fastcall*)(
      void*, void*, std::uint32_t, std::uint32_t,
      std::uint32_t, std::uint32_t);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0045778FU))(
      receiver, nullptr, value, action, first, second);
}

bool __fastcall default_open_resource(
    void* resource, void*, const char* path) noexcept {
  return read_lzss_resource(resource, path);
}

std::uint32_t __fastcall default_container_at(
    void* container, void*, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  return container_extent_pointer(
      container, offset, first_index, count);
}

std::uint32_t __fastcall default_decode_resource(
    void* resource, void*, std::int32_t index,
    void* output) noexcept {
  return decompress_lzss_resource(
      resource, index, static_cast<std::uint8_t*>(output));
}

void __cdecl default_copy(
    void* destination, const void* source,
    std::uint32_t size) noexcept {
  copy_bytes(source, destination, size);
}

void __fastcall default_store_action_progress(
    void* action_record, void*, std::uint32_t value) noexcept {
  store_u8_invoke_slot_8(action_record, value);
}

std::uint32_t __fastcall default_close_resource(
    void* resource) noexcept {
  return close_owned_handle(static_cast<std::uint32_t*>(resource));
}

std::uint32_t __fastcall default_destroy_resource(
    void* resource) noexcept {
  return destroy_action_record(static_cast<std::uint32_t*>(resource));
}

std::uintptr_t __fastcall default_unit_coordinates(
    const void* unit_record, void*) noexcept {
  return pointer_offset_default_coordinates(unit_record);
}

void __fastcall default_play_sound(
    void* sound_state, void*, std::int32_t sound,
    std::int32_t restart) noexcept {
  play_sound_reset(
      static_cast<DirectSoundState*>(sound_state), sound, restart);
}

void __cdecl default_tint_image(
    std::uint8_t* pixels, std::int32_t width,
    std::int32_t height, std::uint8_t tint) noexcept {
  add_tint_palette_bitmap(pixels, width, height, tint);
}

std::uint32_t __cdecl default_title_action(
    std::uint32_t mode, const void* format,
    const void* text, const void* detail) noexcept {
  using Entry = std::uint32_t(__cdecl*)(
      std::uint32_t, const void*, const void*, const void*);
  return reinterpret_cast<Entry>(
      static_cast<std::uintptr_t>(0x0042F699U))(
      mode, format, text, detail);
}

std::uintptr_t __fastcall default_identity(void* object) noexcept {
  return pointer_self(object);
}

void __fastcall default_refresh_map(
    void* unit_record, void* unused_edx) noexcept {
  refresh_action_map(unit_record, unused_edx);
}

const UnitItemActionDependencies kDefaultDependencies = {
    &default_select_unit,
    &default_action_record_index,
    &upgrade_action_availability,
    &default_render_effect,
    &default_action_class,
    &default_unit_action_class,
    &default_class_table_byte,
    &default_requirement_byte,
    &default_action_level,
    &increment_action_value,
    &action_score_limit_500,
    &action_score_limit_250,
    &default_apply_limit_500,
    &default_apply_limit_250,
    &default_action_word,
    &default_transition,
    &default_open_resource,
    &default_container_at,
    &default_action_icon,
    &default_decode_resource,
    &default_copy,
    &default_store_action_progress,
    &default_close_resource,
    &default_destroy_resource,
    &default_unit_coordinates,
    &tile_origin_pixels,
    &camera_relative_tile,
    &default_play_sound,
    &retain_render_frame,
    &draw_action_form_tile,
    &default_tint_image,
    &render_unit_image,
    &release_render_frame,
    &set_timing_deadline_default_set_deadline,
    &wait_for_timing,
    &default_action_name_text,
    &default_title_action,
    &default_identity,
    &prepare_action_movement_image,
    &default_refresh_map,
    kUnitSpecialResource,
    reinterpret_cast<const void* const*>(kActionNames),
    reinterpret_cast<const void*>(kRequirementRows),
};

UnitItemActionDependencies dependencies = kDefaultDependencies;

template <typename T>
T load_value(const void* object, std::size_t offset) noexcept {
  T value{};
  std::memcpy(&value,
              static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

template <typename T>
void store_value(void* object, std::size_t offset, T value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

std::uint8_t* container_pixels(std::uint32_t address) noexcept {
  return reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(address));
}

std::uintptr_t lookup(
    UnitItemActionDependencies& hooks,
    std::uint32_t offset) noexcept {
  return static_cast<std::uintptr_t>(hooks.container_at(
      reinterpret_cast<void*>(kImageContainer), nullptr, offset, 0U, 4U));
}

void finish(UnitItemActionDependencies& hooks,
            std::array<std::uint32_t, 65>& resource) noexcept {
  (void)hooks.destroy_resource(resource.data());
}

}  // namespace

UnitItemActionDependencies& unit_item_action_dependencies() noexcept {
  return dependencies;
}

void reset_unit_item_action_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall prepare_unit_item_action(
    void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  auto& hooks = unit_item_action_dependencies();
  std::array<std::uint32_t, 65> resource{};
  (void)clear_first_u32_and_return(resource.data());

  const auto selected_unit = hooks.select_unit(
      window_layout_object(), nullptr,
      load_value<std::uint8_t>(object, 2U),
      load_value<std::uint8_t>(object, 0x18U), 4U,
      load_value<std::uint8_t>(object, 0U));
  store_value<std::uint8_t>(object, 3U, selected_unit);
  if (selected_unit == kInvalidUnit) {
    finish(hooks, resource);
    return;
  }

  auto* const unit_record = differential_unit_record(selected_unit);
  store_value<const std::uint8_t*>(object, 8U, unit_record);
  const auto action_index = hooks.action_record_index(unit_record, nullptr);
  auto* const action_record = differential_action_record(action_index);
  store_value<const std::uint8_t*>(object, 0x10U, action_record);

  if (hooks.check_availability(
          load_value<std::uint8_t>(object, 0U), selected_unit, 0) == 0U) {
    finish(hooks, resource);
    return;
  }

  hooks.render_effect(object, nullptr, static_cast<char>(0xFFU));

  const auto action_class = hooks.action_class(action_record, nullptr);
  auto* const class_record = static_cast<const std::uint8_t*>(
      reinterpret_cast<const void*>(
          static_cast<std::uintptr_t>(0x004ABFA0U) +
          static_cast<std::uint32_t>(action_class) * 0x1BU));
  const auto attack_value = static_cast<std::uint8_t>(
      hooks.class_table_byte(class_record, nullptr, 5) << 1U);
  const auto movement_value = static_cast<std::uint8_t>(
      hooks.class_table_byte(class_record, nullptr, 6) << 1U);

  hooks.increment_action_value(
      action_record, nullptr, 5, attack_value);
  hooks.increment_action_value(
      action_record, nullptr, 6, movement_value);

  hooks.apply_limit_500(
      unit_record, nullptr, hooks.score_limit_500(action_record, nullptr));
  hooks.apply_limit_250(
      unit_record, nullptr, hooks.score_limit_250(action_record, nullptr));

  hooks.transition(
      reinterpret_cast<void*>(kActionWindow), nullptr,
      hooks.action_word(action_record, nullptr), 0x0BU, 0U, 0U);

  (void)hooks.open_resource(resource.data(), nullptr,
                            hooks.unit_special_resource);
  auto unit_pixels = lookup(hooks, 0x6900U);
  const auto icon = hooks.action_icon(
      unit_record, nullptr, selected_unit);
  (void)hooks.decode_resource(
      resource.data(), nullptr, icon, container_pixels(unit_pixels));
  hooks.copy(
      container_pixels(lookup(hooks, 0x8D00U)),
      container_pixels(lookup(hooks, 0U)), 0x900U);

  hooks.store_action_progress(action_record, nullptr, action_class + 1U);
  unit_pixels = lookup(hooks, 0x6900U);
  (void)hooks.decode_resource(
      resource.data(), nullptr,
      hooks.action_icon(unit_record, nullptr, selected_unit),
      container_pixels(unit_pixels));
  hooks.copy(
      container_pixels(lookup(hooks, 0x8D00U)),
      container_pixels(lookup(hooks, 0x900U)), 0x900U);
  (void)hooks.close_resource(resource.data());

  const auto* const origin_coordinate_record =
      reinterpret_cast<const std::uint16_t*>(
          static_cast<std::uintptr_t>(hooks.unit_coordinates(
              unit_record, nullptr)));
  const auto origin_coordinates =
      static_cast<std::uint32_t>(*origin_coordinate_record);
  const auto origin = hooks.tile_origin(
      static_cast<std::uint16_t>(origin_coordinates));
  const auto x = static_cast<std::int32_t>(origin);
  const auto y = static_cast<std::int32_t>(origin >> 32U);
  const auto* const relative_coordinate_record =
      reinterpret_cast<const std::uint16_t*>(
          static_cast<std::uintptr_t>(hooks.unit_coordinates(
              unit_record, nullptr)));
  std::uint16_t relative = 0U;
  (void)hooks.camera_relative_tile(
      &relative, static_cast<std::uint32_t>(*relative_coordinate_record));

  hooks.play_sound(
      reinterpret_cast<void*>(kSoundState), nullptr, 0x21, 1);
  for (std::uint32_t frame = 0; frame < 0x10U; ++frame) {
    hooks.retain_frame();
    hooks.draw_tile(
        static_cast<std::int32_t>(static_cast<std::uint8_t>(relative)),
        static_cast<std::int32_t>(static_cast<std::uint8_t>(relative >> 8U)));
    hooks.tint_image(
        container_pixels(lookup(hooks, 0U)), 0x30, 0x30,
        static_cast<std::uint8_t>((frame >> 1U) + 1U));
    hooks.render_image(
        x, y, 0x30U, 0x30U, selected_unit,
        container_pixels(lookup(hooks, 0U)));
    hooks.release_frame();
    hooks.set_deadline(reinterpret_cast<void*>(kTimingState), nullptr, 1U);
    hooks.pump();
  }

  hooks.play_sound(
      reinterpret_cast<void*>(kSoundState), nullptr, 0x0C, 1);
  for (std::uint32_t frame = 0; frame < 0x10U; ++frame) {
    hooks.copy(
        container_pixels(lookup(hooks, 0x900U)),
        container_pixels(lookup(hooks, 0U)), 0x900U);
    hooks.retain_frame();
    hooks.draw_tile(
        static_cast<std::int32_t>(static_cast<std::uint8_t>(relative)),
        static_cast<std::int32_t>(static_cast<std::uint8_t>(relative >> 8U)));
    hooks.tint_image(
        container_pixels(lookup(hooks, 0U)), 0x30, 0x30,
        static_cast<std::uint8_t>((0x10U - frame) >> 1U));
    hooks.render_image(
        x, y, 0x30U, 0x30U, selected_unit,
        container_pixels(lookup(hooks, 0U)));
    hooks.release_frame();
    hooks.set_deadline(reinterpret_cast<void*>(kTimingState), nullptr, 1U);
    hooks.pump();
  }

  const auto action_family = static_cast<std::uint32_t>(
      hooks.unit_action_class(unit_record, nullptr));
  const auto* const action_name = hooks.action_name_text(
      action_record, nullptr);
  (void)hooks.title_action(
      2U, reinterpret_cast<const void*>(0x0048B698U),
      action_name, hooks.action_names[action_family]);

  for (std::uint32_t row = 0; row < 0x44U; ++row) {
    const auto* const requirement = reinterpret_cast<const std::uint8_t*>(
        reinterpret_cast<std::uintptr_t>(hooks.requirement_rows) +
        row * kRequirementStride);
    auto family = static_cast<std::uint32_t>(
        hooks.unit_action_class(unit_record, nullptr));
    auto value = hooks.requirement_byte(
        requirement, nullptr, static_cast<std::int32_t>(family) - 1);
    if (value != 0U) continue;

    family = static_cast<std::uint32_t>(
        hooks.unit_action_class(unit_record, nullptr));
    value = hooks.requirement_byte(
        requirement, nullptr, static_cast<std::int32_t>(family));
    if (value == 0U) continue;

    family = static_cast<std::uint32_t>(
        hooks.unit_action_class(unit_record, nullptr));
    value = hooks.requirement_byte(
        requirement, nullptr, static_cast<std::int32_t>(family));
    if (value > hooks.action_level(action_record, nullptr)) {
      continue;
    }
    (void)hooks.title_action(
        2U, reinterpret_cast<const void*>(0x0048B6ACU),
        reinterpret_cast<const void*>(hooks.identity(
            const_cast<std::uint8_t*>(requirement))),
        nullptr);
  }

  hooks.prepare_movement_image(unit_record, nullptr);
  hooks.refresh_map(unit_record, nullptr);
  finish(hooks, resource);
}

}  // namespace caocao::native
