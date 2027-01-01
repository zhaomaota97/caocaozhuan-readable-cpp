#include <caocao/native/startup_heap.hpp>

#include <caocao/native/game_globals.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <limits>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {

namespace {

constexpr std::uint32_t kStaticMetadataAddress = 0x0048f568U;
constexpr std::size_t kMetadataSize = 0x2020U;
constexpr std::size_t kDescriptorCount = 0x400U;
constexpr std::size_t kReservedSize = 0x400000U;
constexpr std::size_t kCommitSize = 0x10000U;
constexpr std::size_t kPageSize = 0x1000U;
constexpr std::size_t kPageCount = kCommitSize / kPageSize;
constexpr std::uint32_t kUninitializedRegion = 0xffffffffU;
constexpr std::uint32_t kSmallBlockLimit = 0x1e0U;
constexpr std::uint32_t kEmptyPageUnits = 0xf0U;
constexpr std::uint32_t kEmptyPageBound = 0xf1U;
constexpr std::uint32_t kReclaimThreshold = 0x20U;
constexpr std::uintptr_t kNativePrivateHeap = 0x004BD764U;
constexpr std::uintptr_t kNativeCurrentMetadata = 0x00491588U;
constexpr std::uintptr_t kNativeReclaimCount = 0x004BD010U;
constexpr std::uintptr_t kNativeRetryFlag = 0x004BD00CU;
constexpr std::uintptr_t kNativeHeapVectorBegin = 0x004BD890U;
constexpr std::uintptr_t kNativeHeapVectorEnd = 0x004BD88CU;

alignas(4) std::array<std::uint8_t, kMetadataSize> static_metadata{};
HANDLE private_heap = nullptr;
std::uint32_t private_heap_address = 0;
std::uint32_t current_metadata = kStaticMetadataAddress;
std::uint32_t reclaim_count = 0;
std::uint32_t retry_flag = 0;
std::uint32_t heap_vector_begin = 0;
std::uint32_t heap_vector_end = 0;

template <typename T>
T& mapped_value(std::uintptr_t address, T& fallback) noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<T*>(address);
  }
  return fallback;
}

HANDLE& private_heap_storage() noexcept {
  return mapped_value(kNativePrivateHeap, private_heap);
}

std::uint32_t& current_metadata_storage() noexcept {
  return mapped_value(kNativeCurrentMetadata, current_metadata);
}

std::uint32_t& reclaim_count_storage() noexcept {
  return mapped_value(kNativeReclaimCount, reclaim_count);
}

std::uint32_t& retry_flag_storage() noexcept {
  return mapped_value(kNativeRetryFlag, retry_flag);
}

std::uint32_t& heap_vector_begin_storage() noexcept {
  return mapped_value(kNativeHeapVectorBegin, heap_vector_begin);
}

std::uint32_t& heap_vector_end_storage() noexcept {
  return mapped_value(kNativeHeapVectorEnd, heap_vector_end);
}

std::array<std::uint8_t, kMetadataSize>& static_metadata_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::array<std::uint8_t, kMetadataSize>*>(
        kStaticMetadataAddress);
  }
  return static_metadata;
}

void store_u32(void* base, std::size_t offset, std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(base) + offset, &value,
              sizeof(value));
}

std::uint32_t load_u32(const void* base, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(base) + offset,
              sizeof(value));
  return value;
}

std::uint8_t load_u8(const void* base, std::size_t offset) noexcept {
  std::uint8_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(base) + offset,
              sizeof(value));
  return value;
}

std::uint32_t native_address(const void* value) noexcept {
#if defined(_M_IX86)
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(value));
#else
  const auto address = reinterpret_cast<std::uintptr_t>(value);
  if (address > std::numeric_limits<std::uint32_t>::max()) return 0;
  return static_cast<std::uint32_t>(address);
#endif
}

void* native_pointer(std::uint32_t value) noexcept {
#if defined(_M_IX86)
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
#else
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
#endif
}

void* model_pointer(std::uint32_t value) noexcept {
  if (value >= kStaticMetadataAddress &&
      value < kStaticMetadataAddress + kMetadataSize) {
    if (native_image_is_mapped()) {
      return native_pointer(value);
    }
    return static_metadata.data() + (value - kStaticMetadataAddress);
  }
  return native_pointer(value);
}

