#include <caocao/native/randomized_action_candidate_presentation.hpp>

#include <caocao/native/action_condition_weight.hpp>
#include <caocao/native/action_dispatch_helpers.hpp>
#include <caocao/native/action_effect_score.hpp>
#include <caocao/native/action_record_operations.hpp>
#include <caocao/native/action_selection_weight.hpp>
#include <caocao/native/action_stats.hpp>
#include <caocao/native/action_visual_preparation.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/map_camera_alignment.hpp>
#include <caocao/native/tile_lookup.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/unit_order_sort.hpp>
#include <caocao/native/unit_sprite_render.hpp>

#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kRecordTable = 0x004b2c50U;
constexpr std::uint32_t kConditionObject = 0x004b3d08U;
constexpr std::uint32_t kCameraObject = 0x004b4250U;
constexpr std::uint32_t kSoundState = 0x004b69b0U;
constexpr std::uint32_t kTimingObject = 0x004b1b18U;
constexpr std::uint32_t kRecordStride = 0x24U;
constexpr std::size_t kSelectedRecord = 0x0cU;
constexpr std::size_t kCandidates = 0x0dU;
constexpr std::size_t kCandidateValues = 0x84U;
constexpr std::size_t kCandidateClasses = 0x255U;
constexpr std::size_t kMaximumEffect = 0x2d0U;
constexpr std::size_t kMaximumCondition = 0x2d4U;
constexpr std::size_t kSelectionValues = 0x2d8U;
constexpr std::size_t kCoordinateCopy = 0x2cbU;
constexpr std::size_t kCompletion = 0x4acU;

template <typename T>
T load_value(const void *object, std::size_t offset) noexcept {
  T value{};
  std::memcpy(&value, static_cast<const std::uint8_t *>(object) + offset,
              sizeof(value));
  return value;
}

template <typename T>
void store_value(void *object, std::size_t offset, T value) noexcept {
  std::memcpy(static_cast<std::uint8_t *>(object) + offset, &value,
              sizeof(value));
}

std::uint8_t default_configuration_byte(const void *record) noexcept {
  return configuration_byte_12(static_cast<const std::uint8_t *>(record));
}

std::uint32_t default_condition_matches(std::uint32_t action,
                                        std::uint32_t record) noexcept {
  return action_condition_matches(action, record);
}

std::uint32_t default_action_value(void *record, void *, std::uint8_t action,
                                   std::uint32_t unit,
                                   std::int32_t adjustment) noexcept {
  return action_value_action_panel_main_render_dependencies(
      record, nullptr, action, unit, adjustment);
}

std::uint32_t default_effect_score(void *state, void *,
                                   std::uint32_t candidate) noexcept {
  return calculate_action_effect_score(static_cast<const std::uint8_t *>(state),
                                       nullptr, candidate);
}

std::uint32_t default_condition_weight(void *state, void *) noexcept {
  return action_condition_weight(static_cast<const std::uint8_t *>(state),
                                 nullptr);
}

std::uint32_t default_selection_weight(const void *state, void *,
                                       std::uint32_t index) noexcept {
  return action_selection_weight(static_cast<const std::uint8_t *>(state),
                                 nullptr, index);
}

void default_prepare_visual(void *state, void *) noexcept {
  prepare_action_visual_state(static_cast<ActionVisualState *>(state), nullptr);
}

void default_sort_units(void *state, void *) noexcept {
  sort_unit_order_by_position(state, nullptr);
}

std::uint8_t default_condition_byte(void *object, void *) noexcept {
  return field_u8_default_read_editor_value(object);
}

void default_advance_condition(void *object, void *) noexcept {
  increment_record_byte_05_mod8(static_cast<std::uint8_t *>(object));
}

void default_refresh_map(void *object, void *) noexcept {
  refresh_map_region_default_refresh_map(object, nullptr);
}

void default_apply_direction(std::uint32_t action,
                             std::uint32_t unit) noexcept {
  apply_action_direction(action, unit);
}

void default_apply_properties(std::uint32_t action,
                              std::uint32_t unit) noexcept {
  apply_action_properties(action, unit);
}

std::uint32_t default_record_value(const void *record, void *) noexcept {
  return field_u32_invoke_slot_5(record);
}

void default_apply_record_cap(void *record, void *,
                              std::uint32_t value) noexcept {
  action_record_apply_score_cap_500(static_cast<std::uint32_t *>(record),
                                    nullptr, value);
}

