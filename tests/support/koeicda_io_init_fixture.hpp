#pragma once

#include <caocao/native/koeicda_io_init.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace koeicda_io_init_test_support {

constexpr std::uint32_t kBlockBytes = 0x480U;
constexpr std::uint32_t kInvalidHandle = 0xffffffffU;

struct Vector {
  std::string name;
  bool reserved_present;
  std::uint32_t reserved_count;
  std::vector<std::uint8_t> flags;
  std::vector<std::uint32_t> handles;
  std::array<std::uint32_t, 3> standard_handles;
  std::array<std::uint32_t, 3> standard_types;
  std::uint32_t allocation_failure_after;
  std::uint32_t critical_failure_at;
};

inline std::uint32_t word(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<std::uint32_t> words(const std::string& text) {
  std::vector<std::uint32_t> result;
  std::size_t begin = 0;
  while (begin <= text.size()) {
    const auto end = text.find(',', begin);
    const auto token = text.substr(
        begin, end == std::string::npos ? std::string::npos : end - begin);
    if (!token.empty()) result.push_back(word(token));
    if (end == std::string::npos) break;
    begin = end + 1U;
  }
  return result;
}

inline std::vector<std::uint8_t> bytes(const std::string& text) {
  std::vector<std::uint8_t> result;
  for (std::size_t index = 0; index + 1U < text.size(); index += 2U) {
    result.push_back(static_cast<std::uint8_t>(
        std::stoul(text.substr(index, 2U), nullptr, 16)));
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
    if (line.empty()) continue;
    std::array<std::string, 9> fields{};
    std::istringstream row(line);
    for (auto& field : fields) std::getline(row, field, '\t');
    const auto standard_handles = words(fields[5]);
    const auto standard_types = words(fields[6]);
    Vector vector{};
    vector.name = fields[0];
    vector.reserved_present = word(fields[1]) != 0U;
    vector.reserved_count = word(fields[2]);
    vector.flags = bytes(fields[3]);
    vector.handles = words(fields[4]);
    for (std::size_t index = 0; index < 3U; ++index) {
      vector.standard_handles[index] = standard_handles[index];
      vector.standard_types[index] = standard_types[index];
    }
    vector.allocation_failure_after = word(fields[7]);
    vector.critical_failure_at = word(fields[8]);
    result.push_back(std::move(vector));
  }
  return result;
}

inline std::string trace;
inline const Vector* active = nullptr;
inline std::uint32_t allocation_calls = 0U;
inline std::uint32_t critical_calls = 0U;
inline std::vector<std::unique_ptr<std::array<std::uint8_t, kBlockBytes>>>
    allocations;
inline std::vector<std::uint8_t> reserved_blob;

inline void* __cdecl allocate(std::uint32_t size) noexcept {
  ++allocation_calls;
  trace += "alloc:" + std::to_string(size) + ';';
  if (size != kBlockBytes ||
      (active->allocation_failure_after != 0U &&
       allocation_calls >= active->allocation_failure_after)) {
    return nullptr;
  }
  auto memory = std::make_unique<std::array<std::uint8_t, kBlockBytes>>();
  auto* pointer = memory.get();
  allocations.push_back(std::move(memory));
  return pointer;
}

inline int __cdecl initialize_critical_section(
    void*, std::uint32_t spin_count) noexcept {
  ++critical_calls;
  trace += "crit:" + std::to_string(critical_calls) + ':' +
           std::to_string(spin_count) + ';';
  return active->critical_failure_at == 0U ||
                 critical_calls != active->critical_failure_at
             ? 1
             : 0;
}

inline void __stdcall get_startup_information(void* information_pointer) noexcept {
  auto* information = static_cast<STARTUPINFOA*>(information_pointer);
  std::memset(information, 0, sizeof(*information));
  if (active->reserved_present) {
    information->cbReserved2 = static_cast<WORD>(reserved_blob.size());
    information->lpReserved2 = reserved_blob.data();
  }
  trace += "startup;";
}

inline std::uint32_t __stdcall get_file_type(
    std::uint32_t handle) noexcept {
  trace += "type:" + std::to_string(handle) + ';';
  for (std::size_t index = 0; index < active->handles.size(); ++index) {
    if (active->handles[index] == handle) return 1U;
  }
  for (std::size_t index = 0; index < 3U; ++index) {
    if (active->standard_handles[index] == handle) {
      return active->standard_types[index];
    }
  }
  return 0U;
}

inline std::uint32_t __stdcall get_standard_handle(
    std::uint32_t selector) noexcept {
  trace += "std:" + std::to_string(selector) + ';';
  if (selector == 0xfffffff6U) return active->standard_handles[0];
  if (selector == 0xfffffff5U) return active->standard_handles[1];
  if (selector == 0xfffffff4U) return active->standard_handles[2];
  return kInvalidHandle;
}

inline std::int32_t __stdcall set_handle_count(
    std::uint32_t count) noexcept {
  trace += "set-count:" + std::to_string(count) + ';';
  return 0;
}

inline std::string record_text(
    const caocao::native::KoeicdaIoStreamRecord& record) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << record.handle << ':' << std::setw(2)
         << static_cast<unsigned>(record.flags) << ':' << std::setw(2)
         << static_cast<unsigned>(record.initial_mode) << ':'
         << std::dec << record.marker;
  return output.str();
}

