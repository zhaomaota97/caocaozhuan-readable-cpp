#pragma once

#include <caocao/native/startup_allocation_layout.hpp>
#include <caocao/native/startup_allocation_registration.hpp>
#include <caocao/native/startup_object_initialization.hpp>
#include <caocao/native/scene_record_sort.hpp>
#include <caocao/native/scene_record_collisions.hpp>
#include <caocao/native/scene_record_addition.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iterator>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

namespace startup_object_initialization_test_support {

constexpr std::size_t kBufferSize = 0xfe0;
constexpr std::size_t kArgumentSize = 0x40000;

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::string seed;
  std::string argument;
  std::string parameter;
};

using Buffer = std::array<std::uint8_t, kBufferSize>;
using Argument = std::array<std::uint8_t, kArgumentSize>;

inline std::string allocation_callback_trace;
inline std::uint32_t allocation_retry_result = 0;
inline std::uint32_t allocation_result = 0;
inline std::vector<std::uint32_t> allocation_results;
inline std::size_t allocation_call_index = 0;

inline std::uint32_t __cdecl fixture_swap_retry(
    std::uint32_t value) noexcept {
  allocation_callback_trace += "swap-" + std::to_string(value) + ';';
  return allocation_retry_result;
}

inline std::uint32_t __cdecl fixture_allocate(std::uint32_t size) noexcept {
  allocation_callback_trace += "allocate-" + std::to_string(size) + ';';
  if (allocation_results.empty()) return allocation_result;
  const auto index = allocation_call_index < allocation_results.size()
      ? allocation_call_index : allocation_results.size() - 1U;
  ++allocation_call_index;
  return allocation_results[index];
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto first = line.find('\t');
    const auto second = line.find('\t', first + 1);
    const auto third = line.find('\t', second + 1);
    const auto fourth = third == std::string::npos
        ? std::string::npos : line.find('\t', third + 1);
    vectors.push_back({line.substr(0, first), parse_hex(
        line.substr(first + 1, second - first - 1)),
        line.substr(second + 1, third == std::string::npos
            ? std::string::npos : third - second - 1),
        third == std::string::npos ? std::string{} : line.substr(
            third + 1, fourth == std::string::npos
                ? std::string::npos : fourth - third - 1),
        fourth == std::string::npos ? std::string{} : line.substr(fourth + 1)});
  }
  return vectors;
}

inline void seed_buffer(Buffer& buffer, const std::string& seed) {
  if (seed == "pattern") {
    for (std::size_t index = 0; index < buffer.size(); ++index) {
      buffer[index] = static_cast<std::uint8_t>(index * 37U + 11U);
    }
    return;
  }
  buffer.fill(static_cast<std::uint8_t>(parse_hex(seed)));
}

inline void apply_buffer_patch(Buffer& buffer, const std::string& patch) {
  std::size_t start = 0;
  while (start < patch.size()) {
    const auto end = patch.find(';', start);
    const auto token = patch.substr(
        start, end == std::string::npos ? std::string::npos : end - start);
    const auto first = token.find(':');
    const auto second = token.find(':', first + 1);
    if (first != std::string::npos && second != std::string::npos) {
      const auto offset = parse_hex(token.substr(0, first));
      const auto length = parse_hex(
          token.substr(first + 1, second - first - 1));
      const auto value = token.substr(second + 1);
      for (std::uint32_t index = 0; index < length; ++index) {
        buffer[offset + index] = static_cast<std::uint8_t>(parse_hex(
            value.substr(index * 2U, 2U)));
      }
    }
    if (end == std::string::npos) break;
    start = end + 1;
  }
}

inline std::vector<std::string> split_fields(
    const std::string& text, char separator) {
  std::vector<std::string> fields;
  std::size_t start = 0;
  while (start <= text.size()) {
    const auto end = text.find(separator, start);
    fields.push_back(text.substr(
        start, end == std::string::npos ? std::string::npos : end - start));
    if (end == std::string::npos) break;
    start = end + 1;
  }
  return fields;
}

inline std::vector<std::uint32_t> parse_u32_list(const std::string& text) {
  std::vector<std::uint32_t> values;
  if (text.empty()) return values;
  for (const auto& field : split_fields(text, ',')) {
    values.push_back(parse_hex(field));
  }
  return values;
}

inline std::uint32_t load_u32(const Buffer& buffer, std::size_t offset) {
  std::uint32_t value = 0;
  std::memcpy(&value, buffer.data() + offset, sizeof(value));
  return value;
}

inline void store_u32(Buffer& buffer, std::size_t offset,
                      std::uint32_t value) {
  std::memcpy(buffer.data() + offset, &value, sizeof(value));
}

inline void seed_argument(Argument& argument, const std::string& descriptor) {
  for (std::size_t index = 0; index < argument.size(); ++index) {
    argument[index] = static_cast<std::uint8_t>(index * 53U + 7U);
  }
  for (std::size_t index = 0; index < descriptor.size() / 2U; ++index) {
    argument[index] = static_cast<std::uint8_t>(parse_hex(
        descriptor.substr(index * 2U, 2U)));
  }
}

