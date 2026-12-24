#pragma once

#include <caocao/native/startup_io_handles.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace startup_io_handles_test_support {

struct Vector {
  std::string name;
  bool reserved_present = false;
  std::int32_t reserved_count = 0;
  std::vector<std::uint8_t> flags;
  std::vector<std::uint32_t> handles;
  std::array<std::uint32_t, 3> standard_handles{};
  std::array<std::uint32_t, 3> standard_types{};
  std::uint32_t allocation_failure_after = 0U;
  std::string expected_trace;
};

inline std::uint32_t parse_word(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<std::uint8_t> parse_bytes(const std::string& text) {
  std::vector<std::uint8_t> result;
  for (std::size_t index = 0; index + 1U < text.size(); index += 2U) {
    result.push_back(static_cast<std::uint8_t>(
        std::stoul(text.substr(index, 2), nullptr, 16)));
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

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty() || line[0] == '#') continue;
    std::array<std::string, 9> fields{};
    std::istringstream row(line);
    for (auto& field : fields) std::getline(row, field, '\t');
    const auto standard_handles = parse_words(fields[5]);
    const auto standard_types = parse_words(fields[6]);
    Vector vector{};
    vector.name = fields[0];
    vector.reserved_present = parse_word(fields[1]) != 0U;
    vector.reserved_count = static_cast<std::int32_t>(parse_word(fields[2]));
    vector.flags = parse_bytes(fields[3]);
    vector.handles = parse_words(fields[4]);
    for (std::size_t index = 0; index < 3U; ++index) {
      vector.standard_handles[index] = standard_handles[index];
      vector.standard_types[index] = standard_types[index];
    }
    vector.allocation_failure_after = parse_word(fields[7]);
    vector.expected_trace = fields[8];
    result.push_back(std::move(vector));
  }
  return result;
}

inline std::string trace;
inline const Vector* active_vector = nullptr;
inline std::uint32_t allocation_calls = 0U;
inline std::vector<std::uint8_t> reserved_blob;

inline std::uint32_t __cdecl allocate(std::uint32_t size) noexcept {
  ++allocation_calls;
  trace += "alloc:" + std::to_string(size) + ';';
  if (active_vector->allocation_failure_after != 0U &&
      allocation_calls >= active_vector->allocation_failure_after) {
    return 0U;
  }
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      std::calloc(1, size)));
}

inline void __cdecl terminate(std::uint32_t message) noexcept {
  trace += "exit:" + std::to_string(message) + ';';
}

inline void __stdcall get_startup_information(void* information_pointer) noexcept {
  auto* information = static_cast<STARTUPINFOA*>(information_pointer);
  if (active_vector->reserved_present) {
    information->cbReserved2 = static_cast<WORD>(reserved_blob.size());
    information->lpReserved2 = reserved_blob.data();
  }
  trace += "startup;";
}

inline std::uint32_t __stdcall get_file_type(std::uint32_t handle) noexcept {
  trace += "type:" + std::to_string(handle) + ';';
  for (std::size_t index = 0; index < active_vector->handles.size(); ++index) {
    if (active_vector->handles[index] == handle) {
      return 1U;
    }
  }
  for (std::size_t index = 0; index < 3U; ++index) {
    if (active_vector->standard_handles[index] == handle) {
      return active_vector->standard_types[index];
    }
  }
  return 0U;
}

inline std::uint32_t __stdcall get_standard_handle(
    std::uint32_t selector) noexcept {
  trace += "std:" + std::to_string(selector) + ';';
  switch (selector) {
    case 0xfffffff6U: return active_vector->standard_handles[0];
    case 0xfffffff5U: return active_vector->standard_handles[1];
    default: return active_vector->standard_handles[2];
  }
}

inline std::int32_t __stdcall set_handle_count(std::uint32_t count) noexcept {
  trace += "set-count:" + std::to_string(count) + ';';
  return 0;
}

inline std::string handle_trace(const caocao::native::StartupIoHandle& entry) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << entry.handle << ':' << std::setw(2)
         << static_cast<unsigned>(entry.flags) << ':' << std::setw(2)
         << static_cast<unsigned>(entry.initial_mode);
  return output.str();
}

inline std::string run(const Vector& vector) {
  active_vector = &vector;
  allocation_calls = 0U;
  trace.clear();
  reserved_blob.clear();
  if (vector.reserved_present) {
    const auto count = static_cast<std::uint32_t>(vector.reserved_count);
    reserved_blob.resize(4U + vector.flags.size() + vector.handles.size() * 4U);
    std::memcpy(reserved_blob.data(), &vector.reserved_count, 4U);
    if (!vector.flags.empty()) {
      std::memcpy(reserved_blob.data() + 4U, vector.flags.data(),
                  vector.flags.size());
    }
    for (std::size_t index = 0; index < vector.handles.size(); ++index) {
      std::memcpy(reserved_blob.data() + 4U + count + index * 4U,
                  &vector.handles[index], 4U);
    }
  }

  auto& hooks = caocao::native::startup_io_handle_dependencies();
  caocao::native::reset_startup_io_handle_dependencies();
  std::uint32_t capacity = 0U;
  std::array<std::uint32_t, caocao::native::kStartupHandleChunkCount> chunks{};
  hooks.get_startup_information = &get_startup_information;
  hooks.get_file_type = &get_file_type;
  hooks.get_standard_handle = &get_standard_handle;
  hooks.set_handle_count = &set_handle_count;
  hooks.allocate = &allocate;
  hooks.terminate = &terminate;
  hooks.capacity = &capacity;
  hooks.chunks = &chunks;
  caocao::native::initialize_startup_io_handles();

  std::ostringstream output;
  output << "name=" << vector.name << " trace=" << trace << " capacity="
         << capacity << " entries=";
  for (std::uint32_t index = 0; index < capacity; ++index) {
    if (index != 0U) output << ',';
    output << handle_trace(*caocao::native::startup_io_handle(index));
  }

  for (std::uint32_t index = 0;
       index < (capacity + 31U) / 32U; ++index) {
    std::free(reinterpret_cast<void*>(static_cast<std::uintptr_t>(chunks[index])));
  }
  caocao::native::reset_startup_io_handle_dependencies();
  active_vector = nullptr;
  return output.str();
}

}  // namespace startup_io_handles_test_support