inline std::string run(const Vector& vector) {
  active = &vector;
  allocation_calls = 0U;
  critical_calls = 0U;
  trace.clear();
  allocations.clear();
  reserved_blob.clear();
  if (vector.reserved_present) {
    const auto count = vector.reserved_count;
    reserved_blob.resize(4U + count + count * 4U, 0U);
    std::memcpy(reserved_blob.data(), &count, sizeof(count));
    if (!vector.flags.empty()) {
      std::memcpy(reserved_blob.data() + 4U, vector.flags.data(),
                  vector.flags.size());
    }
    for (std::uint32_t index = 0; index < count; ++index) {
      const auto handle = index < vector.handles.size()
          ? vector.handles[index]
          : kInvalidHandle;
      std::memcpy(reserved_blob.data() + 4U + count + index * 4U,
                  &handle, sizeof(handle));
    }
  }

  auto& hooks = caocao::native::koeicda_io_init_dependencies();
  caocao::native::reset_koeicda_io_init_dependencies();
  std::uint32_t capacity = 0U;
  std::array<void*, caocao::native::kKoeicdaIoHandleChunkCount> blocks{};
  hooks.allocate = &allocate;
  hooks.initialize_critical_section = &initialize_critical_section;
  hooks.get_startup_information = &get_startup_information;
  hooks.get_file_type = &get_file_type;
  hooks.get_standard_handle = &get_standard_handle;
  hooks.set_handle_count = &set_handle_count;
  hooks.capacity = &capacity;
  hooks.blocks = &blocks;
  const int result = caocao::native::initialize_io_streams();

  std::ostringstream output;
  output << "name=" << vector.name << " trace=" << trace
         << " result=" << result << " capacity=" << capacity << " entries=";
  bool first = true;
  auto append = [&](std::uint32_t index) {
    if (!first) output << ',';
    first = false;
    output << index << '=' <<
        record_text(*caocao::native::koeicda_io_stream(index));
  };
  if (capacity <= 40U) {
    for (std::uint32_t index = 0; index < capacity; ++index) append(index);
  } else {
    for (std::uint32_t index = 0; index < 35U; ++index) append(index);
    for (std::uint32_t index = capacity - 4U; index < capacity; ++index) {
      append(index);
    }
  }

  caocao::native::reset_koeicda_io_init_dependencies();
  active = nullptr;
  return output.str();
}

}  // namespace koeicda_io_init_test_support



