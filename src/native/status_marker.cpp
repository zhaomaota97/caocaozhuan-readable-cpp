#include <caocao/native/status_marker.hpp>

#include <caocao/native/direct_sound.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/map_camera_alignment.hpp>
#include <caocao/native/memory_copy.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <algorithm>
#include <array>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kMapContainer = 0x004AEB38U;
constexpr std::uintptr_t kTerrainContainer = 0x004AE4A8U;
constexpr std::uintptr_t kEffectContainer = 0x004AE4C8U;
constexpr std::uintptr_t kCameraObject = 0x004B4250U;
constexpr std::uintptr_t kNativeMarkerRecords = 0x004B3D21U;
constexpr std::uint32_t kMapObjectLayerOffset = 0x640U;
constexpr std::uint32_t kMapMarkerLayerOffset = 0x1F40U;
constexpr std::uint8_t kEmpty = 0xFFU;
constexpr char kGateResource[] = "GATE.E5";

std::array<StatusMarkerRecord, kStatusMarkerCapacity> make_empty_records() {
  std::array<StatusMarkerRecord, kStatusMarkerCapacity> records{};
  for (auto& record : records) {
    record = {kEmpty, kEmpty, kEmpty, kEmpty, kEmpty};
  }
  return records;
}

std::array<StatusMarkerRecord, kStatusMarkerCapacity> marker_records =
    make_empty_records();
std::array<std::uint32_t, 65> marker_resource{};

StatusMarkerRecord* marker_records_state() noexcept {
  if (native_image_is_mapped()) {
    return reinterpret_cast<StatusMarkerRecord*>(kNativeMarkerRecords);
  }
  return marker_records.data();
}

std::uint8_t* container_bytes(std::uintptr_t object) noexcept {
  return reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
      container_extent_pointer(reinterpret_cast<void*>(object), 0U, 0U, 4U)));
}

StatusMarkerView default_view() noexcept {
  const auto dimensions = global_state_snapshot();
  auto* const map = container_bytes(kMapContainer);
  return {
      marker_records_state(),
      map + kMapObjectLayerOffset,
      map + kMapMarkerLayerOffset,
      container_bytes(kTerrainContainer),
      container_bytes(kEffectContainer),
      dimensions.value_default_map_width,
      dimensions.value_default_map_height,
  };
}

std::uint32_t __fastcall default_camera_x(
    const void* camera, void*) noexcept {
  return field_u32_handle_window_size_message_slot_1(camera);
}

std::uint32_t __fastcall default_camera_y(
    const void* camera, void*) noexcept {
  return field_u32_handle_window_size_message_slot_2(camera);
}

void __fastcall default_play_sound(
    void* state, void*, std::int32_t sound,
    std::int32_t restart) noexcept {
  play_sound_reset(static_cast<DirectSoundState*>(state), sound, restart);
}

void __cdecl default_set_deadline(std::uint32_t amount) noexcept {
  set_timing_deadline_default_set_deadline(
      timing_deadline_object(), nullptr, amount);
}

std::uint32_t __fastcall default_destroy_resource(
    std::uint32_t* resource, void*) noexcept {
  return destroy_action_record(resource);
}

StatusMarkerDependencies make_default_dependencies() noexcept {
  return {
      &default_view,
      reinterpret_cast<void*>(kCameraObject),
      &set_map_origin,
      &default_camera_x,
      &default_camera_y,
      marker_resource.data(),
      nullptr,
      &clear_first_u32_and_return,
      &read_lzss_resource,
      &decompress_lzss_resource,
      &close_owned_handle,
      &default_destroy_resource,
      &default_play_sound,
      &default_set_deadline,
      &wait_for_timing,
      &refresh_map_subregion,
      &read_global_pulse_status_mask,
  };
}

StatusMarkerDependencies dependencies = make_default_dependencies();

void* sound_state(StatusMarkerDependencies& hooks) noexcept {
  return hooks.sound_state != nullptr
             ? hooks.sound_state : fixed_global_sound_state();
}

std::size_t cell_index(
    const StatusMarkerView& view, std::uint8_t x,
    std::uint8_t y) noexcept {
  return static_cast<std::size_t>(x) +
         static_cast<std::size_t>(y) * view.width;
}

bool within_map(
    const StatusMarkerView& view, std::int32_t x,
    std::int32_t y) noexcept {
  return x >= 0 && y >= 0 &&
         static_cast<std::uint32_t>(x) < view.width &&
         static_cast<std::uint32_t>(y) < view.height;
}