std::uint32_t model_address(const void* value) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(value);
  if (native_image_is_mapped() &&
      address >= kStaticMetadataAddress &&
      address < kStaticMetadataAddress + kMetadataSize) {
    return static_cast<std::uint32_t>(address);
  }
  const auto static_begin =
      reinterpret_cast<std::uintptr_t>(static_metadata.data());
  if (address >= static_begin && address < static_begin + kMetadataSize) {
    return kStaticMetadataAddress +
           static_cast<std::uint32_t>(address - static_begin);
  }
  return native_address(value);
}

std::uint32_t descriptor_address(void* metadata,
                                 std::size_t index) noexcept {
  return model_address(metadata) + 0x18U +
         static_cast<std::uint32_t>(index * 8U);
}

std::uint32_t page_for_descriptor(const void* metadata,
                                  std::size_t index) noexcept {
  return load_u32(metadata, 0x10) +
         static_cast<std::uint32_t>(index * kPageSize);
}

std::uint32_t payload_address(std::uint32_t page,
                              std::uint32_t header) noexcept {
  return page + 0x100U + ((header - (page + 8U)) << 4U);
}

void release_heap_region_pointer(void* metadata) noexcept {
  VirtualFree(native_pointer(load_u32(metadata, 0x10)), 0, MEM_RELEASE);
  const auto metadata_model = model_address(metadata);
  if (current_metadata_storage() == metadata_model) {
    current_metadata_storage() = load_u32(metadata, 4);
  }
  if (metadata == static_metadata_storage().data()) {
    store_u32(metadata, 0x10, kUninitializedRegion);
    return;
  }

  const auto next = load_u32(metadata, 0);
  const auto previous = load_u32(metadata, 4);
  store_u32(model_pointer(previous), 0, next);
  store_u32(model_pointer(next), 4, previous);
  HeapFree(private_heap_storage(), 0, metadata);
}

void ensure_static_metadata() noexcept {
  auto& storage = static_metadata_storage();
  static const void* initialized_storage = nullptr;
  if (initialized_storage == storage.data()) return;
  store_u32(storage.data(), 0x00, kStaticMetadataAddress);
  store_u32(storage.data(), 0x04, kStaticMetadataAddress);
  store_u32(storage.data(), 0x08, kStaticMetadataAddress + 0x18);
  store_u32(storage.data(), 0x0c, kStaticMetadataAddress + 0x98);
  store_u32(storage.data(), 0x10, kUninitializedRegion);
  current_metadata_storage() = kStaticMetadataAddress;
  reclaim_count_storage() = 0;
  retry_flag_storage() = 0;
  initialized_storage = storage.data();
}

void release_dynamic_metadata(void* metadata) noexcept {
  if (metadata != static_metadata_storage().data()) {
    HeapFree(private_heap_storage(), 0, metadata);
  }
}

void initialize_descriptor_table(void* metadata) noexcept {
  auto* values = static_cast<std::uint8_t*>(metadata) + 0x18;
  for (std::size_t index = 0; index < kDescriptorCount; ++index) {
    store_u32(values, index * 8, index < 16 ? 0xf0U : 0xffffffffU);
    store_u32(values, index * 8 + 4, 0xf1U);
  }
}

void initialize_page_headers(void* region) noexcept {
  auto* base = static_cast<std::uint8_t*>(region);
  for (std::size_t index = 0; index < kPageCount; ++index) {
    auto* page = base + index * kPageSize;
    store_u32(page, 0, native_address(page + 8));
    store_u32(page, 4, 0xf0U);
    *reinterpret_cast<std::uint8_t*>(page + 0xf8) = 0xffU;
  }
}

}  // namespace

