#pragma once

#include <caocao/native/autodll_crt_startup.hpp>
#include <caocao/native/autodll_locks.hpp>
#include <caocao/native/autodll_record_arena.hpp>
#include <caocao/native/autodll_runtime_queries.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

struct AutoDllRuntimeQueryVector {
  std::string name;
  std::string operations;
  std::string expected;
};

namespace autodll_runtime_queries_test_support {

inline std::vector<AutoDllRuntimeQueryVector> load_vectors(
    const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open AutoDLL query vectors");
  std::vector<AutoDllRuntimeQueryVector> vectors;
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

inline std::array<std::uint8_t, 0x60> object_buffer{};
inline std::array<std::uint8_t, 0x100> record_buffer{};
inline std::string events;
inline std::uint32_t exception_status = 0;
inline std::uint32_t record_offset = 0xFFFFFFFFU;

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream text;
  text << std::hex << std::setfill('0') << std::setw(8) << value;
  return text.str();
}

inline std::uint32_t read_word(const void* data,
                               std::size_t offset) {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(data) + offset,
              sizeof(value));
  return value;
}

inline void write_word(void* data, std::size_t offset,
                       std::uint32_t value) {
  std::memcpy(static_cast<std::uint8_t*>(data) + offset, &value,
              sizeof(value));
}

inline std::uint32_t hash_bytes(const void* data,
                                std::size_t size) {
  const auto* bytes = static_cast<const std::uint8_t*>(data);
  std::uint32_t hash = 2166136261U;
  for (std::size_t index = 0; index < size; ++index) {
    hash = (hash ^ bytes[index]) * 16777619U;
  }
  return hash;
}

inline std::uint32_t normalized_vtable() {
  const auto value = read_word(object_buffer.data(), 0x54);
  return value == 0x100090A0U ? 0x000090A0U : value;
}

inline std::uint32_t normalized_object_hash() {
  auto bytes = object_buffer;
  write_word(bytes.data(), 0x54, normalized_vtable());
  return hash_bytes(bytes.data(), bytes.size());
}

inline std::uint32_t __cdecl query_exception_status(
    std::uint32_t exception_code) {
  events += "status-" + hex32(exception_code) + ';';
  return exception_status;
}

inline void __stdcall record_enter_lock(void* section) noexcept {
  const auto offset = section == nullptr
                          ? 0xFFFFFFFFU
                          : static_cast<std::uint32_t>(
                                reinterpret_cast<std::uintptr_t>(section) -
                                reinterpret_cast<std::uintptr_t>(
                                    record_buffer.data()));
  events += "acquire-" + hex32(offset) + ';';
}

inline void __stdcall record_leave_lock(void* section) noexcept {
  const auto offset = section == nullptr
                          ? 0xFFFFFFFFU
                          : static_cast<std::uint32_t>(
                                reinterpret_cast<std::uintptr_t>(section) -
                                reinterpret_cast<std::uintptr_t>(
                                    record_buffer.data()));
  events += "leave-" + hex32(offset) + ';';
}

inline void __cdecl report_cookie_failure() {
  events += "cookie-failure;";
}

inline std::vector<std::string> fields(const std::string& operation) {
  std::vector<std::string> result;
  std::stringstream stream(operation);
  std::string field;
  while (std::getline(stream, field, ':')) result.push_back(field);
  return result;
}

inline std::uint32_t offset_of_record(const void* record) {
  if (record == nullptr) return 0xFFFFFFFFU;
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record) -
      reinterpret_cast<std::uintptr_t>(record_buffer.data()));
}

