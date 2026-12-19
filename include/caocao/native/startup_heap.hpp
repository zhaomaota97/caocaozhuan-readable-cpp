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
StartupHeapSnapshot snapshot_startup_heap(std::uint32_t metadata) noexcept;
std::uint32_t startup_heap_handle_4bd764() noexcept;

}  // namespace caocao::native
