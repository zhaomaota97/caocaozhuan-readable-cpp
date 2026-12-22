#include <caocao/native/sequence_storage.hpp>

#include <caocao/native/startup_heap.hpp>
#include <cstring>

namespace caocao::native {
namespace {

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

void store_u8(std::uint32_t address, std::uint8_t value) noexcept {
  std::memcpy(reinterpret_cast<void*>(address), &value, sizeof(value));
}

std::uint32_t __cdecl default_swap_retry_flag(
    std::uint32_t value) noexcept {
  return swap_startup_heap_retry_flag(value);
}

std::uint32_t __cdecl default_allocate_block(std::uint32_t size) noexcept {
  return allocate_heap_block_default_allocate(size);
}

void __cdecl default_free_block(std::uint32_t block) noexcept {
  free_heap_block_default_free_heap_block(block);
}

SequenceStorageDependencies dependencies = {
    &default_swap_retry_flag,
    &default_allocate_block,
    &default_free_block,
};

}  // namespace

SequenceStorageDependencies& sequence_storage_dependencies() noexcept {
  return dependencies;
}

std::uint32_t __fastcall replace_sequence_pointer_array(
    void* object, void*, std::uint32_t count,
    const std::uint32_t* block_sizes) noexcept {
  const auto previous_retry = dependencies.swap_retry_flag(0U);
  const auto old_array = load_u32(object, 0x1cU);
  const auto old_count = static_cast<std::int32_t>(load_u32(object, 0x18U));
  if (old_array != 0U) {
    for (std::int32_t index = 0; index < old_count; ++index) {
      dependencies.free_block(load_u32(
          reinterpret_cast<const void*>(old_array),
          static_cast<std::size_t>(index) * sizeof(std::uint32_t)));
    }
    dependencies.free_block(old_array);
  }

  store_u32(object, 0x18U, count);
  const auto new_array = dependencies.allocate_block(count << 2U);
  store_u32(object, 0x1cU, new_array);
  if (new_array == 0U) {
    (void)dependencies.swap_retry_flag(previous_retry);
    return 0U;
  }

  const auto signed_count = static_cast<std::int32_t>(count);
  for (std::int32_t index = 0; index < signed_count; ++index) {
    const auto block = dependencies.allocate_block(block_sizes[index]);
    store_u32(reinterpret_cast<void*>(new_array),
              static_cast<std::size_t>(index) * sizeof(std::uint32_t), block);
    if (block != 0U) continue;

    for (std::int32_t allocated = 0; allocated < index; ++allocated) {
      dependencies.free_block(load_u32(
          reinterpret_cast<const void*>(new_array),
          static_cast<std::size_t>(allocated) * sizeof(std::uint32_t)));
    }
    dependencies.free_block(new_array);
    (void)dependencies.swap_retry_flag(previous_retry);
    return 0U;
  }

  (void)dependencies.swap_retry_flag(previous_retry);
  return 1U;
}

std::uint32_t __fastcall fill_sequence_pointer_blocks(
    void* object, void*, std::uint32_t expected_count,
    const std::uint32_t* fill_counts) noexcept {
  const auto array = load_u32(object, 0x1cU);
  if (array == 0U) return 0U;
  if (expected_count != load_u32(object, 0x18U)) return 0U;

  const auto signed_count = static_cast<std::int32_t>(expected_count);
  for (std::int32_t index = 0; index < signed_count; ++index) {
    auto block = load_u32(reinterpret_cast<const void*>(array),
                          static_cast<std::size_t>(index) *
                              sizeof(std::uint32_t));
    if (block == 0U) {
      dependencies.free_block(array);
      return 0U;
    }

    const auto signed_fill_count = static_cast<std::int32_t>(fill_counts[index]);
    for (std::int32_t byte = 0; byte < signed_fill_count; ++byte) {
      store_u8(block, 0xffU);
      ++block;
    }
  }
  return 1U;
}

}  // namespace caocao::native
