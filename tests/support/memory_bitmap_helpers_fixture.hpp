#pragma once

#include <caocao/native/win32_image_wrappers.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace memory_bitmap_helpers_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t function = 0;
  std::uint32_t object_state = 0;
  std::uint32_t object_size = 0;
  std::uint32_t object_handle = 0;
  std::uint32_t object_pointer = 0;
  std::uint32_t object_tail = 0;
  std::uint32_t mode = 0;
  std::uint32_t dc_result = 0;
  std::uint32_t caps_result = 0;
  std::uint32_t compatible_result = 0;
  std::uint32_t lock_result = 0;
  std::uint32_t alloc_result = 0;
  std::uint32_t unlock_result = 0;
  std::uint32_t free_result = 0;
  std::uint32_t output_seed = 0;
};

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  if (!input) throw std::runtime_error("cannot open vectors: " + path);
  std::string line;
  std::getline(input, line);
  std::vector<Vector> vectors;
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    Vector vector;
    row >> vector.name >> std::hex >> vector.function >>
        vector.object_state >> vector.object_size >> vector.object_handle >>
        vector.object_pointer >> vector.object_tail >> vector.mode >>
        vector.dc_result >> vector.caps_result >>
        vector.compatible_result >> vector.lock_result >>
        vector.alloc_result >> vector.unlock_result >> vector.free_result >>
        vector.output_seed;
    if (!row) throw std::runtime_error("malformed vector: " + line);
    vectors.push_back(std::move(vector));
  }
  if (vectors.empty()) throw std::runtime_error("vector file is empty");
  return vectors;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline std::string hex_bytes(const std::uint8_t* data, std::size_t size) {
  std::ostringstream output;
  output << std::hex << std::setfill('0');
  for (std::size_t index = 0; index < size; ++index) {
    output << std::setw(2) << static_cast<unsigned>(data[index]);
  }
  return output.str();
}

namespace detail {

const Vector* active_vector = nullptr;
std::string events;

inline void write_word(void* address, std::uint32_t value) noexcept {
  std::memcpy(address, &value, sizeof(value));
}

inline std::uint32_t integer_pointer(const void* pointer) noexcept {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

inline void* __stdcall get_dc(void* window) noexcept {
  events += "gdc:" + hex8(integer_pointer(window)) + '/';
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(active_vector->dc_result));
}

inline void* __stdcall create_compatible_dc(void* source) noexcept {
  events += "cdc:" + hex8(integer_pointer(source)) + '/';
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(active_vector->compatible_result));
}

inline std::int32_t __stdcall set_stretch_mode(
    void* device_context, std::int32_t mode) noexcept {
  events += "ssbm:" + hex8(integer_pointer(device_context)) + ':' +
            hex8(static_cast<std::uint32_t>(mode)) + '/';
  return 1;
}

inline std::int32_t __stdcall release_dc(
    void* window, void* device_context) noexcept {
  events += "rdc:" + hex8(integer_pointer(window)) + ':' +
            hex8(integer_pointer(device_context)) + '/';
  return 1;
}

inline std::int32_t __stdcall get_caps(
    void* device_context, std::int32_t index) noexcept {
  events += "caps:" + hex8(integer_pointer(device_context)) + ':' +
            hex8(static_cast<std::uint32_t>(index)) + '/';
  return static_cast<std::int32_t>(active_vector->caps_result);
}

inline void* __stdcall global_alloc(
    std::uint32_t flags, std::uintptr_t size) noexcept {
  events += "ga:" + hex8(flags) + ':' +
            hex8(static_cast<std::uint32_t>(size)) + '/';
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(active_vector->alloc_result));
}

inline void* __stdcall global_lock(void* memory) noexcept {
  events += "gl:" + hex8(integer_pointer(memory)) + '/';
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(active_vector->lock_result));
}

inline std::int32_t __stdcall global_unlock(void* memory) noexcept {
  events += "gu:" + hex8(integer_pointer(memory)) + '/';
  return static_cast<std::int32_t>(active_vector->unlock_result);
}

inline void* __stdcall global_free(void* memory) noexcept {
  events += "gf:" + hex8(integer_pointer(memory)) + '/';
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(active_vector->free_result));
}

inline void install_callbacks() noexcept {
  set_get_device_context_entry(&get_dc);
  set_create_compatible_device_context_entry(&create_compatible_dc);
  set_set_stretch_blt_mode_entry(&set_stretch_mode);
  set_release_device_context_entry(&release_dc);
  set_get_device_caps_entry(&get_caps);
  set_global_alloc_entry(&global_alloc);
  set_global_lock_entry(&global_lock);
  set_global_unlock_entry(&global_unlock);
  set_global_free_entry(&global_free);
}

inline void fill_bytes(
    std::uint8_t* bytes, std::size_t size, std::uint32_t seed) noexcept {
  for (std::size_t offset = 0; offset < size; offset += sizeof(seed)) {
    const auto remaining = size - offset;
    std::memcpy(bytes + offset, &seed,
                remaining < sizeof(seed) ? remaining : sizeof(seed));
  }
}

inline void initialize_holder(
    std::array<std::uint8_t, 0x20>& holder, const Vector& vector) noexcept {
  fill_bytes(holder.data(), holder.size(), vector.output_seed);
  holder[0x10] = static_cast<std::uint8_t>(vector.object_state);
  write_word(holder.data() + 4, vector.object_size);
  write_word(holder.data() + 8, vector.object_handle);
  write_word(holder.data() + 0x0c, vector.object_pointer);
  write_word(holder.data() + 0x14, vector.object_tail);
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  detail::active_vector = &vector;
  detail::events.clear();
  detail::install_callbacks();

  std::uint32_t result = 0;
  std::string state;
  if (vector.function == 0x0047f33eU) {
    result = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
        create_compatible_device_context_47f33e()));
  } else if (vector.function == 0x0047f36eU) {
    std::array<std::uint8_t, 0x30> bitmap_info{};
    detail::fill_bytes(bitmap_info.data(), bitmap_info.size(),
                       vector.output_seed);
    result = initialize_bitmap_info_47f36e(bitmap_info.data());
    state = " bitmap=" + hex_bytes(bitmap_info.data(), bitmap_info.size());
  } else if (vector.function == 0x0047f975U) {
    std::array<std::uint8_t, 0x20> holder{};
    detail::initialize_holder(holder, vector);
    result = allocate_memory_holder_47f975(
        holder.data(), nullptr, vector.object_size,
        static_cast<std::uint8_t>(vector.mode));
    state = " holder=" + hex_bytes(holder.data(), holder.size());
  } else if (vector.function == 0x0047f9b6U) {
    std::array<std::uint8_t, 0x20> holder{};
    detail::initialize_holder(holder, vector);
    release_memory_holder_47f9b6(holder.data());
    state = " holder=" + hex_bytes(holder.data(), holder.size());
  } else {
    throw std::runtime_error("unsupported function: " + hex8(vector.function));
  }

  std::ostringstream text;
  text << "name=" << vector.name << " result=" << hex8(result) << state
       << " events=" << detail::events;
  return text.str();
}

}  // namespace memory_bitmap_helpers_test_support
