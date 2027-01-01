#include <caocao/native/autodll_record_arena.hpp>
#include <caocao/native/autodll_runtime_heap.hpp>
#include <caocao/native/native_module_addresses.hpp>

#include <cstring>

namespace caocao::native {
namespace {

std::uint32_t load_word(const void* address) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, address, sizeof(value));
  return value;
}

void store_word(void* address, std::uint32_t value) noexcept {
  std::memcpy(address, &value, sizeof(value));
}

std::uint8_t* load_pointer(const void* address) noexcept {
  std::uint8_t* value = nullptr;
  std::memcpy(&value, address, sizeof(value));
  return value;
}

void store_pointer(void* address, const void* value) noexcept {
  std::memcpy(address, &value, sizeof(value));
}

constexpr std::uintptr_t kNativeFirstGroupPreferredAddress = 0x1000A5C8U;
constexpr std::uintptr_t kNativeRegionCountPreferredAddress = 0x1000A5CCU;
constexpr std::uintptr_t kNativeAllocationPreferredAddress = 0x1000A5D0U;
constexpr std::uintptr_t kNativeCurrentGroupPreferredAddress = 0x1000A5D8U;
constexpr std::uintptr_t kNativeGroupCapacityPreferredAddress = 0x1000A5DCU;
constexpr std::uintptr_t kNativeCurrentGroupIndexPreferredAddress = 0x1000A5E0U;
constexpr std::uintptr_t kNativeHeapPreferredAddress = 0x1000A820U;
bool uses_native_state(const AutoDllRecordArenaState* state) noexcept {
  return autodll_record_arena_uses_native_state(state);
}

void*& first_group_value(AutoDllRecordArenaState* state) noexcept {
  return uses_native_state(state)
             ? *reinterpret_cast<void**>(autodll_native_address(kNativeFirstGroupPreferredAddress))
             : state->first_group;
}

std::uint32_t& region_count_value(AutoDllRecordArenaState* state) noexcept {
  return uses_native_state(state)
             ? *reinterpret_cast<std::uint32_t*>(autodll_native_address(kNativeRegionCountPreferredAddress))
             : state->region_count;
}

void*& allocation_value(AutoDllRecordArenaState* state) noexcept {
  return uses_native_state(state)
             ? *reinterpret_cast<void**>(autodll_native_address(kNativeAllocationPreferredAddress))
             : state->allocation;
}

void*& current_group_value(AutoDllRecordArenaState* state) noexcept {
  return uses_native_state(state)
             ? *reinterpret_cast<void**>(autodll_native_address(kNativeCurrentGroupPreferredAddress))
             : state->current_group;
}

std::uint32_t& group_capacity_value(
    AutoDllRecordArenaState* state) noexcept {
  return uses_native_state(state)
             ? *reinterpret_cast<std::uint32_t*>(autodll_native_address(kNativeGroupCapacityPreferredAddress))
             : state->group_capacity;
}

std::uint32_t& current_group_index_value(
    AutoDllRecordArenaState* state) noexcept {
  return uses_native_state(state)
             ? *reinterpret_cast<std::uint32_t*>(autodll_native_address(kNativeCurrentGroupIndexPreferredAddress))
             : state->current_group_index;
}

void*& heap_value(AutoDllRecordArenaDependencies& dependencies) noexcept {
  if (uses_native_state(dependencies.state)) {
    return *reinterpret_cast<void**>(
        autodll_native_address(kNativeHeapPreferredAddress));
  }
  if (dependencies.heap == nullptr) {
    return autodll_runtime_heap_fallback();
  }
  return dependencies.heap;
}

std::uint32_t small_block_class(std::uint32_t size) noexcept {
  const auto index = static_cast<std::uint32_t>(
      (static_cast<std::int32_t>(size) >> 4) - 1);
  return index < 0x3FU ? index : 0x3FU;
}

std::uint32_t* group_class_bitmap(
    std::uint8_t* descriptor, std::uint32_t group_index,
    std::uint32_t block_class) noexcept {
  return reinterpret_cast<std::uint32_t*>(
      descriptor + (block_class < 0x20U ? 0x44U : 0xC4U) +
      group_index * sizeof(std::uint32_t));
}

std::uint32_t* region_class_bitmap(
    std::uint8_t* region_entry, std::uint32_t block_class) noexcept {
  return reinterpret_cast<std::uint32_t*>(
      region_entry + (block_class < 0x20U ? 0U : 4U));
}

