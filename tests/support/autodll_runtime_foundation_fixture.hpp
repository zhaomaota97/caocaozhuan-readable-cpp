#pragma once

#include <caocao/native/autodll_record_arena.hpp>
#include <caocao/native/autodll_runtime_allocator.hpp>
#include <caocao/native/autodll_runtime_heap.hpp>
#include <caocao/native/autodll_runtime_support.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

struct AutoDllRuntimeFoundationVector {
  std::string name;
  std::string operations;
  std::string expected;
};

namespace autodll_runtime_foundation_test_support {

inline std::vector<AutoDllRuntimeFoundationVector> load_vectors(
    const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open AutoDLL foundation vectors");
  std::vector<AutoDllRuntimeFoundationVector> vectors;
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

inline std::string events;
inline std::array<std::uint8_t, 0x180> record_storage{};
inline std::array<std::uint8_t, 0x180> allocation_storage{};
inline std::string special_pattern;
inline std::string heap_pattern;
inline std::string handler_pattern;
inline std::size_t special_index = 0;
inline std::size_t heap_index = 0;
inline std::size_t handler_index = 0;
inline bool record_allocation_succeeds = false;

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream text;
  text << std::hex << std::setfill('0') << std::setw(8) << value;
  return text.str();
}

inline bool next_result(const std::string& pattern, std::size_t& index) {
  return index < pattern.size() && pattern[index++] == '1';
}

inline std::uint32_t pointer_offset(const void* pointer,
                                    const void* storage) {
  if (pointer == nullptr) return 0xFFFFFFFFU;
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer) -
      reinterpret_cast<std::uintptr_t>(storage));
}

inline void* __stdcall allocate_record_storage(
    void* heap, std::uint32_t flags, std::uint32_t bytes) noexcept {
  events += "heap:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(heap))) + ':' + hex32(flags) + ':' +
      hex32(bytes) + ':' + (record_allocation_succeeds ? "1;" : "0;");
  return record_allocation_succeeds ? record_storage.data() : nullptr;
}

inline void __cdecl enter_lock(std::uint32_t index) noexcept {
  events += "enter:" + hex32(index) + ';';
}

inline void __cdecl leave_lock(std::uint32_t index) noexcept {
  events += "leave:" + hex32(index) + ';';
}

inline void* __cdecl special_allocate(std::uint32_t size) noexcept {
  const bool succeeds = next_result(special_pattern, special_index);
  events += "special:" + hex32(size) + ':' + (succeeds ? "1;" : "0;");
  return succeeds ? allocation_storage.data() : nullptr;
}

inline void* __stdcall heap_allocate(
    void* heap, std::uint32_t flags, std::uint32_t bytes) noexcept {
  const bool succeeds = next_result(heap_pattern, heap_index);
  events += "heap:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(heap))) + ':' + hex32(flags) + ':' +
      hex32(bytes) + ':' + (succeeds ? "1;" : "0;");
  return succeeds ? allocation_storage.data() + 0x80 : nullptr;
}

inline std::uint32_t __cdecl new_handler(std::uint32_t size) noexcept {
  const bool succeeds = next_result(handler_pattern, handler_index);
  events += "handler:" + hex32(size) + ':' + (succeeds ? "1;" : "0;");
  return succeeds ? 1U : 0U;
}

inline std::vector<std::string> fields(const std::string& operation) {
  std::vector<std::string> result;
  std::stringstream stream(operation);
  std::string field;
  while (std::getline(stream, field, ':')) result.push_back(field);
  return result;
}

inline void reset_records(caocao::native::AutoDllRecordArenaState& state) {
  state.first_group = reinterpret_cast<void*>(std::uintptr_t{0x11111111});
  state.region_count = 0x22222222U;
  state.allocation = nullptr;
  state.region_size = 0x33333333U;
  state.current_group = nullptr;
  state.group_capacity = 0x44444444U;
}

inline void configure_patterns(const std::string& special,
                               const std::string& heap,
                               const std::string& handler) {
  special_pattern = special;
  heap_pattern = heap;
  handler_pattern = handler;
  special_index = 0;
  heap_index = 0;
  handler_index = 0;
}

