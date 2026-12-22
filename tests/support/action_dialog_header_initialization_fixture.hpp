#pragma once

#include <caocao/native/action_dialog_header_initialization.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_dialog_header_initialization_test_support {

struct Vector {
  std::string name;
  std::uint32_t parent{0};
  std::uint32_t anchor{0};
  std::uint32_t header{0};
  std::uint32_t first_column{0};
  std::uint32_t second_column{0};
  std::uint32_t send_result{0};
};

struct Context {
  const Vector* vector{nullptr};
  const void* receiver{nullptr};
  std::string events;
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
    if (!row.empty() && row.back() == '\r') row.pop_back();
    std::istringstream fields(row);
    Vector vector;
    std::string parent;
    std::string anchor;
    std::string header_window;
    std::string first_column;
    std::string second_column;
    std::string send_result;
    fields >> vector.name >> parent >> anchor >> header_window >> first_column >>
        second_column >> send_result;
    vector.parent = parse_hex(parent);
    vector.anchor = parse_hex(anchor);
    vector.header = parse_hex(header_window);
    vector.first_column = parse_hex(first_column);
    vector.second_column = parse_hex(second_column);
    vector.send_result = parse_hex(send_result);
    vectors.push_back(vector);
  }
  return vectors;
}

inline void event(const std::string& text) {
  context().events += text + ';';
}

inline void __cdecl center_window(void* window, void* anchor) noexcept {
  event("center=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(anchor))));
}

inline void __fastcall attach_tracker(
    void* holder, void*, void* window) noexcept {
  const auto offset = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(holder) -
      reinterpret_cast<std::uintptr_t>(context().receiver));
  event("attach=" + hex32(offset) + ':' + hex32(
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(window))));
}

inline void* __stdcall get_dialog_item(
    void*, std::int32_t identifier) noexcept {
  std::uint32_t result = 0;
  if (identifier == 0x405) {
    result = context().vector->header;
  } else if (identifier == 0x5B1) {
    result = context().vector->first_column;
  } else if (identifier == 0x3EB) {
    result = context().vector->second_column;
  }
  event("get=" + hex32(static_cast<std::uint32_t>(identifier)) + ':' +
        hex32(result));
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(result));
}

inline void __cdecl layout_columns(
    void* window, const void* texts,
    const void* const* child_windows) noexcept {
  event("layout=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(texts))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(child_windows[0]))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(child_windows[1]))));
}

inline std::intptr_t __stdcall send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  event("send=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' + hex32(message) + ':' +
      hex32(static_cast<std::uint32_t>(wparam)) + ':' +
      hex32(static_cast<std::uint32_t>(lparam)));
  return static_cast<std::intptr_t>(context().vector->send_result);
}

inline caocao::native::ActionDialogHeaderDependencies dependencies() {
  return {&center_window, &attach_tracker, &get_dialog_item, &layout_columns,
          &send_message};
}

inline std::string run(const Vector& vector) {
  alignas(8) std::array<std::uint8_t, 0xE90> object;
  object.fill(0xA5U);
  *reinterpret_cast<std::uint32_t*>(object.data() + 0x50) = vector.parent;
  *reinterpret_cast<std::uint32_t*>(object.data() + 0x54) = vector.anchor;
  auto& current = context();
  current.vector = &vector;
  current.receiver = object.data();
  current.events.clear();
  using namespace caocao::native;
  action_dialog_header_dependencies() = dependencies();
  initialize_action_dialog_header(object.data(), nullptr);
  reset_action_dialog_header_dependencies();
  return current.events;
}

}  // namespace action_dialog_header_initialization_test_support
