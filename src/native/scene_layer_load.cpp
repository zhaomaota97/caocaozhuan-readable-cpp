#include <caocao/native/scene_layer_load.hpp>

#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/small_forwarder_variants.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::size_t kTablePointerOffset = 0x0cU;
constexpr std::size_t kHeaderBytes = 0x14U;
constexpr std::size_t kSecondaryTableOffset = 0xa0U;

std::uint32_t __fastcall default_advance(
    void* object, std::uint32_t amount) noexcept {
  return increment_and_read_402544(object, amount);
}

constexpr SceneLayerLoadDependencies kDefaultDependencies = {
    &forward_41921f,
    &forward_419167,
    &default_advance,
};
SceneLayerLoadDependencies dependencies = kDefaultDependencies;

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

void store_u8(void* object, std::size_t offset, std::uint8_t value) noexcept {
  static_cast<std::uint8_t*>(object)[offset] = value;
}

std::uint32_t table_entry(
    const void* object, std::size_t table_offset,
    std::uint32_t index) noexcept {
  const auto table = load_u32(object, kTablePointerOffset);
  return load_u32(
      reinterpret_cast<const void*>(static_cast<std::uintptr_t>(table)),
      table_offset + static_cast<std::size_t>(index) * 4U);
}

bool read_exact(
    void* object, std::size_t destination, std::uint32_t size) noexcept {
  const auto address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(static_cast<std::uint8_t*>(object) +
                                       destination));
  return dependencies.read(
             static_cast<std::uint8_t*>(object) + 8U, nullptr,
             address, size) == size;
}

std::uint32_t allocate_payload(
    void* object, std::size_t slot, std::uint32_t size) noexcept {
  auto allocation = load_u32(object, slot);
  if (allocation == 0U) {
    allocation = dependencies.advance(object, size);
    store_u32(object, slot, allocation);
  }
  return allocation;
}

bool load_table_or_allocate(
    void* object, std::size_t slot, std::size_t table_offset,
    std::uint32_t index, std::uint32_t offset,
    std::uint32_t size) noexcept {
  auto& hooks = dependencies;
  if (load_u32(object, kTablePointerOffset) == 0U) {
    const auto allocation = allocate_payload(object, slot, size);
    (void)hooks.seek(static_cast<std::uint8_t*>(object) + 8U, nullptr,
                     offset, 0U);
    return hooks.read(
               static_cast<std::uint8_t*>(object) + 8U, nullptr,
               allocation, size) == size;
  }
  store_u32(object, slot, table_entry(object, table_offset, index));
  return true;
}

}  // namespace

SceneLayerLoadDependencies& scene_layer_load_dependencies() noexcept {
  return dependencies;
}

void reset_scene_layer_load_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall load_scene_layer_402a2e(
    void* object, void*, std::uint32_t row) noexcept {
  auto& hooks = dependencies;
  auto* const bytes = static_cast<std::uint8_t*>(object);
  const auto row_byte = static_cast<std::uint8_t>(
      (row & 0xffU) % bytes[0x1cU]);
  const auto block_header = static_cast<std::uint32_t>(row_byte) * 0x14U + 0x14U;
  (void)hooks.seek(bytes + 8U, nullptr, block_header, 0U);
  if (!read_exact(object, 0x30U, kHeaderBytes)) return 0U;

  const auto entry_size = product_fields_4036c0(object);
  auto payload_offset =
      static_cast<std::uint32_t>(bytes[0x1cU]) * 0x14U + 0x14U;
  const auto primary_offset =
      payload_offset + static_cast<std::uint32_t>(bytes[0x30U]) * entry_size;
  if (!load_table_or_allocate(
          object, 0x44U, 0U, bytes[0x30U], primary_offset,
          entry_size)) {
    return 0U;
  }

  payload_offset +=
      static_cast<std::uint32_t>(bytes[0x1dU]) * entry_size;
  if (load_u32(object, 0x34U) != 0U) {
    const auto secondary_offset =
        payload_offset + static_cast<std::uint32_t>(bytes[0x32U]) * entry_size;
    if (!load_table_or_allocate(
            object, 0x48U, kSecondaryTableOffset, bytes[0x32U],
            secondary_offset, entry_size)) {
      return 0U;
    }
  }

  payload_offset +=
      static_cast<std::uint32_t>(bytes[0x1eU]) * entry_size;
  if (bytes[0x31U] != 0xffU) {
    const auto allocation = allocate_payload(object, 0x4cU, 0x300U);
    const auto terrain_offset =
        payload_offset + static_cast<std::uint32_t>(bytes[0x31U]) * 0x300U;
    (void)hooks.seek(bytes + 8U, nullptr, terrain_offset, 0U);
    if (hooks.read(bytes + 8U, nullptr, allocation, 0x300U) != 0x300U) {
      return 0U;
    }
  }

  store_u8(object, 0x58U, row_byte);
  return 1U;
}

}  // namespace caocao::native