std::uint32_t initialize_private_heap() noexcept {
  ensure_static_metadata();

  auto& static_storage = static_metadata_storage();
  void* metadata = static_storage.data();
  if (load_u32(static_storage.data(), 0x10) != kUninitializedRegion) {
    metadata = HeapAlloc(private_heap_storage(), 0, kMetadataSize);
    if (metadata == nullptr) return 0;
  }

  void* region = VirtualAlloc(nullptr, kReservedSize, MEM_RESERVE,
                              PAGE_READWRITE);
  if (region == nullptr) {
    release_dynamic_metadata(metadata);
    return 0;
  }

  if (VirtualAlloc(region, kCommitSize, MEM_COMMIT, PAGE_READWRITE) ==
      nullptr) {
    VirtualFree(region, 0, MEM_RELEASE);
    release_dynamic_metadata(metadata);
    return 0;
  }

  const auto metadata_address = native_address(metadata);
  const auto metadata_model_address =
      metadata == static_storage.data() ? kStaticMetadataAddress
                                       : metadata_address;
  if (metadata == static_storage.data()) {
    if (load_u32(static_storage.data(), 0) == 0) {
      store_u32(static_storage.data(), 0, kStaticMetadataAddress);
    }
    if (load_u32(static_storage.data(), 4) == 0) {
      store_u32(static_storage.data(), 4, kStaticMetadataAddress);
    }
  } else {
    const auto tail = load_u32(static_storage.data(), 4);
    store_u32(metadata, 0, kStaticMetadataAddress);
    store_u32(metadata, 4, tail);
    store_u32(static_storage.data(), 4, metadata_address);
    store_u32(model_pointer(tail), 0, metadata_address);
  }

  const auto region_address = native_address(region);
  store_u32(metadata, 0x14, region_address + static_cast<std::uint32_t>(kReservedSize));
  store_u32(metadata, 0x10, region_address);
  store_u32(metadata, 0x08, metadata_model_address + 0x18);
  store_u32(metadata, 0x0c, metadata_model_address + 0x98);

  initialize_descriptor_table(metadata);
  std::memset(region, 0, kCommitSize);
  initialize_page_headers(region);
  return metadata == static_storage.data() ? kStaticMetadataAddress
                                            : metadata_address;
}

std::uint32_t initialize_startup_heap() noexcept {
  private_heap_storage() = HeapCreate(HEAP_NO_SERIALIZE, 0x1000, 0);
  private_heap_address = native_address(private_heap_storage());
  if (private_heap_storage() == nullptr) return 0;

  if (initialize_private_heap() == 0) {
    HeapDestroy(private_heap_storage());
    return 0;
  }
  return 1;
}

void release_heap_region(std::uint32_t metadata) noexcept {
  release_heap_region_pointer(model_pointer(metadata));
}

std::uint32_t allocate_page_block(
    std::uint32_t page, std::uint32_t available,
    std::uint32_t units) noexcept {
  auto* const initial =
      static_cast<std::uint8_t*>(native_pointer(load_u32(native_pointer(page), 0)));
  const auto end = page + 0xf8U;
  const auto page_available = load_u32(native_pointer(page), 4);

  if (units <= page_available) {
    *initial = static_cast<std::uint8_t>(units);
    if (native_address(initial) + units < end) {
      store_u32(native_pointer(page), 0, native_address(initial) + units);
      store_u32(native_pointer(page), 4, page_available - units);
    } else {
      store_u32(native_pointer(page), 0, page + 8U);
      store_u32(native_pointer(page), 4, 0);
    }
    return payload_address(page, native_address(initial));
  }

  auto* candidate = initial;
  if (initial[page_available] != 0) candidate = initial + page_available;
  if (native_address(candidate) + units < end) {
    do {
      std::uint8_t* next = nullptr;
      if (*candidate == 0) {
        next = candidate + 1;
        std::uint32_t run = 1;
        while (*next == 0) {
          ++next;
          ++run;
        }
        if (units <= run) {
          if (page + 0xf8U <= native_address(candidate) + units) {
            store_u32(native_pointer(page), 0, page + 8U);
            store_u32(native_pointer(page), 4, 0);
          } else {
            store_u32(native_pointer(page), 0,
                      native_address(candidate) + units);
            store_u32(native_pointer(page), 4, run - units);
          }
          *candidate = static_cast<std::uint8_t>(units);
          return payload_address(page, native_address(candidate));
        }
        if (candidate == initial) {
          store_u32(native_pointer(page), 4, run);
        } else {
          available -= run;
          if (available < units) return 0;
        }
      } else {
        next = candidate + *candidate;
      }
      candidate = next;
    } while (native_address(candidate) + units < end);
  }

  auto* const start = static_cast<std::uint8_t*>(native_pointer(page + 8U));
  candidate = start;
  if (start < initial) {
    while (native_address(candidate) + units < end) {
      std::uint8_t* next = nullptr;
      if (*candidate == 0) {
        next = candidate + 1;
        std::uint32_t run = 1;
        while (*next == 0) {
          ++next;
          ++run;
        }
        if (units <= run) {
          if (native_address(candidate) + units < end) {
            store_u32(native_pointer(page), 0,
                      native_address(candidate) + units);
            store_u32(native_pointer(page), 4, run - units);
          } else {
            store_u32(native_pointer(page), 0, page + 8U);
            store_u32(native_pointer(page), 4, 0);
          }
          *candidate = static_cast<std::uint8_t>(units);
          return payload_address(page, native_address(candidate));
        }
        available -= run;
        if (available < units) return 0;
      } else {
        next = candidate + *candidate;
      }
      candidate = next;
      if (native_address(initial) <= native_address(next)) return 0;
    }
  }
  return 0;
}

