#pragma once

#include <caocao/native/cursor_resource_loading.hpp>
#include <caocao/native/window_module_state.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace cursor_resource_loading_test_support {

struct Vector {
  std::string name;
  std::uint32_t instance;
  std::uint32_t success_mask;
  std::uint32_t table_seed;
  std::uint32_t cursor_base;
};

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    Vector vector{};
    std::array<std::string, 4> values;
    if (!(row >> vector.name >> values[0] >> values[1] >> values[2] >> values[3])) {
      continue;
    }
    vector.instance = parse_hex(values[0]);
    vector.success_mask = parse_hex(values[1]);
    vector.table_seed = parse_hex(values[2]);
    vector.cursor_base = parse_hex(values[3]);
    result.push_back(vector);
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline std::uint32_t address_of(const void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

struct Context {
  const Vector* vector = nullptr;
  std::string events;
  std::array<std::uintptr_t, 24> cursor_table{};
  std::array<std::uint8_t, 4> receiver{};
  std::size_t load_index = 0;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t cursor_value(const Vector& input, std::size_t index) {
  return input.cursor_base + static_cast<std::uint32_t>(index) * 0x100U + 1U;
}

inline void* __stdcall capture_load_cursor(
    void* instance, const void* cursor_name) noexcept {
  const auto identifier = address_of(cursor_name);
  const auto index = context().load_index++;
  const auto success =
      index < 24U && ((context().vector->success_mask >> index) & 1U) != 0U;
  context().events += "load:" + hex32(address_of(instance)) + ':' +
                      hex32(identifier) + ':' +
                      (success ? "1;" : "0;");
  if (!success) return nullptr;
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      cursor_value(*context().vector, index)));
}

inline caocao::native::CursorResourceLoadingDependencies dependencies() {
  return {
      reinterpret_cast<void**>(context().cursor_table.data()),
      &capture_load_cursor,
  };
}

inline std::string table_bytes() {
  std::string result;
  for (const auto value : context().cursor_table) {
    result += hex32(static_cast<std::uint32_t>(value));
  }
  return result;
}

inline std::string run(const Vector& input) {
  auto& current = context();
  current.vector = &input;
  current.events.clear();
  current.load_index = 0;
  current.cursor_table.fill(input.table_seed);
  current.receiver.fill(0x5a);
  using namespace caocao::native;
  set_program_instance_handle_4b6a60(input.instance);
  reset_cursor_resource_loading_dependencies();
  cursor_resource_loading_dependencies() = dependencies();
  const auto returned = load_cursor_resources_425c60(
      current.receiver.data(), nullptr);
  reset_cursor_resource_loading_dependencies();
  return "name=" + input.name + " events=" + current.events +
         "return=" + hex32(returned) + ";table=" + table_bytes();
}

}  // namespace cursor_resource_loading_test_support
