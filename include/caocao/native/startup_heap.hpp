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

std::uint32_t initialize_startup_heap_483bc0() noexcept;
std::uint32_t initialize_private_heap_483ea0() noexcept;
std::uint32_t allocate_heap_block_482890(std::uint32_t size) noexcept;
std::uint32_t allocate_heap_block_4828b0(
    std::uint32_t size, std::uint32_t retry) noexcept;
std::uint32_t allocate_heap_block_480fe0(std::uint32_t size) noexcept;
std::uint32_t allocate_heap_block_482900(std::uint32_t size) noexcept;
std::uint32_t initialize_heap_vector_481120() noexcept;
std::uint32_t append_heap_vector_481080(std::uint32_t value) noexcept;
std::int32_t append_heap_vector_boolean_481100(
    std::uint32_t value) noexcept;
std::uint32_t reallocate_heap_block_482a20(
    std::uint32_t block, std::uint32_t size) noexcept;
std::uint32_t heap_block_size_482bc0(std::uint32_t block) noexcept;
std::uint32_t allocate_small_block_484200(std::uint32_t units) noexcept;
std::uint32_t allocate_page_block_484440(
    std::uint32_t page, std::uint32_t available,
    std::uint32_t units) noexcept;
std::uint32_t locate_block_header_484140(
    std::uint32_t block, std::uint32_t* metadata,
    std::uint32_t* page) noexcept;
void release_page_block_4841a0(
    std::uint32_t metadata, std::uint32_t page,
    std::uint32_t block_header) noexcept;
void free_heap_block_482940(std::uint32_t block) noexcept;
void free_heap_block_481020(std::uint32_t block) noexcept;
void release_heap_region_484010(std::uint32_t metadata) noexcept;
void reclaim_committed_pages_484070(std::uint32_t limit) noexcept;
std::uint32_t reallocate_page_block_4845c0(
    std::uint32_t metadata, std::uint32_t page,
    std::uint32_t block_header, std::uint32_t units) noexcept;
StartupHeapSnapshot snapshot_startup_heap(std::uint32_t metadata) noexcept;
std::uint32_t startup_heap_handle_4bd764() noexcept;
std::uint32_t startup_heap_current_metadata_491588() noexcept;
std::uint32_t startup_heap_reclaim_count_4bd010() noexcept;
void set_startup_heap_retry_flag_4bd00c(std::uint32_t value) noexcept;
std::uint32_t swap_startup_heap_retry_flag_480ff0(
    std::uint32_t value) noexcept;
std::uint32_t startup_heap_vector_begin_4bd890() noexcept;
std::uint32_t startup_heap_vector_end_4bd88c() noexcept;

}  // namespace caocao::native