void remove_from_class(
    std::uint8_t* region_entry, std::uint8_t* descriptor,
    std::uint32_t group_index, std::uint8_t* block,
    std::uint32_t size) noexcept {
  const auto block_class = small_block_class(size);
  if (load_pointer(block + 4U) == load_pointer(block + 8U)) {
    const auto mask = 0x80000000U >> block_class;
    auto* const group_bitmap =
        group_class_bitmap(descriptor, group_index, block_class);
    store_word(group_bitmap, load_word(group_bitmap) & ~mask);

    auto* const count = descriptor + 4U + block_class;
    const auto previous_count = *count;
    const auto remaining_count =
        static_cast<std::uint8_t>(previous_count - 1U);
    *count = remaining_count;
    if (remaining_count == 0U) {
      auto* const region_bitmap =
          region_class_bitmap(region_entry, block_class);
      store_word(region_bitmap, load_word(region_bitmap) & ~mask);
    }
  }

  auto* const previous = load_pointer(block + 4U);
  auto* const next = load_pointer(block + 8U);
  store_pointer(previous + 8U, next);
  store_pointer(next + 4U, previous);
}

void insert_into_class(
    std::uint8_t* region_entry, std::uint8_t* descriptor,
    std::uint32_t group_index, std::uint8_t* group,
    std::uint8_t* block, std::uint32_t size) noexcept {
  const auto block_class = small_block_class(size);
  auto* const head = group + block_class * 8U;
  auto* const previous_first = load_pointer(head + 4U);
  store_pointer(block + 8U, head);
  store_pointer(block + 4U, previous_first);
  store_pointer(head + 4U, block);
  store_pointer(previous_first + 8U, block);

  if (load_pointer(block + 4U) == load_pointer(block + 8U)) {
    const auto mask = 0x80000000U >> block_class;
    auto* const count = descriptor + 4U + block_class;
    const auto previous_count = *count;
    *count = static_cast<std::uint8_t>(previous_count + 1U);
    if (previous_count == 0U) {
      auto* const region_bitmap =
          region_class_bitmap(region_entry, block_class);
      store_word(region_bitmap, load_word(region_bitmap) | mask);
    }
    auto* const group_bitmap =
        group_class_bitmap(descriptor, group_index, block_class);
    store_word(group_bitmap, load_word(group_bitmap) | mask);
  }
}

}  // namespace

void* __cdecl append_autodll_small_block_region() noexcept {
  auto& dependencies = autodll_record_arena_dependencies();
  auto& heap = *dependencies.state;
  if (region_count_value(&heap) == group_capacity_value(&heap)) {
    const auto bytes = (group_capacity_value(&heap) * 5U + 0x50U) * 4U;
    auto* const allocation = static_cast<std::uint8_t*>(
        dependencies.heap_reallocate(
            heap_value(dependencies), 0U, allocation_value(&heap), bytes));
    if (allocation == nullptr) return nullptr;
    group_capacity_value(&heap) += 0x10U;
    allocation_value(&heap) = allocation;
  }

  auto* const entry =
      static_cast<std::uint8_t*>(allocation_value(&heap)) +
      region_count_value(&heap) * 0x14U;
  auto* const descriptor = dependencies.heap_allocate(
      heap_value(dependencies), 8U, 0x41C4U);
  store_pointer(entry + 0x10U, descriptor);
  if (descriptor == nullptr) return nullptr;

  auto* const region = dependencies.virtual_allocate(
      nullptr, 0x100000U, 0x2000U, 4U);
  store_pointer(entry + 0x0CU, region);
  if (region == nullptr) {
    dependencies.heap_free(heap_value(dependencies), 0U, descriptor);
    return nullptr;
  }

  const auto missing = 0xFFFFFFFFU;
  store_word(entry + 8U, missing);
  store_word(entry, 0U);
  store_word(entry + 4U, 0U);
  ++region_count_value(&heap);
  store_word(descriptor, missing);
  return entry;
}