std::uint32_t reallocate_page_block(
    std::uint32_t metadata_model, std::uint32_t page,
    std::uint32_t block_header, std::uint32_t units) noexcept {
  void* const metadata = model_pointer(metadata_model);
  const auto page_index =
      (page - load_u32(metadata, 0x10)) >> 12U;
  const auto descriptor_model = descriptor_address(metadata, page_index);
  void* const descriptor = model_pointer(descriptor_model);
  auto* const header = static_cast<std::uint8_t*>(
      native_pointer(block_header));
  const auto old_units = static_cast<std::uint32_t>(*header);

  if (old_units > units) {
    *header = static_cast<std::uint8_t>(units);
    store_u32(descriptor, 4, kEmptyPageBound);
    store_u32(descriptor, 0,
              load_u32(descriptor, 0) + old_units - units);
    return 1;
  }
  if (old_units == units) return 0;

  const auto new_end = block_header + units;
  const auto page_end = page + 0xf8U;
  if (new_end > page_end) return 0;
  auto* cursor = header + old_units;
  const auto* const new_end_pointer = native_pointer(new_end);
  while (cursor < new_end_pointer && *cursor == 0) ++cursor;
  if (cursor != new_end_pointer) return 0;

  *header = static_cast<std::uint8_t>(units);
  const auto current = load_u32(native_pointer(page), 0);
  if (block_header <= current && current < new_end) {
    if (new_end < page_end) {
      store_u32(native_pointer(page), 0, new_end);
      cursor = static_cast<std::uint8_t*>(native_pointer(new_end));
      std::uint32_t trailing = 0;
      while (*cursor == 0) {
        ++cursor;
        ++trailing;
      }
      store_u32(native_pointer(page), 4, trailing);
    } else {
      store_u32(native_pointer(page), 0, page + 8U);
      store_u32(native_pointer(page), 4, 0);
    }
  }
  store_u32(descriptor, 0,
            load_u32(descriptor, 0) + old_units - units);
  return 1;
}

