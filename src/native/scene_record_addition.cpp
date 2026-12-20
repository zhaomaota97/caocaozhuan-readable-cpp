#include <caocao/native/scene_record_addition.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::size_t kCountOffset = 0x2a4U;
constexpr std::size_t kWidthOffset = 8U;
constexpr std::size_t kHeightOffset = 0xcU;
constexpr std::size_t kBaseOffset = 0x298U;
constexpr std::size_t kLimitOffset = 0x29cU;
constexpr std::size_t kUsedOffset = 0x2a0U;
constexpr std::size_t kRecordOffset = 0x31cU;
constexpr std::size_t kRecordFirstTailOffset = 0x6bcU;
constexpr std::size_t kRecordSecondTailOffset = 0x6c0U;
constexpr std::size_t kAllocationOffset = 0xc2cU;
constexpr std::uint32_t kTailValue = 0xfffffc18U;
constexpr std::uint32_t kMaximumRecords = 0x74U;

std::uint8_t load_u8(const void* object, std::size_t offset) noexcept {
  return static_cast<const std::uint8_t*>(object)[offset];
}

void store_u8(void* object, std::size_t offset, std::uint8_t value) noexcept {
  static_cast<std::uint8_t*>(object)[offset] = value;
}

std::int32_t load_i32(const void* object, std::size_t offset) noexcept {
  std::int32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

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

std::int32_t wrapping_subtract(std::int32_t left,
                               std::int32_t right) noexcept {
  return static_cast<std::int32_t>(static_cast<std::uint32_t>(left) -
                                   static_cast<std::uint32_t>(right));
}

void store_record_bounds(void* object, std::uint32_t index,
                         std::int32_t x, std::int32_t y) noexcept {
  const auto record_offset = kRecordOffset + static_cast<std::size_t>(index) * 8U;
  store_u32(object, record_offset, static_cast<std::uint32_t>(x));
  store_u32(object, record_offset + 4U, static_cast<std::uint32_t>(y));
  store_u32(object,
            kRecordSecondTailOffset + static_cast<std::size_t>(index) * 8U,
            kTailValue);
  store_u32(object,
            kRecordFirstTailOffset + static_cast<std::size_t>(index) * 8U,
            kTailValue);
}

}  // namespace

std::uint8_t add_scene_records_4019a4(
    void* object, std::uint8_t requested, const std::int32_t* positions,
    const StartupAllocationRegistrationDependencies& dependencies) noexcept {
  const auto count = load_u8(object, kCountOffset);
  if (static_cast<std::uint32_t>(count) + requested > kMaximumRecords) {
    requested = static_cast<std::uint8_t>(kMaximumRecords - count);
  }

  const auto width = load_i32(object, kWidthOffset);
  const auto height = load_i32(object, kHeightOffset);
  const auto tile_bytes = static_cast<std::uint32_t>(width) *
                          static_cast<std::uint32_t>(height);
  const auto half_width = width / 2;
  const auto half_height = height / 2;
  const auto limit = load_i32(object, kLimitOffset);
  const auto base = load_u32(object, kBaseOffset);

  std::uint8_t inserted = 0;
  while (inserted < requested) {
    const auto used = load_u32(object, kUsedOffset);
    const auto next_used = used + tile_bytes;
    if (static_cast<std::int32_t>(next_used) >= limit) break;

    const auto index = static_cast<std::uint32_t>(count) + inserted;
    const auto x = wrapping_subtract(positions[inserted * 2U], half_width);
    const auto y = wrapping_subtract(positions[inserted * 2U + 1U], half_height);
    store_record_bounds(object, index, x, y);
    store_u32(object,
              kAllocationOffset + static_cast<std::size_t>(index) * 4U,
              base + used);
    ++inserted;
    store_u32(object, kUsedOffset, next_used);
  }

  while (inserted < requested) {
    const auto index = static_cast<std::uint32_t>(count) + inserted;
    const auto allocation =
        register_scene_allocation_401386(object, tile_bytes, dependencies);
    store_u32(object,
              kAllocationOffset + static_cast<std::size_t>(index) * 4U,
              allocation);
    if (allocation == 0U) break;

    const auto x = wrapping_subtract(positions[inserted * 2U], half_width);
    const auto y = wrapping_subtract(positions[inserted * 2U + 1U], half_height);
    store_record_bounds(object, index, x, y);
    ++inserted;
  }

  store_u8(object, kCountOffset,
           static_cast<std::uint8_t>(count + inserted));
  return inserted;
}

std::uint8_t add_scene_records_4019a4(
    void* object, std::uint8_t requested,
    const std::int32_t* positions) noexcept {
  return add_scene_records_4019a4(
      object, requested, positions,
      default_startup_allocation_registration_dependencies_401386());
}

}  // namespace caocao::native