int __cdecl allocate_autodll_small_block_group(
    void* region_entry_pointer) noexcept {
  auto& dependencies = autodll_record_arena_dependencies();
  auto* const region_entry =
      static_cast<std::uint8_t*>(region_entry_pointer);
  auto* const descriptor = load_pointer(region_entry + 0x10U);
  auto* const region_base = load_pointer(region_entry + 0x0CU);
  auto decommit_bits = load_word(region_entry + 8U);
  std::uint32_t group_index = 0;
  while (static_cast<std::int32_t>(decommit_bits) >= 0) {
    ++group_index;
    decommit_bits <<= 1U;
  }

  auto* const group = descriptor + 0x144U + group_index * 0x204U;
  for (std::uint32_t block_class = 0U; block_class < 0x3FU;
       ++block_class) {
    auto* const head = group + block_class * 8U;
    store_pointer(head + 4U, head);
    store_pointer(head + 8U, head);
  }

  auto* const commit_address = region_base + group_index * 0x8000U;
  if (dependencies.virtual_allocate(
          commit_address, 0x8000U, 0x1000U, 4U) == nullptr) {
    return -1;
  }

  for (std::uint32_t page_index = 0U; page_index < 8U; ++page_index) {
    auto* const page = commit_address + 0x10U + page_index * 0x1000U;
    store_word(page - 8U, 0xFFFFFFFFU);
    store_word(page + 0xFECU, 0xFFFFFFFFU);
    store_pointer(page, page + 0xFFCU);
    store_word(page - 4U, 0xFF0U);
    store_pointer(page + 4U, page - 0x1004U);
    store_word(page + 0xFE8U, 0xFF0U);
  }

  auto* const sentinel = group + 0x1F8U;
  store_pointer(sentinel + 4U, commit_address + 0x0CU);
  store_pointer(commit_address + 0x14U, sentinel);
  store_pointer(sentinel + 8U, commit_address + 0x700CU);
  store_pointer(commit_address + 0x7010U, sentinel);

  store_word(descriptor + 0x44U + group_index * 4U, 0U);
  store_word(descriptor + 0xC4U + group_index * 4U, 1U);
  auto* const committed_group_count = descriptor + 0x43U;
  const auto previous_committed_groups = *committed_group_count;
  *committed_group_count =
      static_cast<std::uint8_t>(previous_committed_groups + 1U);
  if (previous_committed_groups == 0U) {
    store_word(region_entry + 4U, load_word(region_entry + 4U) | 1U);
  }
  const auto group_mask = 0x80000000U >> (group_index & 0x1FU);
  store_word(region_entry + 8U,
             load_word(region_entry + 8U) & ~group_mask);
  return static_cast<int>(group_index);
}

int __cdecl resize_autodll_small_block(
    void* region_entry_pointer, void* allocation_pointer,
    std::uint32_t requested_size) noexcept {
  auto* const region_entry =
      static_cast<std::uint8_t*>(region_entry_pointer);
  auto* const allocation = static_cast<std::uint8_t*>(allocation_pointer);
  auto* const descriptor = load_pointer(region_entry + 0x10U);
  auto* const region_base = load_pointer(region_entry + 0x0CU);
  const auto group_index = static_cast<std::uint32_t>(
      (reinterpret_cast<std::uintptr_t>(allocation) -
       reinterpret_cast<std::uintptr_t>(region_base)) >> 15U);
  auto* const group = descriptor + 0x144U + group_index * 0x204U;
  const auto requested_block_size = (requested_size + 0x17U) & ~0x0FU;
  auto* const header = allocation - 4U;
  const auto previous_block_size = load_word(header) - 1U;
  auto* const following = header + previous_block_size;
  const auto following_size = load_word(following);

  if (previous_block_size < requested_block_size) {
    if ((following_size & 1U) != 0U ||
        static_cast<std::int32_t>(following_size + previous_block_size) <
            static_cast<std::int32_t>(requested_block_size)) {
      return 0;
    }
    remove_from_class(
        region_entry, descriptor, group_index, following, following_size);
    const auto remainder =
        following_size + (previous_block_size - requested_block_size);
    if (static_cast<std::int32_t>(remainder) > 0) {
      auto* const split = header + requested_block_size;
      insert_into_class(region_entry, descriptor, group_index, group,
                        split, remainder);
      store_word(split, remainder);
      store_word(split + remainder - 4U, remainder);
    }
    store_word(header, requested_block_size + 1U);
    store_word(header + requested_block_size - 4U,
               requested_block_size + 1U);
    return 1;
  }

  if (requested_block_size < previous_block_size) {
    auto remainder = previous_block_size - requested_block_size;
    store_word(header, requested_block_size + 1U);
    auto* const split = header + requested_block_size;
    store_word(split - 4U, requested_block_size + 1U);
    if ((following_size & 1U) == 0U) {
      remove_from_class(region_entry, descriptor, group_index, following,
                        following_size);
      remainder += following_size;
    }
    insert_into_class(region_entry, descriptor, group_index, group, split,
                      remainder);
    store_word(split, remainder);
    store_word(split + remainder - 4U, remainder);
  }
  return 1;
}

