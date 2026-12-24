#pragma once

#include <caocao/native/autodll_code_page.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

struct AutoDllCodePageVector {
  std::string name;
  std::string operations;
  std::string expected;
};

namespace autodll_code_page_test_support {
namespace detail {

inline caocao::native::AutoDllCodePageState state{};
inline std::array<std::uint8_t, 0x1800> pool{};
inline std::size_t pool_offset = 0;
inline int copy_info_result = 0;
inline caocao::native::KoeicdaCodePageInfo copy_info{};
inline int call_result = -1;
inline std::uint32_t oem_code_page = 0;
inline std::uint32_t ansi_code_page = 0;
inline std::vector<std::uint32_t> allocation_results;
inline std::size_t allocation_index = 0;
inline std::string events;

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<std::string> split(
    const std::string& text, char delimiter) {
  std::vector<std::string> result;
  std::stringstream stream(text);
  std::string field;
  while (std::getline(stream, field, delimiter)) result.push_back(field);
  return result;
}

inline void event(const std::string& text) {
  if (!events.empty()) events.push_back(';');
  events += text;
}

inline int __stdcall get_code_page_info(
    std::uint32_t code_page,
    caocao::native::KoeicdaCodePageInfo* information) noexcept {
  event("cp:" + std::to_string(code_page) + ':' +
        std::to_string(copy_info_result));
  *information = copy_info;
  return copy_info_result;
}

inline int __cdecl get_string_type(
    std::uint32_t information_type, const char*, int source_length,
    std::uint16_t* character_types, std::uint32_t code_page,
    std::uint32_t locale, int) noexcept {
  event("type:" + std::to_string(information_type) + ':' +
        std::to_string(source_length) + ':' + std::to_string(code_page) +
        ':' + std::to_string(locale));
  for (int index = 0; index < source_length; ++index) {
    if (((index * 3 + 1) & 3) == 0) {
      character_types[index] = 1;
    } else if (((index * 5 + 2) & 7) == 0) {
      character_types[index] = 2;
    } else {
      character_types[index] = 0;
    }
  }
  return 1;
}

inline int __cdecl map_string(
    std::uint32_t locale, std::uint32_t flags, const char*, int source_length,
    char* destination, int destination_length, std::uint32_t code_page,
    int) noexcept {
  event("map:" + std::to_string(locale) + ':' + std::to_string(flags) + ':' +
        std::to_string(source_length) + ':' +
        std::to_string(destination_length) + ':' +
        std::to_string(code_page));
  for (int index = 0;
       index < source_length && index < destination_length; ++index) {
    destination[index] = static_cast<char>(
        flags == 0x100U ? index ^ 0x5A : index + 0x33);
  }
  return 1;
}

inline std::uint32_t __stdcall get_oem_code_page() noexcept {
  event("oem");
  return oem_code_page;
}

inline std::uint32_t __stdcall get_ansi_code_page() noexcept {
  event("ansi");
  return ansi_code_page;
}

inline void* __cdecl allocate_memory(std::uint32_t size) noexcept {
  const auto result = allocation_index < allocation_results.size()
                          ? allocation_results[allocation_index++] : 1U;
  event("alloc:" + std::to_string(size) + ':' + std::to_string(result));
  if (result == 0U) return nullptr;
  void* const allocation = pool.data() + pool_offset;
  pool_offset += (size + 0xFU) & ~std::size_t{0xFU};
  return allocation;
}

inline void __cdecl free_memory(void* memory) noexcept {
  const auto offset = memory == nullptr
                          ? 0xFFFFFFFFU
                          : static_cast<std::uint32_t>(
                                static_cast<std::uint8_t*>(memory) -
                                pool.data());
  event("free:" + std::to_string(offset));
}

inline void __cdecl lock(std::uint32_t index) noexcept {
  event("lock:" + std::to_string(index));
}

inline void __cdecl unlock(std::uint32_t index) noexcept {
  event("unlock:" + std::to_string(index));
}

inline std::uint64_t fnv1a(std::uint64_t digest,
                           const void* data, std::size_t size) noexcept {
  const auto* bytes = static_cast<const std::uint8_t*>(data);
  for (std::size_t index = 0; index < size; ++index) {
    digest ^= bytes[index];
    digest *= 1099511628211ULL;
  }
  return digest;
}

template <typename T>
std::uint64_t hash_value(std::uint64_t digest, T value) noexcept {
  return fnv1a(digest, &value, sizeof(value));
}

inline std::string state_digest() {
  std::uint64_t digest = 14695981039346656037ULL;
  digest = fnv1a(digest, state.classification.data(),
                 state.classification.size());
  digest = fnv1a(digest, state.metadata.data(), state.metadata.size());
  digest = fnv1a(digest, state.upper_lower_map.data(),
                 state.upper_lower_map.size());
  digest = hash_value(digest, state.locale);
  digest = hash_value(digest, state.code_page);
  digest = hash_value(digest, state.multibyte);
  digest = hash_value(digest, state.automatic_code_page);
  digest = hash_value(digest, state.cache.process_code_page);
  const std::uint32_t cache_offset = state.cache.block == nullptr
      ? 0xFFFFFFFFU
      : static_cast<std::uint32_t>(state.cache.block - pool.data());
  digest = hash_value(digest, cache_offset);
  if (state.cache.block != nullptr) {
    digest = fnv1a(digest, state.cache.block, 0x220U);
  }
  std::ostringstream result;
  result << std::hex << std::setfill('0') << std::setw(16) << digest;
  return result.str();
}

inline void reset_state(const std::string& operations) {
  state = {};
  pool.fill(0);
  pool_offset = 0;
  copy_info_result = 0;
  copy_info = {};
  call_result = -1;
  oem_code_page = 0;
  ansi_code_page = 0;
  allocation_results = {1U};
  allocation_index = 0;
  events.clear();

  const auto parts = split(operations, ':');
  const auto fill = parts.size() > 1
      ? static_cast<std::uint8_t>(parse_hex(parts[1])) : 0xA5U;
  state.classification.fill(fill);
  state.metadata.fill(fill);
  state.upper_lower_map.fill(fill);
  state.locale = parts.size() > 2 ? parse_hex(parts[2]) : 0;
  state.code_page = parts.size() > 3 ? parse_hex(parts[3]) : 0;
  state.multibyte = parts.size() > 4 ? parse_hex(parts[4]) : 0;
  state.automatic_code_page = parts.size() > 5 ? parse_hex(parts[5]) : 0;
  state.cache.process_code_page = parts.size() > 6 ? parse_hex(parts[6]) : 0;
  if (parts.size() > 7 && parse_hex(parts[7]) != 0) {
    state.cache.block = pool.data();
    std::memset(state.cache.block, 0, 0x220);
    pool_offset = 0x220;
  }
}

inline void execute(const std::string& operation) {
  const auto parts = split(operation, ':');
  if (parts[0] == "seed") {
    return;
  } else if (parts[0] == "cpinfo") {
    copy_info_result = static_cast<int>(parse_hex(parts[1]));
    copy_info.maximum_character_size = parse_hex(parts[2]);
    if (parts.size() > 3 && !parts[3].empty()) {
      for (std::size_t index = 0;
           index * 2 + 1 < parts[3].size() &&
           index < copy_info.lead_byte.size(); ++index) {
        copy_info.lead_byte[index] = static_cast<std::uint8_t>(
            parse_hex(parts[3].substr(index * 2, 2)));
      }
    }
  } else if (parts[0] == "oem") {
    oem_code_page = parse_hex(parts[1]);
  } else if (parts[0] == "ansi") {
    ansi_code_page = parse_hex(parts[1]);
  } else if (parts[0] == "alloc") {
    allocation_results.clear();
    for (const auto& value : split(parts[1], ',')) {
      allocation_results.push_back(parse_hex(value));
    }
  } else if (parts[0] == "sbcs") {
    caocao::native::set_autodll_sbcs_upper_lower();
  } else if (parts[0] == "install") {
    call_result = caocao::native::install_autodll_multibyte_code_page(
        parse_hex(parts[1]));
  } else if (parts[0] == "set") {
    call_result = caocao::native::set_autodll_multibyte_code_page(
        static_cast<int>(parse_hex(parts[1])));
  } else {
    throw std::runtime_error("unknown AutoDLL code-page operation");
  }
}

}  // namespace detail

inline std::vector<AutoDllCodePageVector> load_vectors(
    const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open code-page vectors");
  std::vector<AutoDllCodePageVector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 3> fields;
    std::istringstream row(line);
    for (auto& field : fields) std::getline(row, field, '\t');
    vectors.push_back({fields[0], fields[1], fields[2]});
  }
  return vectors;
}

inline std::string run(const AutoDllCodePageVector& vector) {
  const auto operations = detail::split(vector.operations, ';');
  detail::reset_state(operations.empty() ? std::string{} : operations.front());
  auto& dependencies = caocao::native::autodll_code_page_dependencies();
  dependencies.state = &detail::state;
  dependencies.get_code_page_info = &detail::get_code_page_info;
  dependencies.get_string_type = &detail::get_string_type;
  dependencies.map_string = &detail::map_string;
  dependencies.get_oem_code_page = &detail::get_oem_code_page;
  dependencies.get_ansi_code_page = &detail::get_ansi_code_page;
  dependencies.allocate_memory = &detail::allocate_memory;
  dependencies.free_memory = &detail::free_memory;
  dependencies.acquire_lock = &detail::lock;
  dependencies.release_lock = &detail::unlock;

  for (const auto& operation : operations) {
    if (!operation.empty()) detail::execute(operation);
  }

  std::ostringstream output;
  output << vector.name << ' ' << std::hex << std::setfill('0')
         << std::setw(8) << static_cast<std::uint32_t>(detail::call_result)
         << ' ' << detail::state_digest() << " events="
         << detail::events;
  return output.str();
}

}  // namespace autodll_code_page_test_support