inline void normalize_pointer_slots(Buffer& buffer, std::uint32_t base) {
  std::array<bool, kBufferSize / 4U> written{};
  constexpr std::size_t tables[] = {0x014U, 0x0b4U, 0x154U, 0x1f4U};
  for (std::size_t table = 0; table < std::size(tables); ++table) {
    for (std::uint8_t index = 0; index < buffer[table]; ++index) {
      written[(tables[table] / 4U) + index] = true;
    }
  }
  for (std::size_t index = 0; index < written.size(); ++index) {
    if (written[index]) {
      store_u32(buffer, index * 4U, load_u32(buffer, index * 4U) - base);
    }
  }
}

inline std::string encode(const Buffer& buffer) {
  static constexpr char kHex[] = "0123456789abcdef";
  std::string text;
  text.resize(buffer.size() * 2U);
  for (std::size_t index = 0; index < buffer.size(); ++index) {
    text[index * 2U] = kHex[buffer[index] >> 4U];
    text[index * 2U + 1U] = kHex[buffer[index] & 0x0fU];
  }
  return text;
}

inline std::string run(const Vector& vector, Buffer& buffer) {
  seed_buffer(buffer, vector.seed);
  if (!vector.argument.empty() && vector.operation != 0x00401000U &&
      vector.operation != 0x00401386U) {
    apply_buffer_patch(buffer, vector.argument);
  }
  auto argument = std::make_unique<Argument>();
  if (vector.operation == 0x00401000U) {
    seed_argument(*argument, vector.argument);
  }
  std::string trace_suffix;
  void* result = nullptr;
  std::uint32_t numeric_result = 0;
  bool has_numeric_result = false;
  switch (vector.operation) {
    case 0x004033B0U:
      result = caocao::native::initialize_scene_storage_4033b0(buffer.data());
      break;
    case 0x00401265U:
      result = caocao::native::initialize_large_scene_401265(buffer.data());
      break;
    case 0x00403510U:
      result = caocao::native::initialize_registry_state_403510(buffer.data());
      break;
    case 0x00401000U:
      numeric_result = caocao::native::initialize_allocation_layout_401000(
          buffer.data(), argument->data());
      has_numeric_result = true;
      if (numeric_result != 0U) {
        const auto allocation_base = static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(argument->data()));
        normalize_pointer_slots(buffer, allocation_base);
        const auto relative_result = numeric_result - allocation_base;
        if (relative_result < argument->size()) numeric_result = relative_result;
      }
      break;
    case 0x00401386U: {
      const auto first = vector.argument.find(':');
      const auto second = vector.argument.find(':', first + 1);
      allocation_callback_trace.clear();
      allocation_results.clear();
      allocation_call_index = 0;
      allocation_retry_result = parse_hex(
          vector.argument.substr(first + 1, second - first - 1));
      allocation_result = parse_hex(vector.argument.substr(second + 1));
      const auto size = parse_hex(vector.argument.substr(0, first));
      const caocao::native::StartupAllocationRegistrationDependencies deps{
          &fixture_swap_retry, &fixture_allocate};
      numeric_result = caocao::native::register_scene_allocation_401386(
          buffer.data(), size, deps);
      has_numeric_result = true;
      trace_suffix = " trace=" + allocation_callback_trace;
      break;
    }
    case 0x004017AFU:
      caocao::native::sort_scene_records_4017af(buffer.data(), nullptr);
      numeric_result = 0U;
      has_numeric_result = true;
      break;
    case 0x004018BDU:
      caocao::native::mark_scene_record_collisions_4018bd(
          buffer.data(), nullptr);
      numeric_result = 0U;
      has_numeric_result = true;
      break;
    case 0x004019A4U: {
      const auto fields = split_fields(vector.parameter, ':');
      allocation_callback_trace.clear();
      allocation_call_index = 0;
      allocation_retry_result = parse_hex(fields[1]);
      allocation_results = parse_u32_list(fields[2]);
      const caocao::native::StartupAllocationRegistrationDependencies deps{
          &fixture_swap_retry, &fixture_allocate};
      numeric_result = caocao::native::add_scene_records_4019a4(
          buffer.data(), static_cast<std::uint8_t>(parse_hex(fields[0])),
          reinterpret_cast<const std::int32_t*>(buffer.data() + 0xe00), deps);
      has_numeric_result = true;
      trace_suffix = " trace=" + allocation_callback_trace;
      break;
    }
    default:
      return {};
  }
  std::ostringstream output;
  output << "name=" << vector.name << " result=" << std::hex
         << std::nouppercase << std::setfill('0') << std::setw(8)
         << (has_numeric_result ? numeric_result : result == buffer.data() ?
             0U : static_cast<std::uint32_t>(
                 reinterpret_cast<std::uint8_t*>(result) - buffer.data()))
         << " buffer=" << encode(buffer) << trace_suffix;
  return output.str();
}

}  // namespace startup_object_initialization_test_support
