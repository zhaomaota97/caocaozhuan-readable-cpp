#include <caocao/native/startup_heap.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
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

alignas(4) std::array<std::uint8_t, kMetadataSize> static_metadata{};
HANDLE private_heap = nullptr;
std::uint32_t private_heap_address = 0;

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
  if (value == kStaticMetadataAddress) return static_metadata.data();
  return native_pointer(value);
}

void ensure_static_metadata() noexcept {
  static const bool initialized = [] {
    store_u32(static_metadata.data(), 0x00, kStaticMetadataAddress);
    store_u32(static_metadata.data(), 0x04, kStaticMetadataAddress);
    store_u32(static_metadata.data(), 0x08, kStaticMetadataAddress + 0x18);
    store_u32(static_metadata.data(), 0x0c, kStaticMetadataAddress + 0x98);
    store_u32(static_metadata.data(), 0x10, kUninitializedRegion);
    return true;
  }();
  (void)initialized;
}

void release_dynamic_metadata(void* metadata) noexcept {
  if (metadata != static_metadata.data()) {
    HeapFree(private_heap, 0, metadata);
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

std::uint32_t initialize_private_heap_483ea0() noexcept {
  ensure_static_metadata();

  void* metadata = static_metadata.data();
  if (load_u32(static_metadata.data(), 0x10) != kUninitializedRegion) {
    metadata = HeapAlloc(private_heap, 0, kMetadataSize);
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
      metadata == static_metadata.data() ? kStaticMetadataAddress
                                         : metadata_address;
  if (metadata == static_metadata.data()) {
    if (load_u32(static_metadata.data(), 0) == 0) {
      store_u32(static_metadata.data(), 0, kStaticMetadataAddress);
    }
    if (load_u32(static_metadata.data(), 4) == 0) {
      store_u32(static_metadata.data(), 4, kStaticMetadataAddress);
    }
  } else {
    const auto tail = load_u32(static_metadata.data(), 4);
    store_u32(metadata, 0, kStaticMetadataAddress);
    store_u32(metadata, 4, tail);
    store_u32(static_metadata.data(), 4, metadata_address);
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
  return metadata_address;
}

std::uint32_t initialize_startup_heap_483bc0() noexcept {
  private_heap = HeapCreate(HEAP_NO_SERIALIZE, 0x1000, 0);
  private_heap_address = native_address(private_heap);
  if (private_heap == nullptr) return 0;

  if (initialize_private_heap_483ea0() == 0) {
    HeapDestroy(private_heap);
    return 0;
  }
  return 1;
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

std::uint32_t startup_heap_handle_4bd764() noexcept {
  return private_heap_address;
}

}  // namespace caocao::native