std::uint32_t allocate_small_block(std::uint32_t units) noexcept {
  ensure_static_metadata();
  const auto first_metadata = current_metadata_storage();
  auto metadata_model = first_metadata;

  do {
    void* const metadata = model_pointer(metadata_model);
    if (load_u32(metadata, 0x10) != kUninitializedRegion) {
      const auto initial_cursor_model = load_u32(metadata, 8);
      auto cursor_model = initial_cursor_model;
      auto* cursor = static_cast<std::uint32_t*>(
          model_pointer(cursor_model));
      const auto table_end = model_address(metadata) + 0x2018U;
      auto page = page_for_descriptor(
          metadata, (cursor_model - model_address(metadata) - 0x18U) >> 3U);

      while (cursor_model < table_end) {
        const auto available = *cursor;
        if (static_cast<std::int32_t>(available) >=
                static_cast<std::int32_t>(units) &&
            static_cast<std::int32_t>(units) <
                static_cast<std::int32_t>(cursor[1])) {
          const auto block = allocate_page_block(
              page, available, units);
          if (block != 0) {
            current_metadata_storage() = metadata_model;
            *cursor -= units;
            store_u32(metadata, 8, cursor_model);
            return block;
          }
          cursor[1] = units;
        }
        cursor += 2;
        cursor_model += 8U;
        page += static_cast<std::uint32_t>(kPageSize);
      }

      cursor_model = model_address(metadata) + 0x18U;
      cursor = static_cast<std::uint32_t*>(model_pointer(cursor_model));
      page = load_u32(metadata, 0x10);
      while (cursor_model < initial_cursor_model) {
        const auto available = *cursor;
        if (static_cast<std::int32_t>(available) >=
                static_cast<std::int32_t>(units) &&
            static_cast<std::int32_t>(units) <
                static_cast<std::int32_t>(cursor[1])) {
          const auto block = allocate_page_block(
              page, available, units);
          if (block != 0) {
            current_metadata_storage() = metadata_model;
            *cursor -= units;
            store_u32(metadata, 8, cursor_model);
            return block;
          }
          cursor[1] = units;
        }
        cursor += 2;
        cursor_model += 8U;
        page += static_cast<std::uint32_t>(kPageSize);
      }
    }

    metadata_model = load_u32(metadata, 0);
  } while (metadata_model != first_metadata);

  metadata_model = kStaticMetadataAddress;
  while (true) {
    void* const metadata = model_pointer(metadata_model);
    if (load_u32(metadata, 0x10) != kUninitializedRegion &&
        load_u32(metadata, 0x0c) != 0) {
      break;
    }
    metadata_model = load_u32(metadata, 0);
    if (metadata_model == kStaticMetadataAddress) {
      const auto initialized = initialize_private_heap();
      if (initialized == 0) return 0;
      metadata_model = initialized;
      const auto region = load_u32(model_pointer(metadata_model), 0x10);
      auto* const bitmap = static_cast<std::uint8_t*>(
          native_pointer(region + 8U));
      *bitmap = static_cast<std::uint8_t>(units);
      current_metadata_storage() = metadata_model;
      store_u32(native_pointer(region), 0, region + units + 8U);
      store_u32(native_pointer(region), 4, kEmptyPageUnits - units);
      store_u32(model_pointer(metadata_model), 0x18,
                load_u32(model_pointer(metadata_model), 0x18) -
                    (units & 0xffU));
      return region + 0x100U;
    }
  }

  void* const metadata = model_pointer(metadata_model);
  const auto candidate_model = load_u32(metadata, 0x0c);
  auto candidate = model_pointer(candidate_model);
  std::uint32_t page_count = 0;
  while (page_count < 16U && load_u32(candidate, 0) == 0xffffffffU) {
    ++page_count;
    candidate = static_cast<std::uint8_t*>(candidate) + 8;
  }

  const auto metadata_model_address = model_address(metadata);
  const auto page_index =
      (candidate_model - metadata_model_address - 0x18U) >> 3U;
  const auto page_address = load_u32(metadata, 0x10) +
                            page_index * static_cast<std::uint32_t>(kPageSize);
  if (VirtualAlloc(native_pointer(page_address), page_count * kPageSize,
                   MEM_COMMIT, PAGE_READWRITE) !=
      native_pointer(page_address)) {
    return 0;
  }

  auto descriptor_model = candidate_model;
  auto page = page_address;
  for (std::uint32_t index = 0; index < page_count; ++index) {
    void* const descriptor = model_pointer(descriptor_model);
    store_u32(descriptor, 0, kEmptyPageUnits);
    store_u32(descriptor, 4, kEmptyPageBound);
    store_u32(native_pointer(page), 0, page + 8U);
    store_u32(native_pointer(page), 4, kEmptyPageUnits);
    *static_cast<std::uint8_t*>(native_pointer(page + 0xf8U)) = 0xffU;
    descriptor_model += 8U;
    page += static_cast<std::uint32_t>(kPageSize);
  }

  const auto table_end = metadata_model_address + 0x2018U;
  while (descriptor_model < table_end &&
         load_u32(model_pointer(descriptor_model), 0) != 0xffffffffU) {
    descriptor_model += 8U;
  }
  current_metadata_storage() = metadata_model_address;
  store_u32(metadata, 0x0c,
            descriptor_model < table_end ? descriptor_model : 0);

  auto* const bitmap = static_cast<std::uint8_t*>(
      native_pointer(page_address + 8U));
  *bitmap = static_cast<std::uint8_t>(units);
  store_u32(metadata, 8, candidate_model);
  const auto descriptor = model_pointer(candidate_model);
  store_u32(descriptor, 0, load_u32(descriptor, 0) - units);
  store_u32(native_pointer(page_address), 0, page_address + units + 8U);
  store_u32(native_pointer(page_address), 4, kEmptyPageUnits - units);
  return page_address + 0x100U;
}

