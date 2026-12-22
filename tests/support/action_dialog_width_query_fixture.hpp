#pragma once

#include <caocao/native/action_dialog_width_query.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_dialog_width_query_test_support {

struct Vector {
  std::string name;
  std::uint32_t window{0};
  std::int32_t mode{0};
  std::int32_t first{0};
  std::int32_t second{0};
};

struct Context {
  const Vector* vector{nullptr};
  std::size_t call{0};
  std::string events;
};

struct Output {
  std::string events;
  std::int32_t result{0};
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return stream.str();
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> vectors;
  std::string row;
  while (std::getline(stream, row)) {
    if (row.size() != 0U && row.back() == '\r') row.pop_back();
    std::istringstream fields(row);
    Vector vector;
    std::string window;
    std::string mode;
    std::string first;
    std::string second;
    fields >> vector.name >> window >> mode >> first >> second;
    vector.window = parse_hex(window);
    vector.mode = static_cast<std::int32_t>(parse_hex(mode));
    vector.first = static_cast<std::int32_t>(parse_hex(first));
    vector.second = static_cast<std::int32_t>(parse_hex(second));
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::int32_t add_wrapping(std::int32_t left, std::int32_t right) {
  return static_cast<std::int32_t>(static_cast<std::uint32_t>(left) +
                                   static_cast<std::uint32_t>(right));
}

inline std::intptr_t __stdcall send_message(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::intptr_t lparam) noexcept {
  auto& current = context();
  current.events += "send=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' + hex32(message) + ':' +
      hex32(wparam) + ':' + hex32(static_cast<std::uint32_t>(lparam)) + ';';
  const auto value = current.call == 0U ? current.vector->first :
                                           current.vector->second;
  ++current.call;
  return static_cast<std::intptr_t>(value);
}

inline caocao::native::ActionDialogWidthQueryDependencies dependencies() {
  return {&send_message};
}

inline Output run(const Vector& vector) {
  alignas(8) std::array<std::uint8_t, 0x40> object;
  object.fill(0xa5U);
  *reinterpret_cast<std::uint32_t*>(object.data() + 0x10U) = vector.window;
  auto& current = context();
  current.vector = &vector;
  current.call = 0;
  current.events.clear();
  using namespace caocao::native;
  action_dialog_width_query_dependencies() = dependencies();
  const auto result = query_action_dialog_width_46c4b9(
      object.data(), nullptr, vector.mode);
  reset_action_dialog_width_query_dependencies();
  return {current.events, result};
}

}  // namespace action_dialog_width_query_test_support
