#include <caocao/native/scene_record_presentation.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::size_t kLayerDescriptorOffset = 0x14U;
constexpr std::size_t kImageTableOffset = 0xb4U;
constexpr std::size_t kSecondImageTableOffset = 0x154U;
constexpr std::size_t kOverlayTableOffset = 0x1f4U;
constexpr std::size_t kTargetOffset = 0xfd0U;
constexpr std::size_t kRecordTailOffset = 0x6bcU;
constexpr std::size_t kAllocationOffset = 0xc2cU;
constexpr std::size_t kWidthOffset = 8U;
constexpr std::size_t kHeightOffset = 0xcU;

std::uint8_t load_u8(const void* object, std::size_t offset) noexcept {
  return static_cast<const std::uint8_t*>(object)[offset];
}

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::int32_t load_i32(const void* object, std::size_t offset) noexcept {
  return static_cast<std::int32_t>(load_u32(object, offset));
}

void* load_pointer(const void* object, std::size_t offset) noexcept {
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(load_u32(object, offset)));
}

void* table_entry(const void* scene, std::size_t table_offset,
                  std::uint8_t index) noexcept {
  return load_pointer(scene, table_offset +
      static_cast<std::size_t>(index) * sizeof(std::uint32_t));
}

}  // namespace

void render_scene_record_40227f(
    const void* scene, std::uint32_t layer, std::uint32_t record,
    const SceneRecordPresentationDependencies& dependencies) noexcept {
  const auto layer_index = static_cast<std::uint8_t>(layer);
  const auto record_index = static_cast<std::uint8_t>(record);
  const auto descriptor = load_pointer(
      scene, kLayerDescriptorOffset +
          static_cast<std::size_t>(layer_index) * sizeof(std::uint32_t));

  void* overlay = nullptr;
  const auto overlay_index = load_u8(descriptor, 1U);
  if (overlay_index < 0x28U) {
    overlay = table_entry(scene, kOverlayTableOffset, overlay_index);
  }

  const auto image = table_entry(
      scene, kImageTableOffset, load_u8(descriptor, 0U));
  const auto pixels = load_pointer(
      scene, kAllocationOffset +
          static_cast<std::size_t>(record_index) * sizeof(std::uint32_t));
  const auto tail_offset = kRecordTailOffset +
      static_cast<std::size_t>(record_index) * 8U;
  const auto x = load_i32(scene, tail_offset);
  const auto y = load_i32(scene, tail_offset + 4U);
  const auto width = load_u32(scene, kWidthOffset);
  const auto height = load_i32(scene, kHeightOffset);
  const auto selector = load_u8(descriptor, 2U);
  const auto variant = load_u8(descriptor, 3U);

  if (load_u32(descriptor, 4U) != 0U) {
    const auto second_image = table_entry(
        scene, kSecondImageTableOffset, selector);
    dependencies.draw_combined_bitmap(
        x, y, width, height, image, second_image, pixels,
        load_pointer(scene, kTargetOffset), 4U, overlay, variant);
    return;
  }

  if (selector != 0U || overlay != nullptr) {
    dependencies.draw_blended_bitmap(
        x, y, width, height, image, pixels, load_pointer(scene, kTargetOffset),
        4U, selector, 0, overlay, variant);
    return;
  }

  dependencies.begin_frame();
  dependencies.select_surface_state(0U, 0U, 0U);
  dependencies.draw_bitmap(x, y, width, height, pixels);
  dependencies.select_surface_state(4U, 0U, 0U);
  dependencies.draw_bitmap(x, y, width, height, image);
  dependencies.end_frame();
}

}  // namespace caocao::native