bool has_adjacent_status_marker(
    const StatusMarkerView& view, std::uint8_t x,
    std::uint8_t y) noexcept {
  const auto is_marker = [&](std::int32_t candidate_x,
                             std::int32_t candidate_y) {
    return within_map(view, candidate_x, candidate_y) &&
           view.object_cells[cell_index(
               view, static_cast<std::uint8_t>(candidate_x),
               static_cast<std::uint8_t>(candidate_y))] == 0x11U;
  };
  return is_marker(static_cast<std::int32_t>(x) - 1,
                   static_cast<std::int32_t>(y)) ||
         is_marker(static_cast<std::int32_t>(x) + 1,
                   static_cast<std::int32_t>(y)) ||
         is_marker(static_cast<std::int32_t>(x),
                   static_cast<std::int32_t>(y) - 1) ||
         is_marker(static_cast<std::int32_t>(x),
                   static_cast<std::int32_t>(y) + 1);
}

std::uint8_t camera_relative(
    std::uint8_t coordinate, std::uint32_t pixel_origin) noexcept {
  const auto quotient =
      static_cast<std::int32_t>(pixel_origin) / 0x30;
  return static_cast<std::uint8_t>(
      coordinate - static_cast<std::uint8_t>(quotient));
}

void load_effect_tiles(
    const StatusMarkerView& view, std::uint8_t x, std::uint8_t y,
    std::int32_t index, void* resource) noexcept {
  auto& hooks = status_marker_dependencies();
  (void)hooks.clear_resource(resource);
  (void)hooks.open_resource(resource, kGateResource);
  (void)hooks.decompress_resource(
      resource, index, view.effect_tiles);
  (void)hooks.close_resource(
      static_cast<std::uint32_t*>(resource));

  auto* source = view.effect_tiles;
  for (std::int32_t dy = -1; dy <= 1; ++dy) {
    for (std::int32_t dx = -1; dx <= 1; ++dx) {
      const auto candidate_x = static_cast<std::int32_t>(x) + dx;
      const auto candidate_y = static_cast<std::int32_t>(y) + dy;
      if (within_map(view, candidate_x, candidate_y)) {
        const auto index_at =
            (static_cast<std::size_t>(candidate_y) * view.width +
             static_cast<std::size_t>(candidate_x)) *
            kStatusEffectTileBytes;
        // The native wrapper takes the nine-tile effect buffer as source and
        // writes into the selected terrain block at its second argument.
        copy_bytes(
            source, view.terrain_cells + index_at,
            kStatusEffectTileBytes);
      }
      source += kStatusEffectTileBytes;
    }
  }
}

void refresh_effect_tiles(
    std::uint8_t local_x, std::uint8_t local_y) noexcept {
  auto& hooks = status_marker_dependencies();
  hooks.refresh(
      hooks.camera, nullptr,
      byte_saturating_subtract(local_x, 1U),
      byte_saturating_subtract(local_y, 1U), 3U, 3U);
}

void optional_effect_wait(
    std::uint32_t amount, std::uint8_t marker,
    bool adjacent_marker) noexcept {
  if (marker != 0x11U || amount != 0x32U || !adjacent_marker) return;
  auto& hooks = status_marker_dependencies();
  if ((hooks.read_input_word() & 0x1000U) == 0U) return;
  hooks.set_deadline(amount);
  hooks.wait();
}

}  // namespace

StatusMarkerDependencies& status_marker_dependencies() noexcept {
  return dependencies;
}

void reset_status_marker_dependencies() noexcept {
  dependencies = make_default_dependencies();
}

void reset_status_marker_records() noexcept {
  auto* const records = marker_records_state();
  for (std::size_t index = 0; index < kStatusMarkerCapacity; ++index) {
    records[index] = {kEmpty, kEmpty, kEmpty, kEmpty, kEmpty};
  }
}

