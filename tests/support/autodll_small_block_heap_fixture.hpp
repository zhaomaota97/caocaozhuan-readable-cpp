#pragma once

#include <caocao/native/autodll_record_arena.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

struct AutoDllSmallBlockHeapVector {
  std::string name;
  std::string operation;
  std::string scenario;
  std::string expected;
};

namespace autodll_small_block_heap_test_support {

inline std::vector<AutoDllSmallBlockHeapVector> load_vectors(
    const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open small-block vectors");
  std::vector<AutoDllSmallBlockHeapVector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty() || line[0] == '#') continue;
    std::array<std::string, 4> fields{};
    std::istringstream row(line);
    for (auto& field : fields) std::getline(row, field, '\t');
    vectors.push_back({fields[0], fields[1], fields[2], fields[3]});
  }
  return vectors;
}

namespace detail {

inline constexpr std::size_t kBufferSize = 0x16000U;
inline constexpr std::size_t kTableOffset = 0x20U;
inline constexpr std::size_t kDescriptorOffset = 0x80U;
inline constexpr std::size_t kRegionOffset = 0x600U;
inline constexpr std::size_t kFirstOffset = 0x700U;
inline constexpr std::size_t kDescriptor1Offset = 0x9000U;
inline constexpr std::size_t kRegion1Offset = 0xA000U;
inline std::array<std::uint8_t, kBufferSize> buffer{};
inline std::string events;
inline std::string active_scenario;
inline std::uint32_t allocation_kind = 0U;

inline void write_word(std::size_t offset, std::uint32_t value) {
  std::memcpy(buffer.data() + offset, &value, sizeof(value));
}

inline std::uint32_t read_word(std::size_t offset) {
  std::uint32_t value = 0U;
  std::memcpy(&value, buffer.data() + offset, sizeof(value));
  return value;
}

inline void write_pointer(std::size_t offset, const void* value) {
  std::memcpy(buffer.data() + offset, &value, sizeof(value));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream text;
  text << std::hex << std::setfill('0') << std::setw(8) << value;
  return text.str();
}

inline std::uint32_t offset(const void* pointer) {
  if (pointer == nullptr) return 0xFFFFFFFFU;
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer) -
      reinterpret_cast<std::uintptr_t>(buffer.data()));
}

inline void* at(std::size_t offset_value) {
  return buffer.data() + offset_value;
}

inline void* __stdcall heap_allocate(
    void* heap, std::uint32_t flags, std::uint32_t bytes) noexcept {
  events += "ha:" + hex32(offset(heap)) + ':' + hex32(flags) + ':' +
            hex32(bytes) + ';';
  return active_scenario == "region_descriptor_failure"
             ? nullptr : at(kDescriptorOffset);
}

inline void* __stdcall heap_reallocate(
    void* heap, std::uint32_t flags, void* block,
    std::uint32_t bytes) noexcept {
  events += "hr:" + hex32(offset(heap)) + ':' + hex32(flags) + ':' +
            hex32(offset(block)) + ':' + hex32(bytes) + ';';
  return at(kTableOffset);
}

inline std::int32_t __stdcall heap_free(
    void* heap, std::uint32_t flags, void* block) noexcept {
  events += "hf:" + hex32(offset(heap)) + ':' + hex32(flags) + ':' +
            hex32(offset(block)) + ';';
  return 1;
}

inline void* __stdcall virtual_allocate(
    void* address, std::uint32_t bytes, std::uint32_t allocation_type,
    std::uint32_t protection) noexcept {
  events += "va:" + hex32(offset(address)) + ':' + hex32(bytes) + ':' +
            hex32(allocation_type) + ':' + hex32(protection) + ';';
  if (active_scenario == "region_virtual_failure" ||
      active_scenario == "alloc_group_failure") {
    return nullptr;
  }
  if (address != nullptr) return address;
  return at(active_scenario == "alloc_new_region" ? 0x4500U
                                                   : kRegionOffset);
}

inline std::int32_t __stdcall virtual_free(
    void* address, std::uint32_t bytes, std::uint32_t free_type) noexcept {
  events += "vf:" + hex32(offset(address)) + ':' + hex32(bytes) + ':' +
            hex32(free_type) + ';';
  return 1;
}

inline std::uint32_t normalized_hash() {
  const auto begin = reinterpret_cast<std::uintptr_t>(buffer.data());
  const auto end = begin + buffer.size();
  std::uint32_t hash = 2166136261U;
  for (std::size_t index = 0; index < buffer.size(); index += 4U) {
    auto word = read_word(index);
    const auto pointer = static_cast<std::uintptr_t>(word);
    if (pointer >= begin && pointer < end) {
      word = static_cast<std::uint32_t>(pointer - begin);
    }
    for (std::uint32_t byte = 0; byte < 4U; ++byte) {
      hash ^= (word >> (byte * 8U)) & 0xFFU;
      hash *= 16777619U;
    }
  }
  return hash;
}

