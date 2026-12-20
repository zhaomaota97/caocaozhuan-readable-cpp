#include <caocao/native/scene_layer_presentation.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::size_t kFixedSoundObject = 0x4b69b0U;
constexpr std::size_t kLayerDescriptorOffset = 0x14U;
constexpr std::size_t kCountOffset = 0x2a4U;
constexpr std::size_t kWidthOffset = 8U;
constexpr std::size_t kHeightOffset = 0xcU;
constexpr std::size_t kRecordBoundsOffset = 0x31cU;
constexpr std::size_t kRecordTailOffset = 0x6bcU;
constexpr std::size_t kCollisionOffset = 0xa5cU;
constexpr std::size_t kAllocationOffset = 0xc2cU;

std::uint8_t load_u8(const void* object, std::size_t offset) noexcept {
  return static_cast<const std::uint8_t*>(object)[offset];
}

std::int32_t load_i32(const void* object, std::size_t offset) noexcept {
  std::int32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  const auto value = load_i32(object, offset);
  return static_cast<std::uint32_t>(value);
}

void store_i32(void* object, std::size_t offset, std::int32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

std::int32_t wrapping_add(std::int32_t left, std::int32_t right) noexcept {
  return static_cast<std::int32_t>(static_cast<std::uint32_t>(left) +
                                   static_cast<std::uint32_t>(right));
}

const void* load_descriptor(
    const void* scene, std::size_t table_offset, std::size_t index) noexcept {
  const auto address = static_cast<std::uintptr_t>(load_u32(
      scene, table_offset + index * sizeof(std::uint32_t)));
  return reinterpret_cast<const void*>(address);
}

void* load_pixel_pointer(const void* scene, std::size_t index) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(load_u32(
      scene, kAllocationOffset + index * sizeof(std::uint32_t))));
}

}  // namespace

void __fastcall update_scene_sound_40205e(
    const void* scene,
    const SceneLayerPresentationDependencies& dependencies) noexcept {
  auto* const fixed_sound = reinterpret_cast<void*>(kFixedSoundObject);
  dependencies.stop_fixed_sound(fixed_sound, nullptr);
  dependencies.play_fixed_sound(
      fixed_sound, static_cast<std::int32_t>(load_u8(scene, 0x10U)) + 0x64,
      1);
}

std::uint32_t present_scene_layer_40208b(
    void* scene, std::uint32_t layer, std::uint32_t capture_only,
    const SceneLayerPresentationDependencies& dependencies) noexcept {
  dependencies.select_surface_state(0U, 0U, 0U);

  const auto layer_index = static_cast<std::uint8_t>(layer);
  const auto descriptor = load_descriptor(
      scene, kLayerDescriptorOffset, layer_index);

  bool move_all = false;
  if (layer_index == 0U || load_u8(descriptor, 0x10U) != 0U) {
    move_all = true;
  } else {
    const auto previous = load_descriptor(
        scene, kLayerDescriptorOffset - sizeof(std::uint32_t), layer_index);
    if (load_i32(descriptor, 8U) != load_i32(previous, 8U) ||
        load_i32(descriptor, 0xcU) != load_i32(previous, 0xcU)) {
      move_all = true;
    }
  }

  dependencies.begin_frame();

  const auto width = load_u32(scene, kWidthOffset);
  const auto height = load_i32(scene, kHeightOffset);
  const auto count = load_u8(scene, kCountOffset);
  for (std::int32_t index = static_cast<std::int32_t>(count) - 1;
       index >= 0; --index) {
    const auto record_index = static_cast<std::size_t>(index);
    const auto collision = load_i32(
        scene, kCollisionOffset + record_index * sizeof(std::uint32_t));
    if (!move_all && collision == 0) continue;

    const auto tail_offset = kRecordTailOffset + record_index * 8U;
    if (capture_only == 0U) {
      dependencies.draw_bitmap(
          load_i32(scene, tail_offset), load_i32(scene, tail_offset + 4U),
          width, height, load_pixel_pointer(scene, record_index));
    }

    if (move_all) {
      const auto bounds_offset = kRecordBoundsOffset + record_index * 8U;
      store_i32(scene, tail_offset,
                wrapping_add(load_i32(scene, bounds_offset),
                             load_i32(descriptor, 8U)));
      store_i32(scene, tail_offset + 4U,
                wrapping_add(load_i32(scene, bounds_offset + 4U),
                             load_i32(descriptor, 0xcU)));
    }
  }

  dependencies.end_frame();
  return move_all ? 1U : 0U;
}

void capture_scene_record_402221(
    const void* scene, std::uint32_t index,
    const SceneLayerPresentationDependencies& dependencies) noexcept {
  const auto record_index = static_cast<std::uint8_t>(index);
  const auto tail_offset = kRecordTailOffset + record_index * 8U;
  dependencies.capture_bitmap(
      load_i32(scene, tail_offset), load_i32(scene, tail_offset + 4U),
      load_u32(scene, kWidthOffset), load_i32(scene, kHeightOffset),
      load_pixel_pointer(scene, record_index));
}

}  // namespace caocao::native