void* __cdecl allocate_autodll_small_block(std::uint32_t size) noexcept {
  auto& heap = *autodll_record_arena_dependencies().state;
  const auto aligned_size = (size + 0x17U) & 0xFFFFFFF0U;
  const auto requested_class = static_cast<std::int32_t>(
      static_cast<std::int32_t>(size + 0x17U) >> 4U) - 1;

  std::uint32_t low_mask = 0U;
  std::uint32_t high_mask = 0U;
  if (requested_class < 0x20) {
    low_mask = 0xFFFFFFFFU >> (requested_class & 0x1F);
    high_mask = 0xFFFFFFFFU;
  } else {
    high_mask = 0xFFFFFFFFU >> ((requested_class - 0x20) & 0x1F);
  }

  auto* const table = static_cast<std::uint8_t*>(allocation_value(&heap));
  auto* const end = table + region_count_value(&heap) * 0x14U;
  auto* const cached = static_cast<std::uint8_t*>(current_group_value(&heap));
  const auto has_class = [low_mask, high_mask](
                             const std::uint8_t* entry) noexcept {
    return (load_word(entry + 4U) & high_mask) != 0U ||
           (load_word(entry) & low_mask) != 0U;
  };

  auto* selected = cached;
  while (selected < end && !has_class(selected)) selected += 0x14U;
  if (selected == end) {
    auto* scan = table;
    while (scan < cached && !has_class(scan)) scan += 0x14U;
    if (scan != cached) {
      selected = scan;
    } else {
      scan = table;
      while (scan < end && load_word(scan + 8U) == 0U) scan += 0x14U;
      selected = scan;
      if (selected == end) {
        selected = static_cast<std::uint8_t*>(
            append_autodll_small_block_region());
        if (selected == nullptr) return nullptr;
      }

      const auto group_index = allocate_autodll_small_block_group(selected);
      auto* const descriptor = load_pointer(selected + 0x10U);
      store_word(descriptor, static_cast<std::uint32_t>(group_index));
      if (load_word(descriptor) == 0xFFFFFFFFU) return nullptr;
    }
  }

  current_group_value(&heap) = selected;
  auto* const descriptor = load_pointer(selected + 0x10U);
  auto group_index = static_cast<std::int32_t>(load_word(descriptor));
  bool group_has_class = false;
  if (group_index != -1) {
    const auto group = static_cast<std::uint32_t>(group_index);
    group_has_class =
        ((load_word(descriptor + 0x44U + group * 4U) & low_mask) |
         (load_word(descriptor + 0xC4U + group * 4U) & high_mask)) != 0U;
  }
  if (!group_has_class) {
    group_index = 0;
    while (((load_word(descriptor + 0x44U +
                        static_cast<std::uint32_t>(group_index) * 4U) &
             low_mask) |
            (load_word(descriptor + 0xC4U +
                       static_cast<std::uint32_t>(group_index) * 4U) &
             high_mask)) == 0U) {
      ++group_index;
    }
  }

  const auto selected_group = static_cast<std::uint32_t>(group_index);
  auto* const group = descriptor + 0x144U + selected_group * 0x204U;
  auto class_bits =
      load_word(descriptor + 0x44U + selected_group * 4U) & low_mask;
  std::uint32_t block_class = 0U;
  if (class_bits == 0U) {
    class_bits =
        load_word(descriptor + 0xC4U + selected_group * 4U) & high_mask;
    block_class = 0x20U;
  }
  while (static_cast<std::int32_t>(class_bits) >= 0) {
    class_bits <<= 1U;
    ++block_class;
  }

  auto* const head = group + block_class * 8U;
  auto* free_block = load_pointer(head + 4U);
  const auto free_size = load_word(free_block);
  const auto remaining = static_cast<std::int32_t>(free_size - aligned_size);
  auto remainder_class = static_cast<std::int32_t>((remaining >> 4U) - 1);
  if (remainder_class > 0x3F) remainder_class = 0x3F;

  if (static_cast<std::uint32_t>(remainder_class) != block_class) {
    remove_from_class(selected, descriptor, selected_group, free_block,
                      free_size);
    if (remaining != 0) {
      insert_into_class(selected, descriptor, selected_group, group,
                        free_block, static_cast<std::uint32_t>(remaining));
    }
  }

  if (remaining != 0) {
    store_word(free_block, static_cast<std::uint32_t>(remaining));
    store_word(free_block + remaining - 4, static_cast<std::uint32_t>(remaining));
  }

  auto* const allocation = free_block + static_cast<std::uint32_t>(remaining);
  store_word(allocation, aligned_size + 1U);
  store_word(allocation + aligned_size - 4U, aligned_size + 1U);

  const auto previous_group_count = load_word(group);
  store_word(group, previous_group_count + 1U);
  if (previous_group_count == 0U && selected == first_group_value(&heap) &&
      selected_group == current_group_index_value(&heap)) {
    first_group_value(&heap) = nullptr;
  }
  store_word(descriptor, selected_group);
  return allocation + 4U;
}