std::uint32_t allocate_heap_block_startup_heap_slot_2(std::uint32_t size) noexcept {
  const auto aligned = (size + 0x0fU) & 0xfffffff0U;
  if (aligned <= kSmallBlockLimit) {
    const auto block = allocate_small_block(aligned >> 4U);
    if (block != 0) return block;
  }
  return native_address(HeapAlloc(private_heap_storage(), 0, aligned));
}

std::uint32_t allocate_zeroed_block(
    std::int32_t element_size, std::int32_t element_count) noexcept {
  auto bytes = static_cast<std::uint32_t>(element_size) *
               static_cast<std::uint32_t>(element_count);
  if (bytes < 0xffffffe1U) {
    bytes = bytes == 0U ? 0x10U : (bytes + 0x0fU) & 0xfffffff0U;
  }
  while (true) {
    std::uint32_t block = 0;
    if (bytes < 0xffffffe1U) {
      if (bytes <= kSmallBlockLimit) {
        block = allocate_small_block(bytes >> 4U);
        if (block != 0) std::memset(native_pointer(block), 0, bytes);
      }
      if (block == 0) {
        block = native_address(
            HeapAlloc(private_heap_storage(), HEAP_ZERO_MEMORY, bytes));
      }
    }
    if (block != 0 || retry_flag_storage() == 0) return block;
    if (retry_heap_allocation(bytes) == 0) return 0;
  }
}

std::uint32_t reallocate_heap_block(
    std::uint32_t block, std::uint32_t size) noexcept {
  if (block == 0) return allocate_heap_block_main(size);
  if (size == 0) {
    free_heap_block_main(block);
    return 0;
  }

  if (size < 0xffffffe1U) {
    size = size == 0 ? 0x10U : (size + 0x0fU) & 0xfffffff0U;
  }

  while (true) {
    std::uint32_t result = 0;
    if (size < 0xffffffe1U) {
      std::uint32_t metadata = 0;
      std::uint32_t page = 0;
      const auto header =
          locate_block_header(block, &metadata, &page);
      if (header == 0) {
        result = native_address(HeapReAlloc(
            private_heap_storage(), 0, native_pointer(block), size));
      } else {
        auto* const header_bytes =
            static_cast<std::uint8_t*>(native_pointer(header));
        const auto copy_size =
            static_cast<std::uint32_t>(*header_bytes) << 4U;

        if (size < kSmallBlockLimit &&
            reallocate_page_block(
                metadata, page, header, size >> 4U) != 0) {
          result = block;
        } else {
          if (size < kSmallBlockLimit) {
            result = allocate_small_block(size >> 4U);
          }
          if (result != 0) {
            const auto copied = size < copy_size ? size : copy_size;
            std::memcpy(native_pointer(result), native_pointer(block),
                        copied);
            release_page_block(metadata, page, header);
          } else {
            result = native_address(HeapAlloc(private_heap_storage(), 0, size));
            if (result != 0) {
              const auto copied = size < copy_size ? size : copy_size;
              std::memcpy(native_pointer(result), native_pointer(block),
                          copied);
              release_page_block(metadata, page, header);
            }
          }
        }
      }
    }

    if (result != 0) return result;
    if (retry_flag_storage() == 0 ||
        retry_heap_allocation(size) == 0) {
      return 0;
    }
  }
}

std::uint32_t heap_block_size(std::uint32_t block) noexcept {
  std::uint32_t metadata = 0;
  std::uint32_t page = 0;
  const auto header = locate_block_header(block, &metadata, &page);
  if (header != 0) {
    return static_cast<std::uint32_t>(
               *static_cast<std::uint8_t*>(native_pointer(header)))
           << 4U;
  }
  return static_cast<std::uint32_t>(HeapSize(
      private_heap_storage(), 0, native_pointer(block)));
}

std::uint32_t allocate_heap_block_startup_heap_slot_1(
    std::uint32_t size, std::uint32_t retry) noexcept {
  if (size > 0xffffffe0U) return 0;
  if (size == 0) size = 1;
  while (true) {
    const auto block = allocate_heap_block_startup_heap_slot_2(size);
    if (block != 0) return block;
    if (retry == 0 ||
        retry_heap_allocation(size) == 0) {
      return 0;
    }
  }
}