void default_play_sound(void *state, std::int32_t sound,
                        std::int32_t restart) noexcept {
  play_sound_reset(static_cast<DirectSoundState *>(state), sound, restart);
}

void default_set_deadline(void *object, void *, std::uint32_t amount) noexcept {
  set_timing_deadline_default_set_deadline(object, nullptr, amount);
}

std::uint8_t *default_coordinates(void *record, void *) noexcept {
  return static_cast<std::uint8_t *>(record) + 6;
}

std::uint8_t *default_copy_coordinates(std::uint8_t *destination,
                                       const std::uint8_t *source) noexcept {
  return copy_record_prefix(destination, source);
}

void default_set_map_origin(void *object, void *, std::uint32_t x,
                            std::uint32_t y) noexcept {
  set_map_origin(object, nullptr, static_cast<std::uint8_t>(x),
                 static_cast<std::uint8_t>(y));
}

void default_resolve_map_cursor(void *object, void *,
                                const std::uint8_t *coordinates) noexcept {
  resolve_map_cursor(object, nullptr, coordinates);
}

RandomizedActionPresentationDependencies make_default_dependencies() noexcept {
  return {
      &default_configuration_byte,
      &default_condition_matches,
      &random_modulo,
      &default_action_value,
      &default_effect_score,
      &default_condition_weight,
      &default_selection_weight,
      &default_prepare_visual,
      &default_sort_units,
      &default_condition_byte,
      &default_advance_condition,
      &default_refresh_map,
      &default_apply_direction,
      &default_apply_properties,
      &default_record_value,
      &default_apply_record_cap,
      &wait_for_timing,
      &default_play_sound,
      &default_set_deadline,
      &default_coordinates,
      &default_copy_coordinates,
      &default_set_map_origin,
      &default_resolve_map_cursor,
      &tile_origin_pixels,
      &draw_map_unit,
      reinterpret_cast<void *>(static_cast<std::uintptr_t>(kRecordTable)),
      reinterpret_cast<void *>(static_cast<std::uintptr_t>(kConditionObject)),
      reinterpret_cast<void *>(static_cast<std::uintptr_t>(kCameraObject)),
      reinterpret_cast<void *>(static_cast<std::uintptr_t>(kSoundState)),
      reinterpret_cast<void *>(static_cast<std::uintptr_t>(kTimingObject)),
  };
}

RandomizedActionPresentationDependencies dependencies =
    make_default_dependencies();

std::uint8_t *record_at(void *table, std::uint8_t index) noexcept {
  return static_cast<std::uint8_t *>(table) +
         static_cast<std::size_t>(index) * kRecordStride;
}

std::uint32_t load_u32(const void *object, std::size_t offset) noexcept {
  return load_value<std::uint32_t>(object, offset);
}

void store_u32(void *object, std::size_t offset, std::uint32_t value) noexcept {
  store_value<std::uint32_t>(object, offset, value);
}

} // namespace

RandomizedActionPresentationDependencies &
randomized_action_presentation_dependencies() noexcept {
  return dependencies;
}

void reset_randomized_action_presentation_dependencies() noexcept {
  dependencies = make_default_dependencies();
}

