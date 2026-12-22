#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/settings_window_position.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace settings_embedding_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation{0};
  std::uint32_t first{0};
  std::uint32_t second{0};
  std::uint32_t camera_left{0};
  std::uint32_t camera_top{0};
  std::uint32_t viewport_x{0};
  std::uint32_t viewport_y{0};
};

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return stream.str();
}

inline std::uint32_t fnv1a(const std::uint8_t* bytes,
                           std::size_t count) noexcept {
  std::uint32_t hash = 0x811c9dc5U;
  for (std::size_t index = 0; index < count; ++index) {
    hash = (hash ^ bytes[index]) * 0x01000193U;
  }
  return hash;
}

inline std::string run(const Vector& vector) {
  caocao::native::WindowLayoutSnapshot camera{};
  std::memcpy(camera.rectangle_4b4250.data() + 0x04U, &vector.viewport_x,
              sizeof(vector.viewport_x));
  std::memcpy(camera.rectangle_4b4250.data() + 0x08U, &vector.viewport_y,
              sizeof(vector.viewport_y));
  std::memcpy(camera.rectangle_4b4250.data() + 0x3cU, &vector.camera_left,
              sizeof(vector.camera_left));
  std::memcpy(camera.rectangle_4b4250.data() + 0x40U, &vector.camera_top,
              sizeof(vector.camera_top));
  caocao::native::set_window_layout_state(camera);

  const auto size = vector.operation == 0x0045B930U
      ? static_cast<std::size_t>(0x14U)
      : static_cast<std::size_t>(0x44U);
  std::vector<std::uint8_t> receiver(size, 0xa5U);
  if (vector.operation == 0x0045B930U) {
    caocao::native::position_embedded_settings_dialog(
        receiver.data(), nullptr, vector.first, vector.second);
  } else {
    caocao::native::reset_settings_mode_controls(
        receiver.data(), nullptr, vector.first, vector.second);
  }

  caocao::native::set_window_layout_state({});
  return hex32(fnv1a(receiver.data(), receiver.size()));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> result;
  std::string row;
  while (std::getline(stream, row)) {
    if (!row.empty() && row.back() == '\r') row.pop_back();
    std::istringstream fields(row);
    Vector vector;
    std::string operation;
    std::string first;
    std::string second;
    std::string camera_left;
    std::string camera_top;
    std::string viewport_x;
    std::string viewport_y;
    fields >> vector.name >> operation >> first >> second >> camera_left >>
        camera_top >> viewport_x >> viewport_y;
    vector.operation = parse_hex(operation);
    vector.first = parse_hex(first);
    vector.second = parse_hex(second);
    vector.camera_left = parse_hex(camera_left);
    vector.camera_top = parse_hex(camera_top);
    vector.viewport_x = parse_hex(viewport_x);
    vector.viewport_y = parse_hex(viewport_y);
    result.push_back(vector);
  }
  return result;
}

}  // namespace settings_embedding_test_support
