#include <caocao/native/unit_frame_rendering.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kUnitFrameTable = 0x0048c950U;
constexpr std::uintptr_t kUnitFrameContainer = 0x004ae4c8U;

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::uint32_t __fastcall default_table_entry(std::uint32_t index) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value,
              reinterpret_cast<const void*>(kUnitFrameTable + index * 4U),
              sizeof(value));
  return value;
}

std::uint32_t __fastcall default_container_entry(
    void* container, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  (void)unused_edx;
  return container_extent_pointer_47fa40(
      container, offset, first_index, count);
}

void __cdecl default_draw_bitmap(
    std::uint32_t x, std::uint32_t y, std::uint32_t width,
    std::uint32_t height, const void* bitmap) noexcept {
  draw_surface_bitmap_47e09b(
      static_cast<std::int32_t>(x), static_cast<std::int32_t>(y), width,
      static_cast<std::int32_t>(height),
      static_cast<const std::uint8_t*>(bitmap));
}

void __cdecl default_capture_bitmap(
    std::uint32_t x, std::uint32_t y, std::uint32_t width,
    std::uint32_t height, void* bitmap) noexcept {
  capture_surface_bitmap_47e251(
      static_cast<std::int32_t>(x), static_cast<std::int32_t>(y), width,
      static_cast<std::int32_t>(height), static_cast<std::uint8_t*>(bitmap));
}

constexpr UnitFrameRenderingDependencies kDefaultDependencies = {
    &default_table_entry,
    &default_container_entry,
    &default_draw_bitmap,
    &default_capture_bitmap,
};

UnitFrameRenderingDependencies dependencies = kDefaultDependencies;

}  // namespace

UnitFrameRenderingDependencies&
unit_frame_rendering_dependencies() noexcept {
  return dependencies;
}

void reset_unit_frame_rendering_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall draw_unit_frame_432e21(
    void* object, void*, std::uint32_t index) noexcept {
  const auto low_index = index & 0xffU;
  const auto offset = dependencies.table_entry(low_index);
  auto* const entry = static_cast<const std::uint8_t*>(object) +
                      low_index * 0x0cU;
  const auto x = load_u32(entry, 0x04U);
  const auto resolved = dependencies.container_entry(
      reinterpret_cast<void*>(kUnitFrameContainer), nullptr, offset, 0U, 4U);
  dependencies.draw_bitmap(
      x, load_u32(entry, 0x08U), 0x40U, 0x50U,
      reinterpret_cast<const void*>(static_cast<std::uintptr_t>(resolved)));
}

void __fastcall capture_unit_frame_432e7d(
    void* object, void*, std::uint32_t index) noexcept {
  const auto low_index = index & 0xffU;
  const auto offset = dependencies.table_entry(low_index);
  auto* const entry = static_cast<std::uint8_t*>(object) +
                      low_index * 0x0cU;
  const auto x = load_u32(entry, 0x04U);
  const auto resolved = dependencies.container_entry(
      reinterpret_cast<void*>(kUnitFrameContainer), nullptr, offset, 0U, 4U);
  dependencies.capture_bitmap(
      x, load_u32(entry, 0x08U), 0x40U, 0x50U,
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(resolved)));
}

}  // namespace caocao::native
