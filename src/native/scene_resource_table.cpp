#include <caocao/native/scene_resource_table.hpp>

#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/small_forwarder_variants.hpp>
#include <caocao/native/startup_heap.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::size_t kTablePointerOffset = 0x0cU;
constexpr std::size_t kPrimaryOffset = 0x00U;
constexpr std::size_t kSecondaryOffset = 0xa0U;

constexpr SceneResourceTableDependencies kDefaultDependencies = {
    &forward_run_slot_5,
    &forward_default_read_file,
    &swap_startup_heap_retry_flag,
    &allocate_heap_block_default_allocate,
};
SceneResourceTableDependencies dependencies = kDefaultDependencies;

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

std::uint32_t load_entry(
    const void* object, std::size_t table, std::uint32_t index) noexcept {
  return load_u32(object, table + static_cast<std::size_t>(index) * 4U);
}

bool load_slot(
    void* object, std::size_t table, std::uint32_t index,
    std::uint32_t size) noexcept {
  if (load_u32(object, 0U) != 1U) return false;

  auto& hooks = dependencies;
  const auto previous_heap_flag = hooks.swap_heap_flag(0U);
  const auto allocation = hooks.allocate_heap(size);
  const auto table_base = load_u32(object, kTablePointerOffset);
  const auto slot_address = table_base + table + index * 4U;
  std::memcpy(reinterpret_cast<void*>(
                  static_cast<std::uintptr_t>(slot_address)),
              &allocation, sizeof(allocation));
  (void)hooks.swap_heap_flag(previous_heap_flag);
  if (allocation == 0U) return false;

  const auto read = hooks.read(
      static_cast<std::uint8_t*>(object) + 8U, nullptr, allocation, size);
  return read == size;
}

}  // namespace

SceneResourceTableDependencies& scene_resource_table_dependencies() noexcept {
  return dependencies;
}

void reset_scene_resource_table_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall populate_scene_resource_table(
    void* object, void*) noexcept {
  auto& hooks = dependencies;
  const auto entry_size = product_fields(object);
  const auto header_bytes =
      static_cast<std::uint32_t>(static_cast<const std::uint8_t*>(object)[0x1cU]) *
          0x14U +
      0x14U;
  (void)hooks.seek(
      static_cast<std::uint8_t*>(object) + 8U, nullptr, header_bytes, 0U);

  const auto* const bytes = static_cast<const std::uint8_t*>(object);
  for (std::uint32_t index = 0; index < bytes[0x1dU]; ++index) {
    if (!load_slot(object, kPrimaryOffset, index, entry_size)) return 0U;
  }
  for (std::uint32_t index = 0; index < bytes[0x1eU]; ++index) {
    if (!load_slot(object, kSecondaryOffset, index, entry_size)) return 0U;
  }
  return 1U;
}

}  // namespace caocao::native