std::uint32_t allocate_heap_block_main(std::uint32_t size) noexcept {
  return allocate_heap_block_startup_heap_slot_1(
      size, retry_flag_storage());
}

std::uint32_t allocate_heap_block_default_allocate(std::uint32_t size) noexcept {
  return allocate_heap_block_startup_heap_slot_1(size, 1);
}

void free_heap_block_default_free_heap_block(std::uint32_t block) noexcept {
  free_heap_block_main(block);
}

std::uint32_t initialize_heap_vector() noexcept {
  const auto block = allocate_heap_block_main(0x80U);
  heap_vector_begin_storage() = block;
  if (block == 0) std::abort();
  store_u32(native_pointer(block), 0, 0);
  heap_vector_end_storage() = block;
  return block;
}

std::uint32_t append_heap_vector(std::uint32_t value) noexcept {
  auto capacity = heap_block_size(heap_vector_begin_storage());
  auto required = heap_vector_end_storage() + sizeof(value) -
                  heap_vector_begin_storage();
  if (capacity < required) {
    capacity = heap_block_size(heap_vector_begin_storage());
    const auto block =
        reallocate_heap_block(heap_vector_begin_storage(), capacity + 0x10U);
    if (block == 0) return 0;
    const auto byte_delta =
        heap_vector_end_storage() - heap_vector_begin_storage();
    const auto element_offset =
        std::bit_cast<std::int32_t>(byte_delta) >> 2;
    heap_vector_begin_storage() = block;
    heap_vector_end_storage() =
        block + static_cast<std::uint32_t>(element_offset * sizeof(value));
  }

  store_u32(native_pointer(heap_vector_end_storage()), 0, value);
  heap_vector_end_storage() += sizeof(value);
  return value;
}

std::int32_t append_heap_vector_boolean(
    std::uint32_t value) noexcept {
  return append_heap_vector(value) == 0 ? -1 : 0;
}

std::uint32_t locate_block_header(
    std::uint32_t block, std::uint32_t* metadata_out,
    std::uint32_t* page_out) noexcept {
  ensure_static_metadata();
  auto metadata_model = kStaticMetadataAddress;
  while (true) {
    void* const metadata = model_pointer(metadata_model);
    const auto begin = load_u32(metadata, 0x10);
    const auto end = load_u32(metadata, 0x14);
    if (block > begin && block < end) {
      if ((block & 0x0fU) != 0 || (block & 0xfffU) < 0x100U) return 0;
      *metadata_out = metadata_model;
      const auto page = block & 0xfffff000U;
      *page_out = page;
      return page + 8U + ((block - page - 0x100U) >> 4U);
    }
    metadata_model = load_u32(metadata, 0);
    if (metadata_model == kStaticMetadataAddress) return 0;
  }
}

void release_page_block(
    std::uint32_t metadata_model, std::uint32_t page,
    std::uint32_t block_header) noexcept {
  void* const metadata = model_pointer(metadata_model);
  const auto page_index =
      (page - load_u32(metadata, 0x10)) >> 12U;
  const auto descriptor_model = descriptor_address(metadata, page_index);
  void* const descriptor = model_pointer(descriptor_model);
  auto* const header = static_cast<std::uint8_t*>(
      native_pointer(block_header));
  const auto released = static_cast<std::uint32_t>(*header);
  store_u32(descriptor, 0, load_u32(descriptor, 0) + released);
  *header = 0;
  store_u32(descriptor, 4, kEmptyPageBound);
  if (load_u32(descriptor, 0) == kEmptyPageUnits) {
    ++reclaim_count_storage();
    if (reclaim_count_storage() == kReclaimThreshold) {
      reclaim_committed_pages(0x10U);
    }
  }
}

void free_heap_block_main(std::uint32_t block) noexcept {
  if (block == 0) return;
  std::uint32_t metadata = 0;
  std::uint32_t page = 0;
  const auto header = locate_block_header(block, &metadata, &page);
  if (header != 0) {
    release_page_block(metadata, page, header);
  } else {
    HeapFree(private_heap_storage(), 0, native_pointer(block));
  }
}

