#include <caocao/native/scene_resource_loading.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::size_t kStrideOffset = 4U;
constexpr std::size_t kWidthOffset = 8U;
constexpr std::size_t kHeightOffset = 0xcU;
constexpr std::size_t kOutputOffset = 0x298U;
constexpr std::size_t kLimitOffset = 0x29cU;
constexpr std::size_t kUsedOffset = 0x2a0U;
constexpr std::size_t kEndOffset = 0xfd0U;
constexpr std::uint32_t kStrideDivisor = 0x32U;

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void store_u32(void* object, std::size_t offset, std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

std::int32_t load_i32(const void* object, std::size_t offset) noexcept {
  return static_cast<std::int32_t>(load_u32(object, offset));
}

std::int32_t wrapping_product(std::int32_t left, std::int32_t right) noexcept {
  const auto bits = static_cast<std::uint32_t>(left) *
                    static_cast<std::uint32_t>(right);
  std::int32_t value = 0;
  std::memcpy(&value, &bits, sizeof(value));
  return value;
}

}  // namespace

std::uint32_t load_scene_resource(
    void* scene, const char* path, std::uint32_t index,
    std::uint32_t output, std::uint32_t limit,
    const SceneResourceLoadDependencies& dependencies) noexcept {
  if (readable_runtime_trace_enabled()) {
    std::fprintf(stderr, "scene-resource-start path=%s index=%lu output=%08lx limit=%08lx\n", path, static_cast<unsigned long>(index), static_cast<unsigned long>(output), static_cast<unsigned long>(limit));
    std::fflush(stderr);
  }
  dependencies.destroy_scene(scene, nullptr);
  store_u32(scene, kOutputOffset, output);
  store_u32(scene, kLimitOffset, limit);

  SceneResourceRecord resource{};
  (void)dependencies.initialize_record(&resource, nullptr);

  if (dependencies.open_resource(&resource, nullptr, path) == 0U) {
    if (readable_runtime_trace_enabled()) {
      std::fprintf(stderr, "scene-resource-stage=open-failed\n");
      std::fflush(stderr);
    }
    dependencies.destroy_record(&resource, nullptr);
    return 0U;
  }
  if (readable_runtime_trace_enabled()) {
    std::fprintf(stderr, "scene-resource-stage=open-complete\n");
    std::fflush(stderr);
  }

  const auto decoded = dependencies.decode_resource(
      &resource, nullptr, index & 0xffU, output);
  if (readable_runtime_trace_enabled()) {
    std::fprintf(stderr, "scene-resource-stage=decode-complete decoded=%lu\n", static_cast<unsigned long>(decoded));
    std::fflush(stderr);
  }
  store_u32(scene, kUsedOffset, load_u32(scene, kUsedOffset) + decoded);

  (void)dependencies.close_resource(&resource, nullptr);
  if (readable_runtime_trace_enabled()) {
    std::fprintf(stderr, "scene-resource-stage=close-complete\n");
    std::fflush(stderr);
  }
  (void)dependencies.initialize_layout(scene, nullptr,
                                       reinterpret_cast<const void*>(
                                           static_cast<std::uintptr_t>(output)));
  if (readable_runtime_trace_enabled()) {
    std::fprintf(stderr, "scene-resource-stage=layout-complete\n");
    std::fflush(stderr);
  }
  store_u32(scene, kStrideOffset,
            load_u32(scene, kStrideOffset) / kStrideDivisor);

  const auto tile_bytes = wrapping_product(load_i32(scene, kWidthOffset),
                                           load_i32(scene, kHeightOffset));
  const auto used = load_u32(scene, kUsedOffset);
  store_u32(scene, kEndOffset, output + used);
  store_u32(scene, kUsedOffset,
            used + static_cast<std::uint32_t>(tile_bytes));

  const auto result = load_u32(scene, kUsedOffset);
  dependencies.destroy_record(&resource, nullptr);
  if (readable_runtime_trace_enabled()) {
    std::fprintf(stderr, "scene-resource-stage=complete result=%lu\n", static_cast<unsigned long>(result));
    std::fflush(stderr);
  }
  return result;
}

}  // namespace caocao::native
