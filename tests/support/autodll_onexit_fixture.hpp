#pragma once

#include <caocao/native/autodll_onexit.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace autodll_onexit_test_support {

struct Vector {
  std::string name;
  std::uint32_t handler = 0U;
  std::uint32_t cursor_offset = 0U;
  std::uint32_t memory_size = 0U;
  std::vector<std::uint32_t> realloc_results;
};

inline std::uint32_t word(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<std::uint32_t> sequence(const std::string& value) {
  std::vector<std::uint32_t> result;
  if (value == "-") return result;
  std::istringstream stream(value);
  std::string field;
  while (std::getline(stream, field, ',')) result.push_back(word(field));
  return result;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty()) continue;
    std::array<std::string, 5> fields{};
    std::istringstream row(line);
    for (auto& field : fields) {
      if (!std::getline(row, field, '\t')) return {};
    }
    result.push_back({fields[0], word(fields[1]), word(fields[2]),
                      word(fields[3]), sequence(fields[4])});
  }
  return result;
}

namespace detail {

struct Context {
  const Vector* vector = nullptr;
  std::size_t realloc_index = 0U;
  std::array<std::uint8_t, 0x3000> allocation_storage{};
  std::array<std::uint8_t, 0x3000> replacement_one{};
  std::array<std::uint8_t, 0x3000> replacement_two{};
  caocao::native::AutoDllOnexitState state{};
  std::string trace;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::string label(const void* pointer) {
  auto& current = context();
  if (pointer == nullptr) return "null";
  const auto address = reinterpret_cast<std::uintptr_t>(pointer);
  const auto label_storage = [address](const auto& storage,
                                       const char* name) -> std::string {
    const auto base = reinterpret_cast<std::uintptr_t>(storage.data());
    if (address < base || address >= base + storage.size()) return {};
    const auto offset = static_cast<std::uint32_t>(address - base);
    return offset == 0U ? name : std::string(name) + '+' + hex32(offset);
  };
  const auto allocation = label_storage(current.allocation_storage,
                                        "allocation");
  if (!allocation.empty()) return allocation;
  const auto first = label_storage(current.replacement_one, "replacement-1");
  if (!first.empty()) return first;
  const auto second = label_storage(current.replacement_two, "replacement-2");
  if (!second.empty()) return second;
  return hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer)));
}

inline std::uint32_t offset_from(const void* base, const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer) -
      reinterpret_cast<std::uintptr_t>(base));
}

inline std::uint32_t __cdecl memory_size(const void* memory) noexcept {
  auto& current = context();
  current.trace += "memory-size=" + label(memory) + ':' +
      hex32(current.vector->memory_size) + ';';
  return current.vector->memory_size;
}

inline void* __cdecl reallocate(void* memory, std::uint32_t size) noexcept {
  auto& current = context();
  const auto index = current.realloc_index++;
  const bool success = index < current.vector->realloc_results.size() &&
      current.vector->realloc_results[index] != 0U;
  void* const result = success
      ? (index == 0 ? static_cast<void*>(current.replacement_one.data())
                    : static_cast<void*>(current.replacement_two.data()))
      : nullptr;
  current.trace += "realloc=" + label(memory) + ':' + hex32(size) + ':' +
      label(result) + ';';
  return result;
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = detail::context();
  current.vector = &vector;
  current.realloc_index = 0U;
  current.allocation_storage.fill(0x5AU);
  current.replacement_one.fill(0xA5U);
  current.replacement_two.fill(0x3CU);
  current.state.allocation = current.allocation_storage.data();
  current.state.cursor = current.allocation_storage.data() + vector.cursor_offset;
  current.trace.clear();

  autodll_onexit_dependencies() = {
      &current.state,
      &detail::memory_size,
      &detail::reallocate,
  };
  const auto result = append_autodll_onexit_handler(vector.handler);
  reset_autodll_onexit_dependencies();

  const auto* const write = static_cast<const std::uint8_t*>(current.state.cursor) - 4U;
  const std::string base = current.state.allocation == current.allocation_storage.data()
      ? "allocation" : detail::label(current.state.allocation);
  const auto cursor_offset = detail::offset_from(current.state.allocation,
                                                  current.state.cursor);
  const std::string written = result == 0U ? "none" : detail::label(write) +
      ':' + detail::hex32(vector.handler);
  return vector.name + '|' + current.trace + "write=" + written +
      ";state=" + base + ':' +
      detail::hex32(cursor_offset) + ";result=" + detail::hex32(result) + ';';
}

}  // namespace autodll_onexit_test_support
