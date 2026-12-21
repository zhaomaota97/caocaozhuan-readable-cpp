#pragma once

#include <caocao/native/cursor_initialization.hpp>
#include <caocao/native/window_state.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace cursor_initialization_test_support {

struct Vector {
  std::string name;
  std::uint32_t receiver_seed;
  std::uint32_t game_window;
  std::uint32_t cursor;
  std::uint32_t client_result;
  std::uint32_t client_x;
  std::uint32_t client_y;
  std::uint32_t set_cursor_pos_result;
  std::uint32_t set_cursor_result;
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
    std::array<std::string, 8> values;
    if (!(row >> vector.name >> values[0] >> values[1] >> values[2] >>
          values[3] >> values[4] >> values[5] >> values[6] >> values[7])) {
      continue;
    }
    vector.receiver_seed = parse_hex(values[0]);
    vector.game_window = parse_hex(values[1]);
    vector.cursor = parse_hex(values[2]);
    vector.client_result = parse_hex(values[3]);
    vector.client_x = parse_hex(values[4]);
    vector.client_y = parse_hex(values[5]);
    vector.set_cursor_pos_result = parse_hex(values[6]);
    vector.set_cursor_result = parse_hex(values[7]);
    result.push_back(vector);
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline std::string hex2(std::uint8_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(2)
         << static_cast<std::uint32_t>(value);
  return stream.str();
}

inline std::uint32_t address_of(const void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

struct Context {
  const Vector* vector = nullptr;
  std::string events;
  std::array<std::uint8_t, 0x20> receiver{};
  std::array<std::uintptr_t, 1> cursor_table{};
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::int32_t __stdcall capture_client_to_screen(
    void* window, void* point_pointer) noexcept {
  auto* const point = static_cast<std::int32_t*>(point_pointer);
  const auto original_x = static_cast<std::uint32_t>(point[0]);
  const auto original_y = static_cast<std::uint32_t>(point[1]);
  context().events += "client-to-screen:" + hex32(address_of(window)) + ':' +
                      hex32(original_x) + ':' + hex32(original_y) + ':' +
                      hex32(context().vector->client_result) + ';';
  if (context().vector->client_result != 0U) {
    point[0] = static_cast<std::int32_t>(context().vector->client_x);
    point[1] = static_cast<std::int32_t>(context().vector->client_y);
  }
  return static_cast<std::int32_t>(context().vector->client_result);
}

inline std::int32_t __stdcall capture_set_cursor_pos(
    std::int32_t x, std::int32_t y) noexcept {
  context().events += "set-cursor-pos:" +
                      hex32(static_cast<std::uint32_t>(x)) + ':' +
                      hex32(static_cast<std::uint32_t>(y)) + ':' +
                      hex32(context().vector->set_cursor_pos_result) + ';';
  return static_cast<std::int32_t>(context().vector->set_cursor_pos_result);
}

inline void* __stdcall capture_set_cursor(void* cursor) noexcept {
  context().events += "set-cursor:" + hex32(address_of(cursor)) + ':' +
                      hex32(context().vector->set_cursor_result) + ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      context().vector->set_cursor_result));
}

inline caocao::native::CursorInitializationDependencies dependencies() {
  return {
      reinterpret_cast<void* const*>(context().cursor_table.data()),
      &capture_client_to_screen,
      &capture_set_cursor_pos,
      &capture_set_cursor,
  };
}

inline std::uint32_t receiver_field(const Vector& input, std::size_t field) {
  (void)input;
  std::uint32_t value = 0U;
  for (std::size_t index = 0; index < 4; ++index) {
    value |= static_cast<std::uint32_t>(
                 context().receiver[field * 4U + index])
             << (index * 8U);
  }
  return value;
}

inline std::string receiver_bytes() {
  std::string result;
  for (const auto byte : context().receiver) result += hex2(byte);
  return result;
}

inline std::string run(const Vector& input) {
  auto& current = context();
  current.vector = &input;
  current.events.clear();
  current.cursor_table[0] = input.cursor;
  for (std::size_t index = 0; index < current.receiver.size(); ++index) {
    current.receiver[index] = static_cast<std::uint8_t>(
        input.receiver_seed >> ((index & 3U) * 8U));
  }
  using namespace caocao::native;
  set_game_window_handle_4b6a68(input.game_window);
  reset_cursor_initialization_dependencies();
  cursor_initialization_dependencies() = dependencies();
  void* const returned = initialize_cursor_position_425fe0(
      current.receiver.data(), nullptr);
  reset_cursor_initialization_dependencies();
  return "name=" + input.name + " events=" + current.events +
         "return=" + hex32(address_of(returned)) +
         ";receiver=" + receiver_bytes();
}

}  // namespace cursor_initialization_test_support