inline void link_free(
    std::size_t group_offset, std::size_t block_offset,
    std::uint32_t size) {
  const auto block_class = size / 16U - 1U;
  const auto head_offset = group_offset + block_class * 8U;
  const auto mask = 0x80000000U >> block_class;
  write_word(block_offset, size);
  write_word(block_offset + size - 4U, size);
  write_pointer(block_offset + 4U, at(head_offset));
  write_pointer(block_offset + 8U, at(head_offset));
  write_pointer(head_offset + 4U, at(block_offset));
  write_pointer(head_offset + 8U, at(block_offset));
  buffer[kDescriptorOffset + 4U + block_class] = 1U;
  write_word(kDescriptorOffset + 0x44U, mask);
  write_word(kTableOffset, mask);
}

inline void initialize_group(std::size_t descriptor_offset,
                             std::uint32_t group_index = 0U) {
  write_word(descriptor_offset, group_index);
  buffer[descriptor_offset + 0x43U] = 1U;
  const auto group_offset = descriptor_offset + 0x144U + group_index * 0x204U;
  for (std::uint32_t block_class = 0U; block_class < 0x3FU; ++block_class) {
    const auto head_offset = group_offset + block_class * 8U;
    write_pointer(head_offset + 4U, at(head_offset));
    write_pointer(head_offset + 8U, at(head_offset));
  }
}

inline void configure() {
  buffer.fill(0U);
  events.clear();
  auto& dependencies = caocao::native::autodll_record_arena_dependencies();
  auto& heap = *dependencies.state;
  heap = {};
  dependencies.heap = at(0x1000U);
  dependencies.heap_allocate = &heap_allocate;
  dependencies.heap_reallocate = &heap_reallocate;
  dependencies.heap_free = &heap_free;
  dependencies.virtual_allocate = &virtual_allocate;
  dependencies.virtual_free = &virtual_free;

  if (active_scenario.rfind("region_", 0) == 0) {
    heap.allocation = at(kTableOffset);
    heap.region_count = 0U;
    heap.group_capacity = 0U;
  } else if (active_scenario.rfind("group_", 0) == 0) {
    heap.allocation = at(kTableOffset);
    heap.region_count = 1U;
    heap.group_capacity = 0x10U;
    write_pointer(kTableOffset + 0x0CU, at(kRegionOffset));
    write_pointer(kTableOffset + 0x10U, at(kDescriptorOffset));
    write_word(kTableOffset + 8U, active_scenario == "group_committed"
                                      ? 0x7FFFFFFFU : 0xFFFFFFFFU);
    buffer[kDescriptorOffset + 0x43U] = 1U;
  } else if (active_scenario.rfind("resize_", 0) == 0) {
    heap.allocation = at(kTableOffset);
    heap.region_count = 1U;
    heap.region_size = 0x3F8U;
    heap.first_group = at(kTableOffset);
    heap.current_group = at(kTableOffset);
    heap.group_capacity = 0x10U;
    write_pointer(kTableOffset + 0x0CU, at(kRegionOffset));
    write_pointer(kTableOffset + 0x10U, at(kDescriptorOffset));
    initialize_group(kDescriptorOffset);
    std::uint32_t current_size = 0x40U;
    std::uint32_t following_size = 1U;
    if (active_scenario == "resize_grow_merge") following_size = 0x40U;
    if (active_scenario == "resize_grow_exact") following_size = 0x20U;
    if (active_scenario == "resize_shrink_plain") current_size = 0x80U;
    if (active_scenario == "resize_shrink_merge") {
      current_size = 0x80U;
      following_size = 0x40U;
    }
    write_word(kFirstOffset, current_size + 1U);
    write_word(kFirstOffset + current_size - 4U, current_size + 1U);
    const auto following = kFirstOffset + current_size;
    if ((following_size & 1U) != 0U) {
      write_word(following, 1U);
    } else {
      link_free(kDescriptorOffset + 0x144U, following, following_size);
      write_word(following + following_size, 1U);
    }
  } else if (active_scenario.rfind("alloc_", 0) == 0) {
    heap.allocation = at(kTableOffset);
    heap.region_size = 0x3F8U;
    heap.group_capacity = 0x10U;
    if (active_scenario == "alloc_new_region") {
      heap.region_count = 0U;
      heap.current_group = at(kTableOffset);
    } else {
      heap.region_count = 1U;
      heap.current_group = at(kTableOffset);
      write_pointer(kTableOffset + 0x0CU, at(0x4500U));
      write_pointer(kTableOffset + 0x10U, at(kDescriptorOffset));
      if (active_scenario == "alloc_new_group" ||
          active_scenario == "alloc_group_failure") {
        write_word(kTableOffset + 8U, 0xFFFFFFFFU);
        write_word(kDescriptorOffset, 0xFFFFFFFFU);
      } else {
        initialize_group(kDescriptorOffset);
        write_word(kTableOffset + 8U, 0xFFFFFFFFU);
        link_free(kDescriptorOffset + 0x144U, 0x4700U, 0x80U);
      }
    }
  } else if (active_scenario.rfind("release_", 0) == 0) {
    heap.allocation = at(kTableOffset);
    heap.region_count = 2U;
    heap.region_size = 0x3F8U;
    heap.first_group = at(kTableOffset);
    heap.current_group = at(kTableOffset);
    heap.group_capacity = 0x10U;
    write_pointer(kTableOffset + 0x0CU, at(kRegionOffset));
    write_pointer(kTableOffset + 0x10U, at(kDescriptorOffset));
    write_pointer(kTableOffset + 0x20U, at(0x900U));
    write_pointer(kTableOffset + 0x24U, at(0xC00U));
    initialize_group(kDescriptorOffset);
    const bool release_region = active_scenario == "release_region";
    const bool decommit = active_scenario == "release_decommit" || release_region;
    const bool merge_next = active_scenario == "release_next";
    write_word(kTableOffset + 8U, release_region ? 0x7FFFFFFFU : 0U);
    write_word(kTableOffset + 4U, decommit ? 1U : 0U);
    buffer[kDescriptorOffset + 0x43U] = 1U;
    write_word(kDescriptorOffset + 0x144U, decommit ? 1U : 2U);
    if (merge_next) {
      const auto mask = 0x80000000U >> 3U;
      write_word(kTableOffset, mask);
      write_word(kDescriptorOffset + 0x44U, mask);
      buffer[kDescriptorOffset + 7U] = 1U;
      link_free(kDescriptorOffset + 0x144U, kFirstOffset + 0x40U, 0x40U);
    }
    write_word(kFirstOffset - 4U, 1U);
    write_word(kFirstOffset, 0x41U);
    write_word(kFirstOffset + 0x3CU, 0x41U);
    write_word(kFirstOffset + (merge_next ? 0x80U : 0x40U), 1U);
  }
}

