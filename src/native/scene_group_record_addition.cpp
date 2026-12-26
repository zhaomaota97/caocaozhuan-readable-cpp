#include <caocao/native/scene_group_record_addition.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/scene_record_addition.hpp>
#include <caocao/native/tile_lookup.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::size_t kSceneCountOffset = 0x2a4U;
constexpr std::uintptr_t kCamera = 0x004b4250U;
constexpr std::uint32_t kPositionBias = 0x18U;
constexpr std::uint32_t kMinimumScreenY = 0x38U;
constexpr std::uint32_t kMaximumSceneRecords = 0x74U;
constexpr std::uint8_t kEndMarker = 0xffU;

std::uint8_t load_u8(const void* object, std::size_t offset) noexcept {
  return static_cast<const std::uint8_t*>(object)[offset];
}

std::uint16_t load_u16(const void* object) noexcept {
  std::uint16_t value = 0;
  std::memcpy(&value, object, sizeof(value));
  return value;
}

std::int32_t as_i32(std::uint32_t value) noexcept {
  std::int32_t result = 0;
  std::memcpy(&result, &value, sizeof(result));
  return result;
}

const std::uint8_t* __cdecl default_record_for_id(
    std::uint8_t id) noexcept {
  auto* const record = differential_unit_record(id);
  if (record != nullptr) return record;
  static std::array<std::uint8_t, 0x24> fallback{};
  return fallback.data();
}

const std::uint8_t* __fastcall default_record_offset(
    const void* record, void*) noexcept {
  return reinterpret_cast<const std::uint8_t*>(
      pointer_offset_default_coordinates(record));
}

std::int32_t __fastcall default_screen_width(
    const void* camera, void*) noexcept {
  return static_cast<std::int32_t>(field_u32_default_width(camera));
}

std::int32_t __fastcall default_screen_height(
    const void* camera, void*) noexcept {
  return static_cast<std::int32_t>(field_u32_default_height(camera));
}

std::uint8_t __fastcall default_add_records(
    void* scene, void*, std::uint8_t count,
    const std::int32_t* positions) noexcept {
  return add_scene_records(scene, count, positions);
}

constexpr SceneGroupRecordAdditionDependencies kDefaultDependencies = {
    &default_record_for_id,
    &default_record_offset,
    &tile_origin_pixels,
    &default_screen_width,
    &default_screen_height,
    &default_add_records,
};

}  // namespace

const SceneGroupRecordAdditionDependencies&
scene_group_record_addition_dependencies() noexcept {
  return kDefaultDependencies;
}

std::uint8_t add_scene_group_records(
    void* scene, std::uint32_t requested, const std::uint8_t* ids,
    const SceneGroupRecordAdditionDependencies& dependencies) noexcept {
  std::array<std::int32_t, 0xe8U> positions{};
  std::uint8_t inserted = 0;
  const auto request_mask = static_cast<std::uint8_t>(requested);
  const auto* const camera = reinterpret_cast<const void*>(kCamera);

  for (std::uint8_t index = 0; index < request_mask; ++index) {
    const auto id = ids[index];
    if (id == kEndMarker) break;

    const auto record = dependencies.record_for_id(id);
    const auto coordinates_pointer = dependencies.record_offset(record, nullptr);
    const auto origin = dependencies.tile_origin(load_u16(coordinates_pointer));
    std::array<std::uint32_t, 2> origin_words{};
    std::memcpy(origin_words.data(), &origin, sizeof(origin));
    const auto x = origin_words[0] + kPositionBias;
    const auto y = origin_words[1] + kPositionBias;
    positions[static_cast<std::size_t>(inserted) * 2U] =
        as_i32(x);
    positions[static_cast<std::size_t>(inserted) * 2U + 1U] = as_i32(y);

    bool accepted = false;
    if (as_i32(x) >= 0) {
      const auto width = dependencies.screen_width(camera, nullptr);
      if (as_i32(x) < width && as_i32(y) >= static_cast<std::int32_t>(
              kMinimumScreenY)) {
        const auto height = dependencies.screen_height(camera, nullptr);
        const auto maximum_y = static_cast<std::int32_t>(
            static_cast<std::uint32_t>(height) + kMinimumScreenY);
        if (as_i32(y) < maximum_y) accepted = true;
      }
    }

    if (accepted) {
      ++inserted;
      if (static_cast<std::uint32_t>(inserted) +
              load_u8(scene, kSceneCountOffset) ==
          kMaximumSceneRecords) {
        break;
      }
    }
  }

  return dependencies.add_records(scene, nullptr, inserted, positions.data());
}

std::uint8_t add_single_scene_group_record(
    void* scene, std::uint32_t id,
    const SceneGroupRecordAdditionDependencies& dependencies) noexcept {
  const auto input = static_cast<std::uint8_t>(id);
  return add_scene_group_records(scene, 1U, &input, dependencies);
}

}  // namespace caocao::native
