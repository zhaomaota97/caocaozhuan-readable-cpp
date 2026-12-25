#pragma once

#include <caocao/native/autodll_exception_validation.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace autodll_exception_validation_test_support {

constexpr std::size_t kMemorySize = 0x10000U;
constexpr std::size_t kRegistrationOffset = 0x280U;

struct Vector {
  std::string name;
  std::uint32_t function_offset;
  std::uint32_t count;
  std::string scopes;
  std::string base_entry_mode;
  bool stack_function;
  std::vector<std::uint32_t> cached_offsets;
  std::int32_t lock_value;
  std::uint32_t query_result;
  std::uint32_t type;
  std::uint32_t protect;
  std::string image_mode;
};

inline std::uint32_t word(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<std::uint32_t> offsets(const std::string& text) {
  std::vector<std::uint32_t> result;
  std::size_t begin = 0U;
  while (begin < text.size()) {
    const auto end = text.find(':', begin);
    const auto item = text.substr(begin, end == std::string::npos
                                         ? std::string::npos : end - begin);
    if (!item.empty()) result.push_back(word(item));
    if (end == std::string::npos) break;
    begin = end + 1U;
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
    std::array<std::string, 12> fields{};
    std::istringstream row(line);
    for (auto& field : fields) std::getline(row, field, '\t');
    result.push_back({fields[0], word(fields[1]), word(fields[2]), fields[3],
                      fields[4], fields[5][0] != '0', offsets(fields[6]),
                      static_cast<std::int32_t>(std::stoul(fields[7])),
                      word(fields[8]), word(fields[9]), word(fields[10]),
                      fields[11]});
  }
  return result;
}

inline std::string trace;
inline const Vector* active = nullptr;
inline std::uint8_t* memory = nullptr;
inline std::uintptr_t function_address = 0U;
inline std::uintptr_t registration_address = 0U;
inline caocao::native::AutoDllExceptionValidationState* state = nullptr;

template <typename Value>
inline void store(std::size_t offset, Value value) noexcept {
  std::memcpy(memory + offset, &value, sizeof(value));
}

inline void build_image() noexcept {
  store<std::uint16_t>(0U, 0x5A4DU);
  store<std::uint32_t>(0x3CU, 0x80U);
  store<std::uint32_t>(0x80U, 0x00004550U);
  store<std::uint16_t>(0x80U + 6U, 1U);
  store<std::uint16_t>(0x80U + 0x14U, 0xE0U);
  store<std::uint16_t>(0x80U + 0x18U, 0x10BU);
  constexpr std::size_t section = 0x178U;
  store<std::uint32_t>(section + 8U, 0x1000U);
  store<std::uint32_t>(section + 0x0CU, 0x300U);
  memory[section + 0x27U] = 0x80U;
}

inline void apply_image_mode(const std::string& mode) noexcept {
  if (mode == "bad-mz") memory[0] = 0U;
  if (mode == "bad-pe") store<std::uint32_t>(0x80U, 0U);
  if (mode == "bad-32") store<std::uint16_t>(0x98U, 0U);
  if (mode == "bad-sections") store<std::uint16_t>(0x94U, 0xFFFFU);
  if (mode == "bad-size") store<std::uint32_t>(0x180U, 0U);
  if (mode == "bad-code") memory[0x19FU] = 0U;
}

inline void __cdecl get_thread_context(
    caocao::native::AutoDllThreadContext* context) noexcept {
  trace += "ctx;";
  context->exception_registration = nullptr;
  context->stack_limit = nullptr;
  context->stack_base = reinterpret_cast<void*>(function_address);
  if (active->stack_function) {
    context->stack_limit = reinterpret_cast<void*>(function_address);
    context->stack_base = reinterpret_cast<void*>(function_address + 1U);
  }
  if (active->base_entry_mode == "below") {
    context->stack_limit = reinterpret_cast<void*>(registration_address);
  }
}

inline std::size_t __stdcall query(
    const void*, void* information, std::size_t length) noexcept {
  trace += "query;";
  if (active->query_result == 0U) return 0U;
  auto* bytes = static_cast<std::uint8_t*>(information);
  std::memset(bytes, 0, length);
  const auto allocation = reinterpret_cast<std::uintptr_t>(memory);
  std::memcpy(bytes + 4, &allocation, sizeof(allocation));
  std::memcpy(bytes + 0x18, &active->type, sizeof(active->type));
  std::memcpy(bytes + 0x14, &active->protect, sizeof(active->protect));
  return length;
}

inline std::int32_t __stdcall exchange(
    volatile std::int32_t* target, std::int32_t value) noexcept {
  trace += "exchange;";
  const auto previous = *target;
  *target = value;
  return previous;
}

inline std::string cache_text() {
  const auto base = reinterpret_cast<std::uintptr_t>(memory);
  std::ostringstream output;
  output << std::hex << std::nouppercase;
  for (std::uint32_t index = 0; index < state->count; ++index) {
    if (index != 0U) output << ',';
    output << (state->page_bases[index] - base);
  }
  return output.str();
}

inline std::string run(const Vector& vector) {
  active = &vector;
  trace.clear();
  std::vector<std::uint8_t> storage(kMemorySize + 0x10000U, 0U);
  const auto storage_address = reinterpret_cast<std::uintptr_t>(storage.data());
  memory = storage.data() + ((0x10000U - storage_address % 0x10000U) %
                            0x10000U);
  build_image();
  apply_image_mode(vector.image_mode);
  registration_address = reinterpret_cast<std::uintptr_t>(
      memory + kRegistrationOffset);
  function_address = reinterpret_cast<std::uintptr_t>(
      memory + vector.function_offset);
  *reinterpret_cast<std::uintptr_t*>(memory + kRegistrationOffset + 8U) =
      function_address;
  store<std::uint32_t>(kRegistrationOffset + 0x0CU, vector.count);

  std::size_t scope_begin = 0U;
  std::uint32_t scope_index = 0U;
  while (scope_begin < vector.scopes.size()) {
    const auto scope_end = vector.scopes.find(',', scope_begin);
    const auto item = vector.scopes.substr(
        scope_begin, scope_end == std::string::npos
                         ? std::string::npos : scope_end - scope_begin);
    const auto split = item.find(':');
    const auto scope = word(item.substr(0U, split));
    const auto handler = word(item.substr(split + 1U));
    store<std::uint32_t>(vector.function_offset + scope_index * 12U, scope);
    store<std::uint32_t>(vector.function_offset + scope_index * 12U + 4U,
                         handler);
    ++scope_index;
    if (scope_end == std::string::npos) break;
    scope_begin = scope_end + 1U;
  }

  std::uintptr_t base_entry = 0U;
  if (vector.base_entry_mode == "valid") {
    base_entry = registration_address - 8U;
  } else if (vector.base_entry_mode == "below") {
    base_entry = reinterpret_cast<std::uintptr_t>(memory) - 8U;
  } else if (vector.base_entry_mode == "at-registration") {
    base_entry = registration_address;
  }
  std::memcpy(memory + kRegistrationOffset - 8U, &base_entry,
              sizeof(base_entry));

  caocao::native::AutoDllExceptionValidationState local_state{};
  local_state.lock = vector.lock_value;
  local_state.count = static_cast<std::uint32_t>(vector.cached_offsets.size());
  const auto base = reinterpret_cast<std::uintptr_t>(memory);
  for (std::size_t index = 0; index < vector.cached_offsets.size(); ++index) {
    local_state.page_bases[index] = static_cast<std::uint32_t>(
        base + vector.cached_offsets[index]);
  }
  state = &local_state;

  auto& hooks = caocao::native::autodll_exception_validation_dependencies();
  caocao::native::reset_autodll_exception_validation_dependencies();
  hooks.state = &local_state;
  hooks.get_thread_context = &get_thread_context;
  hooks.virtual_query = &query;
  hooks.interlocked_exchange = &exchange;
  const auto result = caocao::native::validate_autodll_exception_registration(
      reinterpret_cast<void*>(registration_address));
  std::ostringstream output;
  output << "name=" << vector.name << " trace=" << trace
         << " result=" << static_cast<std::int32_t>(result)
         << " cache=" << cache_text() << " count=" << local_state.count
         << " lock=" << local_state.lock;
  caocao::native::reset_autodll_exception_validation_dependencies();
  active = nullptr;
  state = nullptr;
  memory = nullptr;
  return output.str();
}

}  // namespace autodll_exception_validation_test_support
