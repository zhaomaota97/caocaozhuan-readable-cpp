#pragma once

#include <caocao/native/autodll_io_init.hpp>

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

struct AutoDllIoInitVector {
  std::string name;
  bool reserved_present = false;
  bool reserved_pointer_present = false;
  std::int32_t reserved_count = 0;
  std::vector<std::uint8_t> flags;
  std::vector<std::uint32_t> handles;
  std::array<std::uint32_t, 3> standard_handles{};
  std::array<std::uint32_t, 3> standard_types{};
  std::uint32_t allocation_failure_after = 0U;
  std::string initialization_pattern;
  std::string expected;
};

namespace autodll_io_init_test_support {

inline std::uint32_t parse_word(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<std::uint8_t> parse_bytes(const std::string& text) {
  std::vector<std::uint8_t> result;
  for (std::size_t index = 0; index + 1U < text.size(); index += 2U) {
    result.push_back(static_cast<std::uint8_t>(
        std::stoul(text.substr(index, 2U), nullptr, 16)));
  }
  return result;
}

inline std::vector<std::uint32_t> parse_words(const std::string& text) {
  std::vector<std::uint32_t> result;
  std::istringstream stream(text);
  std::string value;
  while (std::getline(stream, value, ',')) {
    if (!value.empty()) result.push_back(parse_word(value));
  }
  return result;
}

inline std::vector<AutoDllIoInitVector> load_vectors(
    const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open AutoDLL I/O vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<AutoDllIoInitVector> vectors;
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty() || line[0] == '#') continue;
    std::array<std::string, 11> fields{};
    std::istringstream row(line);
    for (auto& field : fields) std::getline(row, field, '\t');
    AutoDllIoInitVector vector;
    vector.name = fields[0];
    vector.reserved_present = parse_word(fields[1]) != 0U;
    vector.reserved_pointer_present = parse_word(fields[2]) != 0U;
    vector.reserved_count = static_cast<std::int32_t>(parse_word(fields[3]));
    vector.flags = parse_bytes(fields[4]);
    vector.handles = parse_words(fields[5]);
    const auto standard_handles = parse_words(fields[6]);
    const auto standard_types = parse_words(fields[7]);
    for (std::size_t index = 0; index < 3U; ++index) {
      vector.standard_handles[index] = standard_handles[index];
      vector.standard_types[index] = standard_types[index];
    }
    vector.allocation_failure_after = parse_word(fields[8]);
    vector.initialization_pattern = fields[9];
    vector.expected = fields[10];
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

namespace detail {

inline constexpr std::size_t kBufferSize = 0x20000U;
inline constexpr std::uint32_t kInitialAllocationCursor = 0x400U;
inline std::array<std::uint8_t, kBufferSize> buffer{};
inline std::vector<std::uint8_t> reserved_blob;
inline const AutoDllIoInitVector* active_vector = nullptr;
inline std::string trace;
inline std::uint32_t allocation_calls = 0U;
inline std::uint32_t allocation_cursor = kInitialAllocationCursor;
inline std::size_t initialization_index = 0U;

inline std::string hex32(std::uint32_t value) {
  std::ostringstream text;
  text << std::hex << std::setfill('0') << std::setw(8) << value;
  return text.str();
}

inline std::uint32_t pointer_offset(const void* pointer) {
  if (pointer == nullptr) return 0xFFFFFFFFU;
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer) -
      reinterpret_cast<std::uintptr_t>(buffer.data()));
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

inline void __stdcall provide_startup_information(void* information) noexcept {
  trace += "startup;";
  auto* startup = static_cast<STARTUPINFOA*>(information);
  std::memset(startup, 0, sizeof(*startup));
  if (active_vector->reserved_present) {
    startup->cbReserved2 = 1U;
    if (active_vector->reserved_pointer_present) {
      startup->lpReserved2 = reserved_blob.data();
    }
  }
}

inline std::uint32_t __stdcall provide_file_type(
    std::uint32_t handle) noexcept {
  trace += "type:" + hex32(handle) + ';';
  for (std::size_t index = 0; index < active_vector->handles.size(); ++index) {
    if (active_vector->handles[index] == handle) return 1U;
  }
  for (std::size_t index = 0; index < 3U; ++index) {
    if (active_vector->standard_handles[index] == handle) {
      return active_vector->standard_types[index];
    }
  }
  return 0U;
}

inline std::uint32_t __stdcall provide_standard_handle(
    std::uint32_t selector) noexcept {
  trace += "std:" + hex32(selector) + ';';
  if (selector == 0xFFFFFFF6U) return active_vector->standard_handles[0];
  if (selector == 0xFFFFFFF5U) return active_vector->standard_handles[1];
  return active_vector->standard_handles[2];
}

inline std::int32_t __stdcall record_handle_count(
    std::uint32_t count) noexcept {
  trace += "set-count:" + hex32(count) + ';';
  return 0;
}

inline void* __cdecl allocate_chunk(std::uint32_t size) noexcept {
  ++allocation_calls;
  if (active_vector->allocation_failure_after != 0U &&
      allocation_calls >= active_vector->allocation_failure_after) {
    trace += "alloc:" + hex32(size) + ":fail;";
    return nullptr;
  }
  void* allocation = buffer.data() + allocation_cursor;
  trace += "alloc:" + hex32(size) + ':' + hex32(allocation_cursor) + ';';
  allocation_cursor += size;
  return allocation;
}

inline std::uint32_t __stdcall initialize_critical_section(
    void* section, std::uint32_t spin_count) noexcept {
  const bool succeeds =
      initialization_index >= active_vector->initialization_pattern.size() ||
      active_vector->initialization_pattern[initialization_index] == '1';
  ++initialization_index;
  trace += "init:" + hex32(pointer_offset(section)) + ':' +
           hex32(spin_count) + ':' + (succeeds ? "1;" : "0;");
  std::memset(section, static_cast<int>(0x90U + initialization_index), 0x18U);
  return succeeds ? 1U : 0U;
}

inline std::string entry_text(
    const caocao::native::AutoDllIoHandle& entry,
    std::uint32_t index) {
  return std::to_string(index) + ':' + hex32(entry.os_handle) + ':' +
         hex32(entry.flags) + ':' + hex32(entry.initial_mode) + ':' +
         hex32(entry.critical_section_initialization_count);
}

}  // namespace detail

inline std::string run(const AutoDllIoInitVector& vector) {
  using namespace caocao::native;
  detail::buffer.fill(0x5AU);
  detail::reserved_blob.clear();
  detail::active_vector = &vector;
  detail::trace.clear();
  detail::allocation_calls = 0U;
  detail::allocation_cursor = detail::kInitialAllocationCursor;
  detail::initialization_index = 0U;

  if (vector.reserved_present && vector.reserved_pointer_present) {
    const auto count = vector.reserved_count > 0 ? vector.reserved_count : 0;
    detail::reserved_blob.assign(
        4U + static_cast<std::size_t>(count) * 5U, 0U);
    std::memcpy(detail::reserved_blob.data(), &vector.reserved_count, 4U);
    for (std::int32_t index = 0; index < count; ++index) {
      std::uint32_t handle = 0xFFFFFFFFU;
      std::memcpy(detail::reserved_blob.data() + 4U + count + index * 4,
                  &handle, 4U);
    }
    if (!vector.flags.empty()) {
      std::memcpy(detail::reserved_blob.data() + 4U, vector.flags.data(),
                  std::min<std::size_t>(vector.flags.size(), count));
    }
    for (std::size_t index = 0; index < vector.handles.size() &&
                                index < static_cast<std::size_t>(count);
         ++index) {
      std::memcpy(detail::reserved_blob.data() + 4U + count + index * 4,
                  &vector.handles[index], 4U);
    }
  }

  reset_autodll_io_initialization_dependencies();
  AutoDllIoInitializationState state{};
  auto& hooks = autodll_io_initialization_dependencies();
  hooks.state = &state;
  hooks.get_startup_information = &detail::provide_startup_information;
  hooks.get_file_type = &detail::provide_file_type;
  hooks.get_standard_handle = &detail::provide_standard_handle;
  hooks.set_handle_count = &detail::record_handle_count;
  hooks.allocate_chunk = &detail::allocate_chunk;
  hooks.initialize_critical_section = &detail::initialize_critical_section;
  const auto result = initialize_autodll_io_handles();

  std::ostringstream output;
  output << vector.name << " returns=" << detail::hex32(
      static_cast<std::uint32_t>(result)) << " trace=" << detail::trace
         << " capacity=" << detail::hex32(state.capacity) << " chunks=";
  if (state.capacity == 0U) {
    output << "none";
  } else {
    for (std::uint32_t index = 0; index < state.capacity / 32U; ++index) {
      if (index != 0U) output << ',';
      output << detail::hex32(detail::pointer_offset(state.chunks[index]))
             << ':' << detail::hex32(detail::hash_chunk(state.chunks[index]));
    }
  }
  output << " entries=";
  bool first = true;
  for (std::uint32_t index = 0; index < state.capacity; ++index) {
    const auto* chunk = static_cast<const AutoDllIoHandle*>(
        state.chunks[index / 32U]);
    const auto& entry = chunk[index % 32U];
    if (entry.os_handle == 0xFFFFFFFFU && entry.flags == 0U &&
        entry.critical_section_initialization_count == 0U &&
        entry.initial_mode == 0x0AU) {
      continue;
    }
    if (!first) output << ',';
    first = false;
    output << detail::entry_text(entry, index);
  }
  if (first) output << "none";

  reset_autodll_io_initialization_dependencies();
  detail::active_vector = nullptr;
  return output.str();
}

}  // namespace autodll_io_init_test_support
