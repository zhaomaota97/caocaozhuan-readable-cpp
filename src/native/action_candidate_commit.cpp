#include <caocao/native/action_candidate_commit.hpp>

#include <caocao/native/action_form_tile.hpp>
#include <caocao/native/action_list.hpp>
#include <caocao/native/action_map_refresh.hpp>
#include <caocao/native/action_search.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/map_camera_alignment.hpp>
#include <caocao/native/memory_copy.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/tile_lookup.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/unit_action_record_initialization.hpp>
#include <caocao/native/unit_move_animation.hpp>
#include <caocao/native/unit_sprite_render.hpp>

#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kPackedRecordBase = 0x00492F90U;
constexpr std::uintptr_t kActionMapRenderer = 0x004B3D08U;
constexpr std::uintptr_t kCamera = 0x004B4250U;
constexpr std::uintptr_t kSoundState = 0x004B69B0U;
constexpr std::uintptr_t kTimingState = 0x004B1B18U;
constexpr std::uintptr_t kImageContainer = 0x004AE4C8U;
constexpr std::uint32_t kMaximumIdentity = 0x200U;
constexpr std::uint32_t kNestedCount = 0x73U;
constexpr std::uint32_t kInvalidIndex = 0xFFU;
constexpr std::uint32_t kActionFlagsMask = 0xFFFFFF83U;
constexpr std::uint32_t kImageBytes = 0x900U;
constexpr std::uint32_t kSliceWidth = 0x30U;
constexpr std::uint32_t kSliceHeight = 0x30U;

std::uint32_t load_u32(const void* object) noexcept {
  std::uint32_t value = 0U;
  std::memcpy(&value, object, sizeof(value));
  return value;
}

void store_u32(void* object, std::uint32_t value) noexcept {
  std::memcpy(object, &value, sizeof(value));
}

std::uint8_t* pixels(std::uintptr_t address) noexcept {
  return reinterpret_cast<std::uint8_t*>(address);
}

const void* default_resolve_identity(std::uint32_t identity) noexcept {
  return find_configured_unit_by_identity(identity);
}

std::uint8_t __fastcall default_configuration_type(
    const void* record, void*) noexcept {
  return configuration_byte_0c(
      static_cast<const std::uint8_t*>(record));
}

void* __fastcall default_lookup_nested(
    void*, void*, std::uint32_t index) noexcept {
  return configuration_nested_record(
      reinterpret_cast<std::uint8_t*>(kPackedRecordBase), index);
}

std::uint32_t __cdecl default_kind_flag(std::uint32_t kind) noexcept {
  return kind_flag(kind);
}

std::uint32_t __cdecl default_uses_extended_animation(
    const void* record) noexcept {
  return requires_animated_unit_move(record);
}

void __fastcall default_initialize_action(
    void* record, void*, std::uint32_t identity, std::uint32_t flags,
    std::uint32_t x, std::uint32_t y) noexcept {
  initialize_unit_action_record(record, nullptr, identity, flags, x, y);
}

void __fastcall default_play_sound(
    void* state, void*, std::int32_t sound,
    std::int32_t restart) noexcept {
  play_sound_reset(
      static_cast<DirectSoundState*>(state), sound, restart);
}

void __fastcall default_set_origin(
    void* camera, void*, std::uint8_t x, std::uint8_t y) noexcept {
  set_map_origin(camera, nullptr, x, y);
}

void __fastcall default_refresh_action_map(
    void* record, void*) noexcept {
  refresh_action_map(record, nullptr);
}

std::uint64_t __cdecl default_tile_origin(
    std::uint16_t coordinates) noexcept {
  return tile_origin_pixels(coordinates);
}

std::uint16_t* __cdecl default_camera_relative_tile(
    std::uint16_t* output, std::uint32_t coordinates) noexcept {
  return camera_relative_tile(output, coordinates);
}

std::uint8_t __fastcall default_record_class(
    const void* record, void*) noexcept {
  return field_u8_default_unit_is_friendly(record);
}

std::uintptr_t __cdecl default_select_sprite(
    std::uint32_t unit_index) noexcept {
  return select_unit_sprite(unit_index);
}

std::uintptr_t __fastcall default_image_container(
    void* container, void*) noexcept {
  return static_cast<std::uintptr_t>(
      container_initial_probe(container));
}

void __cdecl default_fill_image(
    std::uint8_t* destination, std::uint32_t count,
    std::uint32_t value) noexcept {
  fill_byte(destination, count, value);
}

std::uintptr_t __fastcall default_image_slice(
    void* container, void*, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  return static_cast<std::uintptr_t>(container_extent_pointer(
      container, offset, first_index, count));
}

void __cdecl default_copy_image(
    const void* source, void* destination, std::uint32_t count) noexcept {
  copy_bytes(source, destination, count);
}

std::uint32_t __fastcall default_action_value(
    const void* record, void*) noexcept {
  return field_u32_add_available_actions(record);
}

void __cdecl default_toggle_action(std::uint32_t action) noexcept {
  toggle_action_selection(action);
}

