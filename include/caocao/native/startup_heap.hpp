#pragma once

#include <array>
#include <cstdint>

namespace caocao::native {

struct StartupHeapSnapshot {
  std::uint32_t metadata;
  std::uint32_t next;
  std::uint32_t previous;
  std::uint32_t descriptor_table;
  std::uint32_t page_header_table;
  std::uint32_t region_begin;
  std::uint32_t region_end;
  const std::uint8_t* descriptor_bytes;
  const std::uint8_t* region_bytes;
  std::array<std::uint32_t, 20> descriptor_prefix;
  std::array<std::array<std::uint32_t, 3>, 2> first_pages;
  std::array<std::array<std::uint32_t, 3>, 2> last_pages;
};

std::uint32_t initialize_startup_heap() noexcept;
std::uint32_t initialize_private_heap() noexcept;
std::uint32_t allocate_heap_block_main(std::uint32_t size) noexcept;
std::uint32_t allocate_heap_block_startup_heap_slot_1(
    std::uint32_t size, std::uint32_t retry) noexcept;
std::uint32_t allocate_heap_block_default_allocate(std::uint32_t size) noexcept;
std::uint32_t allocate_heap_block_startup_heap_slot_2(std::uint32_t size) noexcept;
std::uint32_t allocate_zeroed_block(
    std::int32_t element_size, std::int32_t element_count) noexcept;
std::uint32_t initialize_heap_vector() noexcept;
std::uint32_t append_heap_vector(std::uint32_t value) noexcept;
std::int32_t append_heap_vector_boolean(
    std::uint32_t value) noexcept;
std::uint32_t reallocate_heap_block(
    std::uint32_t block, std::uint32_t size) noexcept;
std::uint32_t heap_block_size(std::uint32_t block) noexcept;
std::uint32_t allocate_small_block(std::uint32_t units) noexcept;
std::uint32_t allocate_page_block(
    std::uint32_t page, std::uint32_t available,
    std::uint32_t units) noexcept;
std::uint32_t locate_block_header(
    std::uint32_t block, std::uint32_t* metadata,
    std::uint32_t* page) noexcept;
void release_page_block(
    std::uint32_t metadata, std::uint32_t page,
    std::uint32_t block_header) noexcept;
void free_heap_block_main(std::uint32_t block) noexcept;
void free_heap_block_default_free_heap_block(std::uint32_t block) noexcept;
void release_heap_region(std::uint32_t metadata) noexcept;
void reclaim_committed_pages(std::uint32_t limit) noexcept;
std::uint32_t reallocate_page_block(
    std::uint32_t metadata, std::uint32_t page,
    std::uint32_t block_header, std::uint32_t units) noexcept;
StartupHeapSnapshot snapshot_startup_heap(std::uint32_t metadata) noexcept;
std::uint32_t startup_heap_handle() noexcept;
std::uint32_t startup_heap_current_metadata() noexcept;
std::uint32_t startup_heap_reclaim_count() noexcept;
void set_startup_heap_retry_flag(std::uint32_t value) noexcept;
std::uint32_t swap_startup_heap_retry_flag(
    std::uint32_t value) noexcept;
std::uint32_t startup_heap_vector_begin() noexcept;
std::uint32_t startup_heap_vector_end() noexcept;

}  // namespace caocao::native
