#pragma once

#include <caocao/native/autodll_locale_cleanup.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

struct AutoDllLocaleCleanupVector {
  std::string name;
  std::string operations;
  std::string expected;
};

namespace autodll_locale_cleanup_test_support {

inline std::vector<AutoDllLocaleCleanupVector> load_vectors(
    const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open locale cleanup vectors");
  std::vector<AutoDllLocaleCleanupVector> vectors;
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

namespace detail {

inline std::array<std::uint8_t, 0x400> buffer{};
inline std::string events;

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream text;
  text << std::hex << std::setfill('0') << std::setw(8) << value;
  return text.str();
}

inline void* pointer_at(std::uint32_t offset) {
  return offset == 0xFFFFFFFFU ? nullptr : buffer.data() + offset;
}

inline std::uint32_t offset_of(const void* pointer) {
  if (pointer == nullptr) return 0xFFFFFFFFU;
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer) -
      reinterpret_cast<std::uintptr_t>(buffer.data()));
}

inline void __cdecl record_free(void* memory) noexcept {
  events += "free:" + hex32(offset_of(memory)) + ';';
}

inline void store_pointer(std::uint32_t offset, std::uint32_t value) {
  const auto pointer = reinterpret_cast<std::uintptr_t>(pointer_at(value));
  std::memcpy(buffer.data() + offset, &pointer, sizeof(pointer));
}

inline void set_table(
    std::array<const void*, 3>& table, std::size_t index,
    std::uint32_t value) {
  if (index >= table.size()) throw std::runtime_error("bad numeric index");
  table[index] = pointer_at(value);
}

inline void set_table(
    std::array<const void*, 7>& table, std::size_t index,
    std::uint32_t value) {
  if (index >= table.size()) throw std::runtime_error("bad monetary index");
  table[index] = pointer_at(value);
}

inline void execute(const std::string& operation) {
  using namespace caocao::native;
  std::vector<std::string> parts;
  std::stringstream stream(operation);
  std::string part;
  while (std::getline(stream, part, ':')) parts.push_back(part);
  if (parts.empty()) return;
  auto& hooks = autodll_locale_cleanup_dependencies();
  if (parts[0] == "numeric") {
    release_autodll_locale_numeric_data(
        reinterpret_cast<const void* const*>(buffer.data()));
  } else if (parts[0] == "number_null") {
    release_autodll_locale_numeric_data(nullptr);
  } else if (parts[0] == "monetary") {
    release_autodll_locale_monetary_data(buffer.data());
  } else if (parts[0] == "monetary_null") {
    release_autodll_locale_monetary_data(nullptr);
  } else if (parts[0] == "time") {
    release_autodll_locale_time_data(buffer.data());
  } else if (parts[0] == "time_null") {
    release_autodll_locale_time_data(nullptr);
  } else if (parts[0] == "set" && parts[1] == "number") {
    store_pointer(parse_hex(parts[2]) * 4U, parse_hex(parts[3]));
  } else if (parts[0] == "set" && parts[1] == "monetary") {
    store_pointer(0x0CU + parse_hex(parts[2]) * 4U, parse_hex(parts[3]));
  } else if (parts[0] == "set" && parts[1] == "time") {
    store_pointer(parse_hex(parts[2]) * 4U, parse_hex(parts[3]));
  } else if (parts[0] == "set" && parts[1] == "default_number") {
    set_table(hooks.state->default_numeric, parse_hex(parts[2]),
              parse_hex(parts[3]));
  } else if (parts[0] == "set" && parts[1] == "static_number") {
    set_table(hooks.state->static_numeric, parse_hex(parts[2]),
              parse_hex(parts[3]));
  } else if (parts[0] == "set" && parts[1] == "default_monetary") {
    set_table(hooks.state->default_monetary, parse_hex(parts[2]),
              parse_hex(parts[3]));
  } else if (parts[0] == "set" && parts[1] == "static_monetary") {
    set_table(hooks.state->static_monetary, parse_hex(parts[2]),
              parse_hex(parts[3]));
  } else {
    throw std::runtime_error("unknown locale cleanup operation: " + operation);
  }
}

}  // namespace detail

inline std::string run(const AutoDllLocaleCleanupVector& vector) {
  using namespace caocao::native;
  detail::buffer.fill(0);
  detail::events.clear();
  reset_autodll_locale_cleanup_dependencies();
  auto& hooks = autodll_locale_cleanup_dependencies();
  hooks.free_memory = &detail::record_free;

  std::size_t start = 0;
  while (start < vector.operations.size()) {
    const auto end = vector.operations.find(';', start);
    detail::execute(vector.operations.substr(
        start, end == std::string::npos
                   ? std::string::npos : end - start));
    if (end == std::string::npos) break;
    start = end + 1;
  }
  reset_autodll_locale_cleanup_dependencies();
  return vector.name + " events=" + detail::events;
}

}  // namespace autodll_locale_cleanup_test_support