inline void execute(const std::string& operation, std::uint32_t& result) {
  using namespace caocao::native;
  const auto parts = fields(operation);
  if (parts[0] == "recordArena") {
    auto& dependencies = autodll_record_arena_dependencies();
    auto& state = *dependencies.state;
    reset_records(state);
    state.current_group_index = 0x55555555U;
    dependencies.heap = reinterpret_cast<void*>(std::uintptr_t{0x2000});
    configure_patterns({}, parts[2] == "1" ? "1" : "0", {});
    record_allocation_succeeds = parts[2] == "1";
    result = initialize_autodll_record_arena(parse_hex(parts[1]));
  } else if (parts[0] == "allocRuntime") {
    autodll_runtime_heap_mode_fallback() = parse_hex(parts[1]);
    autodll_runtime_heap_fallback() =
        reinterpret_cast<void*>(std::uintptr_t{parse_hex(parts[2])});
    autodll_record_region_size_fallback() = parse_hex(parts[3]);
    configure_patterns(parts[5], parts[6], {});
    result = pointer_offset(allocate_autodll_runtime_block(parse_hex(parts[4])),
                            allocation_storage.data());
  } else if (parts[0] == "allocRetry") {
    autodll_runtime_heap_mode_fallback() = 1U;
    autodll_runtime_heap_fallback() =
        reinterpret_cast<void*>(std::uintptr_t{0x3000});
    autodll_record_region_size_fallback() = 0U;
    configure_patterns({}, parts[3], parts.size() > 4 ? parts[4] : "");
    result = pointer_offset(
        allocate_autodll_block_with_retry(
            parse_hex(parts[1]), parse_hex(parts[2])),
        allocation_storage.data());
  } else {
    throw std::runtime_error("unknown AutoDLL foundation operation");
  }
}

}  // namespace detail

inline std::string run(const AutoDllRuntimeFoundationVector& vector) {
  using namespace caocao::native;
  detail::record_storage.fill(0x5A);
  detail::allocation_storage.fill(0x5A);
  detail::events.clear();
  detail::special_pattern.clear();
  detail::heap_pattern.clear();
  detail::handler_pattern.clear();
  detail::special_index = 0;
  detail::heap_index = 0;
  detail::handler_index = 0;
  detail::record_allocation_succeeds = false;

  reset_autodll_record_arena_dependencies();
  reset_autodll_runtime_allocator_dependencies();
  reset_autodll_runtime_heap_dependencies();
  reset_autodll_runtime_dependencies();

  auto& record_dependencies = autodll_record_arena_dependencies();
  record_dependencies.heap_allocate = &detail::allocate_record_storage;
  auto& allocator_dependencies = autodll_runtime_allocator_dependencies();
  allocator_dependencies.enter_lock = &detail::enter_lock;
  allocator_dependencies.special_allocate = &detail::special_allocate;
  allocator_dependencies.heap_allocate = &detail::heap_allocate;
  allocator_dependencies.release_lock = &detail::leave_lock;
  autodll_runtime_dependencies().new_handler = &detail::new_handler;

  std::uint32_t result = 0xFFFFFFFFU;
  std::size_t start = 0;
  while (start < vector.operations.size()) {
    const auto end = vector.operations.find(';', start);
    detail::execute(vector.operations.substr(
                        start, end == std::string::npos
                                   ? std::string::npos
                                   : end - start),
                    result);
    if (end == std::string::npos) break;
    start = end + 1;
  }

  const auto& record_state = *record_dependencies.state;
  std::ostringstream output;
  output << vector.name << ' ' << detail::hex32(result)
         << " events=" << detail::events << ' ';
  if (vector.operations.rfind("recordArena:", 0) == 0) {
    output << "record=" << detail::hex32(static_cast<std::uint32_t>(
                  reinterpret_cast<std::uintptr_t>(record_state.first_group))) << ':'
           << detail::hex32(record_state.region_count) << ':'
           << detail::hex32(detail::pointer_offset(
                  record_state.allocation, detail::record_storage.data()))
           << ':' << detail::hex32(record_state.region_size) << ':'
           << detail::hex32(detail::pointer_offset(
                  record_state.current_group,
                  detail::record_storage.data()))
           << ':' << detail::hex32(record_state.group_capacity) << ':'
           << detail::hex32(record_state.current_group_index);
  } else {
    output << "allocator="
           << detail::hex32(autodll_runtime_heap_mode_fallback()) << ':'
           << detail::hex32(static_cast<std::uint32_t>(
                  reinterpret_cast<std::uintptr_t>(
                      autodll_runtime_heap_fallback())))
           << ':' << detail::hex32(autodll_record_region_size_fallback());
  }
  return output.str();
}

}  // namespace autodll_runtime_foundation_test_support