void __fastcall initialize_randomized_action_presentation(void *state,
                                                          void *) noexcept {
  auto &hooks = dependencies;
  auto *const bytes = static_cast<std::uint8_t *>(state);
  std::uint8_t candidate_count = 0;

  for (std::uint8_t index = 0; index < 0x73U; ++index) {
    void *const record = record_at(hooks.record_table, index);
    if (hooks.configuration_byte(record) != 2U)
      continue;
    if (!hooks.condition_matches(bytes[0], bytes[kSelectedRecord]))
      continue;
    bytes[kCandidates + candidate_count] = index;
    ++candidate_count;
  }

  std::uint8_t index = 0;
  while (bytes[kCandidates + index] != 0xffU) {
    const auto candidate = bytes[kCandidates + index];
    bytes[kSelectedRecord] = candidate;
    const auto random_class = hooks.random_modulo(7U);
    switch (random_class) {
    case 0U:
      bytes[kCandidateClasses + index] = 0x71U;
      break;
    case 1U:
      bytes[kCandidateClasses + index] = 0x72U;
      break;
    case 2U:
      bytes[kCandidateClasses + index] = 0x74U;
      break;
    case 3U:
      bytes[kCandidateClasses + index] = 0x70U;
      break;
    case 4U:
      bytes[kCandidateClasses + index] = 0x6fU;
      break;
    case 5U:
      bytes[kCandidateClasses + index] = 0xafU;
      break;
    case 6U: {
      const auto value =
          hooks.action_value(record_at(hooks.record_table, candidate), nullptr,
                             bytes[0], bytes[1], 0);
      store_u32(bytes, kCandidateValues + index * 4U,
                static_cast<std::uint32_t>(0U - value));
      bytes[kCandidateClasses + index] = 0x80U;
      break;
    }
    default:
      break;
    }

    const auto effect = hooks.effect_score(state, nullptr, index);
    if (load_u32(bytes, kMaximumEffect) < effect) {
      store_u32(bytes, kMaximumEffect,
                hooks.effect_score(state, nullptr, index));
    }
    const auto condition = hooks.condition_weight(state, nullptr);
    store_u32(bytes, kMaximumCondition,
              load_u32(bytes, kMaximumCondition) < condition
                  ? hooks.condition_weight(state, nullptr)
                  : load_u32(bytes, kMaximumCondition));
    store_u32(bytes, kSelectionValues + index * 4U,
              hooks.selection_weight(state, nullptr, index));
    ++index;
  }

  hooks.prepare_visual(state, nullptr);
  hooks.sort_units(state, nullptr);
  const auto condition = hooks.condition_byte(hooks.condition_object, nullptr);
  if ((condition & 3U) < 2U) {
    hooks.advance_condition(hooks.condition_object, nullptr);
    hooks.advance_condition(hooks.condition_object, nullptr);
  }
  hooks.refresh_map(hooks.camera_object, nullptr);

  for (index = 0; bytes[kCandidates + index] != 0xffU; ++index) {
    const auto candidate = bytes[kCandidates + index];
    switch (bytes[kCandidateClasses + index]) {
    case 0x6fU:
      hooks.apply_direction(0x17U, candidate);
      hooks.apply_direction(0x19U, candidate);
      hooks.apply_direction(0x1bU, candidate);
      hooks.apply_direction(0x1dU, candidate);
      break;
    case 0x70U:
      hooks.apply_properties(0x21U, candidate);
      break;
    case 0x71U:
      hooks.apply_properties(0x1fU, candidate);
      break;
    case 0x72U:
      hooks.apply_properties(0x23U, candidate);
      break;
    case 0x74U:
      hooks.apply_properties(0x25U, candidate);
      break;
    case 0x80U: {
      void *const record = record_at(hooks.record_table, candidate);
      const auto value = hooks.record_value(record, nullptr) -
                         load_u32(bytes, kCandidateValues + index * 4U);
      hooks.apply_record_cap(
          record,
          reinterpret_cast<void*>(static_cast<std::uintptr_t>(candidate)),
          value);
      break;
    }
    case 0xafU:
      hooks.apply_direction(0x31U, candidate);
      hooks.apply_direction(0x33U, candidate);
      hooks.apply_direction(0x35U, candidate);
      hooks.apply_direction(0x37U, candidate);
      hooks.apply_direction(0x30U, candidate);
      break;
    default:
      break;
    }

    if (bytes[kCandidateClasses + index] == 0U)
      continue;
    hooks.wait_for_timing();
    hooks.play_sound(hooks.sound_state, 0x7c, 1);
    hooks.set_deadline(hooks.timing_object, nullptr, 2U);
    auto *const source_coordinates =
        hooks.coordinates(record_at(hooks.record_table, candidate), nullptr);
    (void)hooks.copy_coordinates(bytes + kCoordinateCopy, source_coordinates);
    hooks.set_map_origin(hooks.camera_object, nullptr, bytes[kCoordinateCopy],
                         bytes[kCoordinateCopy + 1U]);
    auto *const cursor_coordinates =
        hooks.coordinates(record_at(hooks.record_table, candidate), nullptr);
    hooks.resolve_map_cursor(hooks.camera_object, nullptr, cursor_coordinates);
    auto *const tile_coordinates =
        hooks.coordinates(record_at(hooks.record_table, candidate), nullptr);
    const auto packed = static_cast<std::uint16_t>(
        static_cast<std::uint16_t>(tile_coordinates[0]) |
        (static_cast<std::uint16_t>(tile_coordinates[1]) << 8U));
    const auto origin = hooks.tile_origin(packed);
    hooks.draw_unit(static_cast<std::int32_t>(origin),
                    static_cast<std::int32_t>(origin >> 32U), candidate);
  }

  store_u32(bytes, kCompletion, 1U);
}

} // namespace caocao::native