void __stdcall place_status_marker(
    std::uint8_t x, std::uint8_t y, std::uint8_t marker,
    std::uint8_t flag, std::int32_t set_origin,
    std::int32_t skip_effect_side_effects) noexcept {
  auto& hooks = status_marker_dependencies();
  const auto view = hooks.view();

  std::size_t record_index = 0U;
  while (record_index < kStatusMarkerCapacity &&
         view.records[record_index].flag != kEmpty &&
         !(view.records[record_index].x == x &&
           view.records[record_index].y == y)) {
    ++record_index;
  }
  if (record_index == kStatusMarkerCapacity) return;

  if (flag == 0U) {
    marker = 0x1AU;
  } else if (flag < 3U) {
    marker = 0x1BU;
  }

  auto& record = view.records[record_index];
  record.x = x;
  record.y = y;
  record.marker = marker;
  const auto object_index = cell_index(view, x, y);
  record.original = view.object_cells[object_index];
  record.flag = flag;
  view.object_cells[object_index] = marker;

  const auto adjacent = marker == 0x11U &&
      has_adjacent_status_marker(view, x, y);

  if (set_origin != 0 && skip_effect_side_effects == 0) {
    hooks.set_origin(hooks.camera, nullptr, x, y);
  }

  const auto local_x = camera_relative(x, hooks.camera_x(hooks.camera, nullptr));
  const auto local_y = camera_relative(y, hooks.camera_y(hooks.camera, nullptr));

  if (flag < 4U) {
    if ((flag == 0U || flag == 2U) && skip_effect_side_effects == 0) {
      hooks.play_sound(sound_state(hooks), nullptr, 0x13, 0);
    }
    view.marker_cells[object_index] = flag;
    hooks.refresh(hooks.camera, nullptr, local_x, local_y, 1U, 1U);
    if (skip_effect_side_effects == 0) {
      hooks.set_deadline(1U);
      hooks.wait();
    }
    return;
  }

  std::array<std::uint32_t, 65> native_resource{};
  void* const resource = native_image_is_mapped()
      ? static_cast<void*>(native_resource.data())
      : hooks.resource;
  load_effect_tiles(
      view, x, y, static_cast<std::int32_t>(flag) * 2 - 8, resource);
  if (skip_effect_side_effects == 0) {
    if (marker == 0x0CU) {
      hooks.play_sound(sound_state(hooks), nullptr, 0x10, 0);
    } else if (marker == 0x0FU) {
      hooks.play_sound(sound_state(hooks), nullptr, 0x0F, 0);
    } else if (marker == 0x11U && !adjacent) {
      hooks.play_sound(sound_state(hooks), nullptr, 0x12, 0);
      if ((hooks.read_input_word() & 0x1000U) != 0U) {
        hooks.set_deadline(0x1EU);
        hooks.wait();
      }
    }
  }
  refresh_effect_tiles(local_x, local_y);
  if (skip_effect_side_effects == 0) {
    optional_effect_wait(0x32U, marker, adjacent);
  }
  (void)hooks.destroy_resource(
      static_cast<std::uint32_t*>(resource), nullptr);
}

void __stdcall remove_status_marker(
    std::uint8_t x, std::uint8_t y, std::uint8_t flag,
    std::int32_t set_origin) noexcept {
  auto& hooks = status_marker_dependencies();
  const auto view = hooks.view();

  std::size_t record_index = 0U;
  while (record_index < kStatusMarkerCapacity &&
         !(view.records[record_index].x == x &&
           view.records[record_index].y == y &&
           view.records[record_index].flag == flag)) {
    ++record_index;
  }
  if (record_index == kStatusMarkerCapacity) return;

  if (set_origin != 0) {
    hooks.set_origin(hooks.camera, nullptr, x, y);
  }
  const auto local_x = camera_relative(x, hooks.camera_x(hooks.camera, nullptr));
  const auto local_y = camera_relative(y, hooks.camera_y(hooks.camera, nullptr));
  const auto object_index = cell_index(view, x, y);

  if (flag < 4U) {
    view.marker_cells[object_index] = kEmpty;
    hooks.refresh(hooks.camera, nullptr, local_x, local_y, 1U, 1U);
  } else {
    std::array<std::uint32_t, 65> native_resource{};
    void* const resource = native_image_is_mapped()
        ? static_cast<void*>(native_resource.data())
        : hooks.resource;
    load_effect_tiles(
        view, x, y, static_cast<std::int32_t>(flag) * 2 - 7, resource);
    const auto marker = view.records[record_index].marker;
    const auto adjacent = marker == 0x11U &&
        has_adjacent_status_marker(view, x, y);
    if (marker == 0x11U && adjacent) {
      hooks.play_sound(sound_state(hooks), nullptr, 0x12, 0);
      if ((hooks.read_input_word() & 0x1000U) != 0U) {
        hooks.set_deadline(0x1EU);
        hooks.wait();
      }
    }
    refresh_effect_tiles(local_x, local_y);
    if (marker == 0x11U && !adjacent) {
      optional_effect_wait(0x32U, marker, true);
    }
    (void)hooks.destroy_resource(
        static_cast<std::uint32_t*>(resource), nullptr);
  }

  view.object_cells[object_index] = view.records[record_index].original;
  auto& record = view.records[record_index];
  record = {kEmpty, kEmpty, kEmpty, kEmpty, kEmpty};
}

}  // namespace caocao::native
