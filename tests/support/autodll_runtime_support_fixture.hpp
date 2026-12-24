#pragma once

#include <caocao/native/autodll_runtime_support.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

struct AutoDllRuntimeSupportVector {
  std::string name;
  std::string operations;
  std::string expected;
};

namespace autodll_runtime_support_test_support {

inline std::vector<AutoDllRuntimeSupportVector> load_vectors(
    const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open AutoDLL runtime vectors");
  std::vector<AutoDllRuntimeSupportVector> vectors;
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

inline std::array<std::uint8_t, 0x100> buffer{};
inline std::string events;
inline std::uint32_t new_handler_result = 0;
inline std::uint32_t allocation_result = 0xFFFFFFFFU;
inline std::vector<std::uint32_t> allocation_results{0xFFFFFFFFU};
inline std::size_t allocation_index = 0;
inline std::uint32_t new_handler_mode = 0;
inline std::uint32_t thread_data_offset = 0xFFFFFFFFU;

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

inline std::uint32_t __cdecl record_new_handler(std::uint32_t size) {
  events += "new-" + hex32(size) + ';';
  return new_handler_result;
}

inline void* __cdecl record_allocation(std::uint32_t size) {
  events += "alloc-" + hex32(size) + ';';
  const auto index = allocation_index++;
  const auto result = index < allocation_results.size()
                          ? allocation_results[index]
                          : 0xFFFFFFFFU;
  return pointer_at(result);
}

inline void* __cdecl record_thread_data() {
  return pointer_at(thread_data_offset);
}

inline void __cdecl record_runtime_initializer(std::int32_t value) {
  events += "init-" + hex32(static_cast<std::uint32_t>(value)) + ';';
}

inline std::uint32_t table_hash() {
  std::uint32_t hash = 2166136261U;
  for (const auto byte : caocao::native::autodll_runtime_dependencies()
                            .state->character_state_table) {
    hash = (hash ^ byte) * 16777619U;
  }
  return hash;
}

inline std::vector<std::string> fields(const std::string& operation) {
  std::vector<std::string> result;
  std::stringstream stream(operation);
  std::string field;
  while (std::getline(stream, field, ':')) result.push_back(field);
  return result;
}

inline void execute(const std::string& operation, std::uint32_t& result) {
  using namespace caocao::native;
  const auto parts = fields(operation);
  result = 0xFFFFFFFFU;
  auto& state = *autodll_runtime_dependencies().state;
  if (parts[0] == "prepareReset") {
    state.character_state_word_0 = 0xA5A5A5A5U;
    state.character_state_word_1 = 0x5A5A5A5AU;
    state.character_state_table.fill(0xA5);
    state.character_state_word_2 = 0xA5A5A5A5U;
    state.character_state_words.fill(0xA5A5A5A5U);
    state.runtime_initialized = 0xA5A5A5A5U;
  } else if (parts[0] == "resetCharacter") {
    reset_autodll_character_state();
  } else if (parts[0] == "setInitFlag") {
    state.runtime_initialized = parse_hex(parts[1]);
  } else if (parts[0] == "initializeCharacter") {
    result = initialize_autodll_character_state();
  } else if (parts[0] == "setNewHandler") {
    autodll_runtime_dependencies().new_handler =
        parse_hex(parts[1]) == 0 ? nullptr : &record_new_handler;
    new_handler_result = parse_hex(parts[2]);
  } else if (parts[0] == "callNewHandler") {
    result = call_autodll_new_handler(parse_hex(parts[1]));
  } else if (parts[0] == "setNewHandlerMode") {
    new_handler_mode = parse_hex(parts[1]);
  } else if (parts[0] == "setAllocationResult") {
    allocation_result = parse_hex(parts[1]);
    allocation_results = {allocation_result};
    allocation_index = 0;
  } else if (parts[0] == "setAllocationResults") {
    allocation_results.clear();
    for (std::size_t index = 1; index < parts.size(); ++index) {
      allocation_results.push_back(parse_hex(parts[index]));
    }
    allocation_index = 0;
  } else if (parts[0] == "allocate") {
    result = offset_of(allocate_autodll_with_new_handler(parse_hex(parts[1])));
  } else if (parts[0] == "setThreadData") {
    thread_data_offset = parse_hex(parts[1]);
  } else if (parts[0] == "threadErrorRecord") {
    result = offset_of(autodll_thread_error_record());
  } else {
    throw std::runtime_error("unknown AutoDLL runtime operation");
  }
}

}  // namespace detail

inline std::string run(const AutoDllRuntimeSupportVector& vector) {
  using namespace caocao::native;
  detail::buffer.fill(0x5A);
  detail::events.clear();
  detail::new_handler_result = 0;
  detail::allocation_result = 0xFFFFFFFFU;
  detail::allocation_results = {0xFFFFFFFFU};
  detail::allocation_index = 0;
  detail::new_handler_mode = 0;
  detail::thread_data_offset = 0xFFFFFFFFU;
  reset_autodll_runtime_dependencies();
  auto& dependencies = autodll_runtime_dependencies();
  dependencies.allocate_memory = &detail::record_allocation;
  dependencies.get_thread_data = &detail::record_thread_data;
  dependencies.initialize_runtime_part = &detail::record_runtime_initializer;
  dependencies.new_handler_mode = &detail::new_handler_mode;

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
  output << vector.name << ' ' << detail::hex32(result) << " events="
         << detail::events << " state=" << detail::hex32(state.character_state_word_0)
         << '-' << detail::hex32(state.character_state_word_1) << '-'
         << detail::hex32(detail::table_hash()) << '-'
         << detail::hex32(state.character_state_word_2) << '-'
         << detail::hex32(state.character_state_words[0]) << '-'
         << detail::hex32(state.character_state_words[1]) << '-'
         << detail::hex32(state.character_state_words[2]) << '-'
         << detail::hex32(state.runtime_initialized);
  return output.str();
}

}  // namespace autodll_runtime_support_test_support