inline void set_allocation_kind(std::string_view scenario) {
  allocation_kind = scenario.rfind("region_", 0) == 0 ? 1U :
                    scenario.rfind("group_", 0) == 0 ? 2U :
                    scenario.rfind("alloc_", 0) == 0 ? 3U : 0U;
}

}  // namespace detail

inline std::string run(const AutoDllSmallBlockHeapVector& vector) {
  using namespace caocao::native;
  detail::active_scenario = vector.scenario;
  detail::set_allocation_kind(vector.scenario);
  detail::configure();

  std::uint32_t result = 0U;
  if (vector.operation == "append") {
    result = detail::offset(append_autodll_small_block_region());
  } else if (vector.operation == "group") {
    result = static_cast<std::uint32_t>(allocate_autodll_small_block_group(
        detail::at(detail::kTableOffset)));
  } else if (vector.operation == "resize") {
    const auto requested = vector.scenario == "resize_grow_exact" ? 0x49U :
                           vector.scenario == "resize_grow_fail" ? 0x60U :
                           vector.scenario == "resize_grow_merge" ? 0x50U :
                           0x40U;
    result = static_cast<std::uint32_t>(resize_autodll_small_block(
        detail::at(detail::kTableOffset),
        detail::at(detail::kFirstOffset + 4U), requested));
  } else if (vector.operation == "allocate") {
    result = detail::offset(allocate_autodll_small_block(0x20U));
  } else if (vector.operation == "release") {
    release_autodll_small_block(detail::at(detail::kTableOffset),
                                detail::at(detail::kFirstOffset + 4U));
    result = 0xFFFFFFFFU;
  } else {
    throw std::runtime_error("unknown small-block operation");
  }

  const auto& heap = *autodll_record_arena_dependencies().state;
  std::ostringstream output;
  output << vector.name << " returns=" << detail::hex32(result)
         << " state=" << detail::hex32(detail::offset(heap.first_group)) << ':'
         << detail::hex32(heap.region_count) << ':'
         << detail::hex32(detail::offset(heap.allocation)) << ':'
         << detail::hex32(heap.region_size) << ':'
         << detail::hex32(detail::offset(heap.current_group)) << ':'
         << detail::hex32(heap.group_capacity) << ':'
         << detail::hex32(heap.current_group_index)
         << " hash=" << detail::hex32(detail::normalized_hash())
         << " events=" << detail::events;
  return output.str();
}

}  // namespace autodll_small_block_heap_test_support
