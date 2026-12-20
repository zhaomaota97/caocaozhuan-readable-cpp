#include <caocao/native/startup_allocation_registration.hpp>

#include <caocao/native/startup_heap.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::size_t kCountOffset = 0x319U;
constexpr std::size_t kTableOffset = 0xdfcU;
constexpr std::uint8_t kMaximumCount = 0x75U;

std::uint8_t load_u8(const void* object, std::size_t offset) noexcept {
  return static_cast<const std::uint8_t*>(object)[offset];
}

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void store_u8(void* object, std::size_t offset, std::uint8_t value) noexcept {
  static_cast<std::uint8_t*>(object)[offset] = value;
}

void store_u32(void* object, std::size_t offset, std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

std::uint32_t __cdecl default_swap_retry(std::uint32_t value) noexcept {
  return swap_startup_heap_retry_flag_480ff0(value);
}

std::uint32_t __cdecl default_allocate(std::uint32_t size) noexcept {
  return allocate_heap_block_480fe0(size);
}

const StartupAllocationRegistrationDependencies kDefaultDependencies{
    &default_swap_retry, &default_allocate};

}  // namespace

std::uint32_t register_scene_allocation_401386(
    void* object, std::uint32_t size,
    const StartupAllocationRegistrationDependencies& dependencies) noexcept {
  const auto count = load_u8(object, kCountOffset);
  if (count >= kMaximumCount) return 0U;

  const auto previous_retry = dependencies.swap_retry(0U);
  const auto allocation = dependencies.allocate(size);
  const auto slot = kTableOffset + static_cast<std::size_t>(count) * 4U;
  store_u32(object, slot, allocation);
  (void)dependencies.swap_retry(previous_retry);

  if (load_u32(object, slot) == 0U) return 0U;
  store_u8(object, kCountOffset, static_cast<std::uint8_t>(count + 1U));
  return load_u32(object, slot);
}

std::uint32_t register_scene_allocation_401386(
    void* object, std::uint32_t size) noexcept {
  return register_scene_allocation_401386(
      object, size, kDefaultDependencies);
}

const StartupAllocationRegistrationDependencies&
default_startup_allocation_registration_dependencies_401386() noexcept {
  return kDefaultDependencies;
}

}  // namespace caocao::native
