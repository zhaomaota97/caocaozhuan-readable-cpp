#include <caocao/native/window_paint_tiled.hpp>

#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/window_paint_tile_resource.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::size_t kBitmapOffset = 0x20U;
constexpr std::size_t kWidthOffset = 0x24U;
constexpr std::size_t kHeightOffset = 0x28U;
constexpr std::int32_t kTileSize = 0x30;
constexpr std::uint32_t kSourceCopy = 0x00cc0020U;
constexpr std::uintptr_t kNativeSelectorState = 0x00492E20U;
constexpr std::uintptr_t kNativeCompatibleDc = 0x00492E24U;

std::uint32_t selector_state = 0;
void* compatible_dc = nullptr;

std::int32_t __cdecl default_prepare_resource(
    void* resource, void* device_context, std::uint32_t color,
    std::int32_t mode) noexcept {
  return prepare_tile_resource(
      resource, device_context, color, mode);
}

void* __stdcall default_create_compatible_dc(
    void* device_context) noexcept {
  return static_cast<void*>(
      ::CreateCompatibleDC(static_cast<HDC>(device_context)));
}

void* __stdcall default_select_object(
    void* device_context, void* object) noexcept {
  return static_cast<void*>(::SelectObject(
      static_cast<HDC>(device_context), static_cast<HGDIOBJ>(object)));
}

std::int32_t __stdcall default_bit_blt(
    void* destination, std::int32_t destination_x,
    std::int32_t destination_y, std::int32_t width, std::int32_t height,
    void* source, std::int32_t source_x, std::int32_t source_y,
    std::uint32_t raster_operation) noexcept {
  return ::BitBlt(static_cast<HDC>(destination), destination_x,
                  destination_y, width, height, static_cast<HDC>(source),
                  source_x, source_y, raster_operation);
}

constexpr WindowPaintTiledDependencies kDefaultDependencies{
    &default_prepare_resource,
    &default_create_compatible_dc,
    &default_select_object,
    &default_bit_blt,
};

WindowPaintTiledDependencies dependencies = kDefaultDependencies;

std::uint32_t& selector_state_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(kNativeSelectorState);
  }
  return selector_state;
}

void*& compatible_dc_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<void**>(kNativeCompatibleDc);
  }
  return compatible_dc;
}

template <typename Value>
Value load_field(const void* object, std::size_t offset) noexcept {
  Value result{};
  std::memcpy(&result, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(result));
  return result;
}

std::int32_t positive_modulo_48(std::int32_t value) noexcept {
  value %= kTileSize;
  if (value < 0) value += kTileSize;
  return value;
}

}  // namespace

WindowPaintTiledDependencies&
window_paint_tiled_dependencies() noexcept {
  return dependencies;
}

void reset_window_paint_tiled_state() noexcept {
  dependencies = kDefaultDependencies;
  selector_state = 0;
  compatible_dc = nullptr;
}

void set_window_paint_compatible_dc(void* device_context) noexcept {
  compatible_dc_storage() = device_context;
}

void* window_paint_compatible_dc() noexcept {
  return compatible_dc_storage();
}

void set_window_paint_selector_state(std::uint32_t value) noexcept {
  selector_state_storage() = value;
}

std::uint32_t window_paint_selector_state() noexcept {
  return selector_state_storage();
}

std::uint32_t __cdecl draw_tiled_background(
    void* resource, void* device_context, std::uint32_t color,
    const std::int32_t* rectangle, const std::int32_t* point,
    std::int32_t mode) noexcept {
  auto& selector = selector_state_storage();
  if (static_cast<std::int32_t>(selector_value(&selector)) < 0) {
    return 0;
  }

  auto& compatible = compatible_dc_storage();
  if (compatible == nullptr) {
    compatible = dependencies.create_compatible_dc(device_context);
    if (compatible == nullptr) return 0;
  }

  if (dependencies.prepare_resource(
          resource, device_context, color, mode) == 0) {
    return 0;
  }

  std::int32_t source_x = 0;
  std::int32_t source_y = 0;
  if (point != nullptr) {
    source_x = point[0];
    source_y = point[1];
  }

  std::int32_t local_rectangle[4]{};
  std::memcpy(local_rectangle, rectangle,
              4U * sizeof(std::int32_t));
  source_x = positive_modulo_48(
      static_cast<std::int32_t>(static_cast<std::uint32_t>(source_x) +
                                static_cast<std::uint32_t>(
                                    local_rectangle[0])));
  source_y = positive_modulo_48(
      static_cast<std::int32_t>(static_cast<std::uint32_t>(source_y) +
                                static_cast<std::uint32_t>(
                                    local_rectangle[1])));

  const auto bitmap = load_field<void*>(resource, kBitmapOffset);
  const auto resource_width =
      load_field<std::int32_t>(resource, kWidthOffset);
  const auto resource_height =
      load_field<std::int32_t>(resource, kHeightOffset);
  (void)dependencies.select_object(compatible, bitmap);

  const std::int32_t left = local_rectangle[0];
  const std::int32_t top = local_rectangle[1];
  const std::int32_t right = local_rectangle[2];
  const std::int32_t bottom = local_rectangle[3];
  for (std::int32_t y = top; y < bottom; ) {
    for (std::int32_t x = left; x < right; ) {
      const auto height = (bottom - y < resource_height - source_y)
                              ? bottom - y
                              : resource_height - source_y;
      const auto width = (right - x < resource_width - source_x)
                             ? right - x
                             : resource_width - source_x;
      (void)dependencies.bit_blt(
          device_context, x, y, width, height, compatible,
          source_x, source_y, kSourceCopy);
      const auto step = resource_width - source_x;
      source_x = 0;
      x += step;
    }
    const auto step = resource_height - source_y;
    source_y = 0;
    y += step;
  }
  return 1;
}

}  // namespace caocao::native