void reclaim_committed_pages(std::uint32_t limit) noexcept {
  ensure_static_metadata();
  auto metadata_model = load_u32(static_metadata_storage().data(), 4);
  while (metadata_model != kStaticMetadataAddress && limit != 0) {
    void* const metadata = model_pointer(metadata_model);
    const auto previous = load_u32(metadata, 4);
    if (load_u32(metadata, 0x10) != kUninitializedRegion) {
      std::uint32_t reclaimed = 0;
      auto page_offset = 0x3ff000U;
      auto descriptor_model = model_address(metadata) + 0x2010U;
      while (static_cast<std::int32_t>(page_offset) >= 0) {
        void* const descriptor = model_pointer(descriptor_model);
        if (load_u32(descriptor, 0) == kEmptyPageUnits &&
            VirtualFree(native_pointer(load_u32(metadata, 0x10) + page_offset),
                        0x1000U, MEM_DECOMMIT) != 0) {
          store_u32(descriptor, 0, 0xffffffffU);
          --reclaim_count_storage();
          const auto candidate = load_u32(metadata, 0x0c);
          if (candidate == 0 || descriptor_model < candidate) {
            store_u32(metadata, 0x0c, descriptor_model);
          }
          ++reclaimed;
          --limit;
          if (limit == 0) break;
        }
        page_offset -= 0x1000U;
        descriptor_model -= 8U;
      }

      if (reclaimed != 0 &&
          load_u32(model_pointer(model_address(metadata) + 0x18U), 0) ==
              0xffffffffU) {
        bool all_uninitialized = true;
        auto descriptor = model_address(metadata) + 0x20U;
        for (std::uint32_t index = 1; index < kDescriptorCount; ++index) {
          if (load_u32(model_pointer(descriptor), 0) != 0xffffffffU) {
            all_uninitialized = false;
            break;
          }
          descriptor += 8U;
        }
        if (all_uninitialized) {
          release_heap_region_pointer(metadata);
        }
      }
    }
    metadata_model = previous;
  }
}

StartupHeapSnapshot snapshot_startup_heap(std::uint32_t metadata) noexcept {
  StartupHeapSnapshot snapshot{};
  snapshot.metadata = metadata;
  void* descriptor = model_pointer(metadata);
  snapshot.next = load_u32(descriptor, 0);
  snapshot.previous = load_u32(descriptor, 4);
  snapshot.descriptor_table = load_u32(descriptor, 8);
  snapshot.page_header_table = load_u32(descriptor, 0xc);
  snapshot.region_begin = load_u32(descriptor, 0x10);
  snapshot.region_end = load_u32(descriptor, 0x14);
  snapshot.descriptor_bytes = static_cast<const std::uint8_t*>(descriptor) + 0x18;
  snapshot.region_bytes = static_cast<const std::uint8_t*>(
      native_pointer(snapshot.region_begin));

  for (std::size_t index = 0; index < snapshot.descriptor_prefix.size();
       ++index) {
    snapshot.descriptor_prefix[index] =
        load_u32(descriptor, 0x18 + index * 8);
  }

  const void* region = native_pointer(snapshot.region_begin);
  for (std::size_t index = 0; index < 2; ++index) {
    const auto* page = static_cast<const std::uint8_t*>(region) +
                       index * kPageSize;
    snapshot.first_pages[index] = {
        load_u32(page, 0), load_u32(page, 4), load_u8(page, 0xf8)};
    const auto* last_page = static_cast<const std::uint8_t*>(region) +
                            (kPageCount - 2 + index) * kPageSize;
    snapshot.last_pages[index] = {
        load_u32(last_page, 0), load_u32(last_page, 4),
        load_u8(last_page, 0xf8)};
  }
  return snapshot;
}

std::uint32_t startup_heap_handle() noexcept {
  return private_heap_address;
}

std::uint32_t startup_heap_current_metadata() noexcept {
  return current_metadata_storage();
}

std::uint32_t startup_heap_reclaim_count() noexcept {
  return reclaim_count_storage();
}

void set_startup_heap_retry_flag(std::uint32_t value) noexcept {
  retry_flag_storage() = value;
}

std::uint32_t swap_startup_heap_retry_flag(
    std::uint32_t value) noexcept {
  const auto previous = retry_flag_storage();
  retry_flag_storage() = value;
  return previous;
}

std::uint32_t startup_heap_vector_begin() noexcept {
  return heap_vector_begin_storage();
}

std::uint32_t startup_heap_vector_end() noexcept {
  return heap_vector_end_storage();
}

}  // namespace caocao::native