constexpr ActionCandidateCommitDependencies kDefaultDependencies = {
    &default_resolve_identity,
    &default_configuration_type,
    &default_lookup_nested,
    &default_kind_flag,
    &default_uses_extended_animation,
    &default_initialize_action,
    &default_play_sound,
    &default_set_origin,
    &default_refresh_action_map,
    &default_tile_origin,
    &default_camera_relative_tile,
    &default_record_class,
    &default_select_sprite,
    &default_image_container,
    &default_fill_image,
    &default_image_slice,
    &default_copy_image,
    &retain_render_frame,
    &draw_action_form_tile,
    &render_unit_image,
    &release_render_frame,
    &set_timing_deadline_default_set_deadline,
    &wait_for_timing,
    &initialize_map_render,
    &default_action_value,
    &default_toggle_action,
};

ActionCandidateCommitDependencies dependencies = kDefaultDependencies;

void render_extended_commit(
    ActionCandidateCommitDependencies& hooks, void* record,
    std::uint8_t x, std::uint8_t y) noexcept {
  const auto* const bytes = static_cast<const std::uint8_t*>(record);
  const auto packed_coordinate = static_cast<std::uint16_t>(
      static_cast<std::uint16_t>(bytes[6]) |
      (static_cast<std::uint16_t>(bytes[7]) << 8U));
  const auto origin = hooks.tile_origin(packed_coordinate);
  const auto origin_x = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(origin));
  const auto origin_y = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(origin >> 32U));
  std::uint16_t relative = 0U;
  (void)hooks.camera_relative_tile(
      &relative, packed_coordinate);

  const auto unit_class = hooks.record_class(record, nullptr);
  const auto sprite = hooks.select_sprite(unit_class);
  hooks.play_sound(
      reinterpret_cast<void*>(kSoundState), nullptr, 0x2AU, 1);

  auto* const container =
      reinterpret_cast<void*>(kImageContainer);
  for (std::uint32_t slice = 4U; slice < 0x31U; slice += 4U) {
    const auto image = hooks.image_container(container, nullptr);
    hooks.fill_image(pixels(image), kImageBytes, 0U);
    const auto destination = hooks.image_slice(
        container, nullptr, (kSliceWidth - slice) * kSliceWidth,
        0U, 4U);
    hooks.copy_image(
        reinterpret_cast<const void*>(sprite), pixels(destination),
        slice * kSliceWidth);
    hooks.retain_frame();
    hooks.draw_tile(
        static_cast<std::int32_t>(relative & 0xFFU),
        static_cast<std::int32_t>(relative >> 8U));
    const auto output =
        hooks.image_slice(container, nullptr, 0U, 0U, 4U);
    const auto image_class = hooks.record_class(record, nullptr);
    hooks.render_image(
        origin_x, origin_y, kSliceWidth, kSliceHeight, image_class,
        pixels(output));
    hooks.release_frame();
    if (slice == 4U) hooks.release_frame();
    hooks.set_deadline(
        reinterpret_cast<void*>(kTimingState), nullptr, 1U);
    hooks.wait();
  }
  (void)x;
  (void)y;
}

}  // namespace

ActionCandidateCommitDependencies&
action_candidate_commit_dependencies() noexcept {
  return dependencies;
}

void reset_action_candidate_commit_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::int32_t __stdcall commit_action_candidate(
    std::uint32_t identity, std::uint8_t x, std::uint8_t y,
    std::uint8_t action_kind) noexcept {
  auto& hooks = dependencies;
  std::int32_t result = -1;
  if (identity >= kMaximumIdentity) return result;

  void* record = const_cast<void*>(hooks.resolve_identity(identity));
  if (reinterpret_cast<std::uintptr_t>(record) ==
      static_cast<std::uintptr_t>(0xFFFFFFFFU)) {
    return result;
  }

  if (hooks.configuration_type(record, nullptr) == 3U) {
    std::uint32_t match = kInvalidIndex;
    void* nested = nullptr;
    for (std::uint32_t index = 0U; index < kNestedCount; ++index) {
      nested = hooks.lookup_nested(
          reinterpret_cast<void*>(kPackedRecordBase), nullptr, index);
      if (nested != nullptr && load_u32(nested) == identity) {
        match = index;
        break;
      }
    }
    if (match == kInvalidIndex || nested == nullptr) return result;

    auto* const nested_bytes = static_cast<std::uint8_t*>(nested);
    const auto flags = (load_u32(nested_bytes + 8U) & kActionFlagsMask) |
        hooks.kind_flag(action_kind);
    store_u32(nested_bytes + 8U, flags);

    if (hooks.uses_extended_animation(record) == 0U) {
      hooks.initialize_action(
          record, nullptr, identity, flags, x, y);
      hooks.play_sound(
          reinterpret_cast<void*>(kSoundState), nullptr, 0x0FU, 1);
      hooks.set_origin(reinterpret_cast<void*>(kCamera), nullptr, x, y);
      hooks.refresh_action_map(record, nullptr);
    } else {
      hooks.set_origin(reinterpret_cast<void*>(kCamera), nullptr, x, y);
      hooks.retain_frame();
      hooks.initialize_action(
          record, nullptr, identity, flags, x, y);
      render_extended_commit(hooks, record, x, y);
    }
    hooks.initialize_map(
        reinterpret_cast<void*>(kActionMapRenderer), nullptr);
    result = 1;
  } else {
    result = 1;
  }

  if (result == 1) {
    hooks.toggle_action(hooks.action_value(record, nullptr));
  }
  return result;
}

}  // namespace caocao::native