inline void execute(const std::string& operation, std::uint32_t& result) {
  using namespace caocao::native;
  const auto parts = fields(operation);
  result = 0xFFFFFFFFU;
  auto& state = *autodll_runtime_query_dependencies().state;
  if (parts[0] == "initializeObject") {
    initialize_autodll_object(object_buffer.data());
  } else if (parts[0] == "setMode") {
    autodll_platform_type_fallback() = parse_hex(parts[1]);
    autodll_runtime_version_fallback() = parse_hex(parts[2]);
  } else if (parts[0] == "selectMode") {
    result = select_autodll_startup_mode();
  } else if (parts[0] == "prepareRecords") {
    record_offset = parse_hex(parts[1]);
    autodll_record_region_count_fallback() = parse_hex(parts[2]);
    autodll_record_allocation_fallback() =
        record_buffer.data() + record_offset;
  } else if (parts[0] == "setRecord") {
    const auto index = static_cast<std::size_t>(parse_hex(parts[1]));
    write_word(record_buffer.data() + record_offset + index * 0x14U,
               0x0C, parse_hex(parts[2]));
  } else if (parts[0] == "findRecord") {
    record_offset = offset_of_record(
        find_autodll_containing_record(parse_hex(parts[1])));
  } else if (parts[0] == "setExpectedCookie") {
    state.expected_cookie = parse_hex(parts[1]);
  } else if (parts[0] == "verifyCookie") {
    const auto cookie = reinterpret_cast<const void*>(
        static_cast<std::uintptr_t>(parse_hex(parts[1])));
    verify_autodll_security_cookie(cookie);
  } else if (parts[0] == "setExceptionStatus") {
    exception_status = parse_hex(parts[1]);
  } else if (parts[0] == "convertExceptionStatus") {
    result = convert_autodll_exception_status(parse_hex(parts[1]));
  } else if (parts[0] == "protectedExceptionStatus") {
    result = query_autodll_exception_status_under_lock(parse_hex(parts[1]));
  } else {
    throw std::runtime_error("unknown AutoDLL query operation");
  }
}

}  // namespace detail

inline std::string run(const AutoDllRuntimeQueryVector& vector) {
  using namespace caocao::native;
  detail::object_buffer.fill(0x5A);
  detail::record_buffer.fill(0x5A);
  detail::events.clear();
  detail::exception_status = 0;
  detail::record_offset = 0xFFFFFFFFU;
  autodll_platform_type_fallback() = 0U;
  autodll_runtime_version_fallback() = 0U;
  reset_autodll_record_arena_dependencies();
  reset_autodll_lock_dependencies();
  reset_autodll_runtime_query_dependencies();
  auto& lock_dependencies = autodll_lock_dependencies();
  lock_dependencies.enter_critical_section = &detail::record_enter_lock;
  lock_dependencies.leave_critical_section = &detail::record_leave_lock;
  lock_dependencies.state->entries[8].section = detail::record_buffer.data() + 8;
  auto& dependencies = autodll_runtime_query_dependencies();
  dependencies.query_exception_status = &detail::query_exception_status;
  dependencies.report_cookie_failure = &detail::report_cookie_failure;
  dependencies.object_vtable = 0x100090A0U;

  std::uint32_t result = 0xFFFFFFFFU;
  std::size_t start = 0;
  while (start < vector.operations.size()) {
    const auto end = vector.operations.find(';', start);
    detail::execute(vector.operations.substr(
        start, end == std::string::npos ? std::string::npos : end - start),
        result);
    if (end == std::string::npos) break;
    start = end + 1;
  }

  const auto& state = *dependencies.state;
  std::ostringstream output;
  output << vector.name << ' ' << detail::hex32(result)
         << " events=" << detail::events << " object="
         << detail::hex32(detail::normalized_object_hash())
         << ':' << detail::hex32(detail::read_word(detail::object_buffer.data(),
                                                   0x14))
         << ':' << detail::hex32(detail::normalized_vtable())
         << ':' << detail::hex32(detail::read_word(detail::object_buffer.data(),
                                                   0x5C))
         << " records=" << detail::hex32(autodll_record_region_count_fallback())
         << ':'
         << detail::hex32(detail::record_offset);
  return output.str();
}

}  // namespace autodll_runtime_queries_test_support