void __cdecl release_autodll_small_block(
    void* region_entry_pointer, void* allocation_pointer) noexcept {
  auto& dependencies = autodll_record_arena_dependencies();
  auto& heap = *dependencies.state;
  auto* region_entry = static_cast<std::uint8_t*>(region_entry_pointer);
  auto* const memory = static_cast<std::uint8_t*>(allocation_pointer);
  auto* const descriptor = load_pointer(region_entry + 0x10U);
  auto* const region_base = load_pointer(region_entry + 0x0CU);
  const auto group_index = static_cast<std::uint32_t>(
      (reinterpret_cast<std::uintptr_t>(memory) -
       reinterpret_cast<std::uintptr_t>(region_base)) >> 15U);
  auto* const group = descriptor + 0x144U + group_index * 0x204U;
  auto* block = memory - 4U;
  std::uint32_t block_size = load_word(block) - 1U;
  const auto previous_word = load_word(memory - 8U);

  if ((block_size & 1U) == 0U) {
    auto* const next = block + block_size;
    const auto next_size = load_word(next);
    if ((next_size & 1U) == 0U) {
      remove_from_class(region_entry, descriptor, group_index, next,
                        next_size);
      block_size += next_size;
    }
  }

  const auto next_class = small_block_class(block_size);
  const auto previous_is_allocated = (previous_word & 1U) != 0U;
  const auto previous_class = previous_is_allocated
                                  ? next_class
                                  : small_block_class(previous_word);
  if (!previous_is_allocated) {
    block -= previous_word;
    block_size += previous_word;
    const auto merged_class = small_block_class(block_size);
    if (previous_class != merged_class) {
      remove_from_class(region_entry, descriptor, group_index, block,
                        previous_word);
    }
  }
  const auto final_class = small_block_class(block_size);

  if (previous_is_allocated || previous_class != final_class) {
    insert_into_class(region_entry, descriptor, group_index, group, block,
                      block_size);
  }

  store_word(block, block_size);
  store_word(block + block_size - 4U, block_size);
  store_word(group, load_word(group) - 1U);
  if (load_word(group) == 0U) {
    auto* const current_region =
        static_cast<std::uint8_t*>(first_group_value(&heap));
    if (current_region != nullptr) {
      const auto current_index = current_group_index_value(&heap);
      auto* const current_base = load_pointer(current_region + 0x0CU);
      dependencies.virtual_free(
          current_base + current_index * 0x8000U, 0x8000U, 0x4000U);

      auto* const current_descriptor = load_pointer(current_region + 0x10U);
      const auto group_mask = 0x80000000U >> current_index;
      store_word(current_region + 8U,
                 load_word(current_region + 8U) | group_mask);
      store_word(current_descriptor + 0xC4U + current_index * 4U, 0U);
      auto* const committed_group_count = current_descriptor + 0x43U;
      const auto previous_committed_groups = *committed_group_count;
      *committed_group_count =
          static_cast<std::uint8_t>(previous_committed_groups - 1U);
      if (*committed_group_count == 0U) {
        store_word(current_region + 4U,
                   load_word(current_region + 4U) & ~1U);
      }

      if (load_word(current_region + 8U) == 0xFFFFFFFFU) {
        dependencies.virtual_free(current_base, 0U, 0x8000U);
        dependencies.heap_free(
            heap_value(dependencies), 0U, current_descriptor);
        auto* const table =
            static_cast<std::uint8_t*>(allocation_value(&heap));
        const auto table_end = reinterpret_cast<std::uintptr_t>(table) +
                               region_count_value(&heap) * 0x14U;
        const auto source =
            reinterpret_cast<std::uintptr_t>(current_region + 0x14U);
        std::memmove(current_region, current_region + 0x14U,
                     table_end - source);
        --region_count_value(&heap);
        if (reinterpret_cast<std::uintptr_t>(current_region) <
            reinterpret_cast<std::uintptr_t>(region_entry)) {
          region_entry -= 0x14U;
        }
        current_group_value(&heap) = allocation_value(&heap);
      }
    }
    first_group_value(&heap) = region_entry;
    current_group_index_value(&heap) = group_index;
  }
}

}  // namespace caocao::native
