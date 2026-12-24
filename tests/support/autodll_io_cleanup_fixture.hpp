#pragma once

#include <caocao/native/autodll_io_init.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

struct AutoDllIoCleanupVector {
  std::string name;
  std::map<std::uint32_t, std::uint32_t> slots;
  std::map<std::uint32_t, std::uint32_t> counters;
  std::uint32_t capacity = 0U;
  std::string expected;
};

namespace autodll_io_cleanup_test_support {

inline std::uint32_t parse_word(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::map<std::uint32_t, std::uint32_t> parse_map(
    const std::string& text) {
  std::map<std::uint32_t, std::uint32_t> result;
  std::istringstream stream(text);
  std::string assignment;
  while (std::getline(stream, assignment, ',')) {
    if (assignment.empty()) continue;
    const auto separator = assignment.find(':');
    if (separator == std::string::npos) {
      throw std::runtime_error("invalid AutoDLL I/O cleanup map");
    }
    result[parse_word(assignment.substr(0, separator))] =
        parse_word(assignment.substr(separator + 1U));
  }
  return result;
}

inline std::vector<AutoDllIoCleanupVector> load_vectors(
    const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open AutoDLL cleanup vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<AutoDllIoCleanupVector> vectors;
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty() || line[0] == '#') continue;
    std::array<std::string, 5> fields{};
    std::istringstream row(line);
    for (auto& field : fields) std::getline(row, field, '\t');
    vectors.push_back({fields[0], parse_map(fields[1]), parse_map(fields[2]),
                       parse_word(fields[3]), fields[4]});
  }
  return vectors;
}

namespace detail {

inline constexpr std::size_t kBufferSize = 0x20000U;
inline std::array<std::uint8_t, kBufferSize> buffer{};
inline std::string trace;

inline std::string hex32(std::uint32_t value) {
  std::ostringstream text;
  text << std::hex << std::setfill('0') << std::setw(8) << value;
  return text.str();
}

inline std::uint32_t offset_of(const void* pointer) {
  if (pointer == nullptr) return 0xFFFFFFFFU;
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer) -
      reinterpret_cast<std::uintptr_t>(buffer.data()));
}

inline void __stdcall record_delete(void* section) noexcept {
  trace += "delete:" + hex32(offset_of(section)) + ';';
}

inline void __cdecl record_free(void* chunk) noexcept {
  trace += "free:" + hex32(offset_of(chunk)) + ';';
}

inline std::uint32_t hash_chunk(const void* pointer) {
  const auto* bytes = static_cast<const std::uint8_t*>(pointer);
  std::uint32_t hash = 0x811C9DC5U;
  for (std::uint32_t index = 0; index < caocao::native::kAutoDllIoChunkBytes;
       ++index) {
    hash ^= bytes[index];
    hash *= 0x01000193U;
  }
  return hash;
}

}  // namespace detail

inline std::string run(const AutoDllIoCleanupVector& vector) {
  using namespace caocao::native;
  detail::buffer.fill(0x5AU);
  detail::trace.clear();
  AutoDllIoInitializationState state{};
  state.capacity = vector.capacity;

  for (const auto& [slot, offset] : vector.slots) {
    if (slot >= state.chunks.size()) {
      throw std::runtime_error("AutoDLL I/O cleanup slot is out of range");
    }
    auto* chunk = reinterpret_cast<AutoDllIoHandle*>(
        detail::buffer.data() + offset);
    state.chunks[slot] = chunk;
    for (std::uint32_t index = 0; index < kAutoDllIoHandlesPerChunk;
         ++index) {
      chunk[index].critical_section_initialization_count = 0U;
    }
  }
  for (const auto& [global_index, counter] : vector.counters) {
    auto* chunk = static_cast<AutoDllIoHandle*>(
        state.chunks[global_index / kAutoDllIoHandlesPerChunk]);
    if (chunk == nullptr) {
      throw std::runtime_error("AutoDLL I/O cleanup counter has no chunk");
    }
    chunk[global_index % kAutoDllIoHandlesPerChunk]
        .critical_section_initialization_count = counter;
  }

  reset_autodll_io_initialization_dependencies();
  auto& hooks = autodll_io_initialization_dependencies();
  hooks.state = &state;
  hooks.delete_critical_section = &detail::record_delete;
  hooks.free_chunk = &detail::record_free;
  destroy_autodll_io_handles();

  std::ostringstream output;
  output << vector.name << " trace=" << detail::trace << " capacity="
         << detail::hex32(state.capacity) << " slots=";
  bool first = true;
  for (std::size_t slot = 0; slot < state.chunks.size(); ++slot) {
    if (state.chunks[slot] != nullptr) {
      if (!first) output << ',';
      first = false;
      output << slot << ':' << detail::hex32(
          detail::offset_of(state.chunks[slot]));
    }
  }
  if (first) output << "none";
  output << " chunks=";
  first = true;
  for (const auto& [slot, offset] : vector.slots) {
    if (!first) output << ',';
    first = false;
    output << slot << ':' << detail::hex32(detail::hash_chunk(
        detail::buffer.data() + offset));
  }
  if (first) output << "none";

  reset_autodll_io_initialization_dependencies();
  return output.str();
}

}  // namespace autodll_io_cleanup_test_support
