#pragma once

#include <caocao/native/map_camera_origin_motion.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace map_camera_origin_motion_test_support {

struct Vector {
  std::string name;
  std::string function;
  std::uint32_t object_x;
  std::uint32_t object_y;
  std::uint32_t target_x;
  std::uint32_t target_y;
  std::uint32_t old_x;
  std::uint32_t old_y;
  std::uint32_t state;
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
    std::array<std::string, 7> fields{};
    if (!(row >> vector.name >> vector.function)) continue;
    bool valid = true;
    for (auto& field : fields) valid = valid && static_cast<bool>(row >> field);
    if (!valid) continue;
    vector.object_x = parse_hex(fields[0]);
    vector.object_y = parse_hex(fields[1]);
    vector.target_x = parse_hex(fields[2]);
    vector.target_y = parse_hex(fields[3]);
    vector.old_x = parse_hex(fields[4]);
    vector.old_y = parse_hex(fields[5]);
    vector.state = parse_hex(fields[6]);
    result.push_back(vector);
  }
  return result;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(2)
         << (value & 0xFFU);
  return stream.str();
}

struct Context {
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline void store_u32(void* object, std::size_t offset,
                      std::uint32_t value) {
  auto* bytes = static_cast<std::uint8_t*>(object) + offset;
  bytes[0] = static_cast<std::uint8_t>(value);
  bytes[1] = static_cast<std::uint8_t>(value >> 8U);
  bytes[2] = static_cast<std::uint8_t>(value >> 16U);
  bytes[3] = static_cast<std::uint8_t>(value >> 24U);
}

inline void __fastcall capture_move(
    void*, void*, std::int32_t x, std::int32_t y,
    std::uint8_t mode) noexcept {
  context().trace += "move:x=" + hex8(x) + ":y=" + hex8(y) +
      ":mode=" + hex8(mode) + ";";
}

inline void __fastcall capture_refresh(
    void*, void*, std::uint8_t x, std::uint8_t y,
    std::uint8_t width, std::uint8_t height) noexcept {
  context().trace += "refresh:x=" + hex8(x) + ":y=" + hex8(y) +
      ":w=" + hex8(width) + ":h=" + hex8(height) + ";";
}

inline void __fastcall capture_animate(
    void* object, void* unused_edx, std::uint32_t x,
    std::uint32_t y) noexcept {
  context().trace += "animate:x=" + hex8(x) + ":y=" + hex8(y) + ";";
  caocao::native::animate_map_origin(
      object, unused_edx, x, y);
}

inline std::uint32_t __cdecl capture_wait() noexcept {
  context().trace += "wait;";
  return 0U;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.trace.clear();
  std::array<std::uint8_t, 0x68> object{};
  store_u32(object.data(), 0x04U, vector.object_x);
  store_u32(object.data(), 0x08U, vector.object_y);
  store_u32(object.data(), 0x48U, vector.target_x);
  store_u32(object.data(), 0x4CU, vector.target_y);
  object[0x54U] = static_cast<std::uint8_t>(vector.old_x);
  object[0x55U] = static_cast<std::uint8_t>(vector.old_y);
  object[0x61U] = static_cast<std::uint8_t>(vector.state);

  using namespace caocao::native;
  reset_map_camera_origin_motion_dependencies();
  map_camera_origin_motion_dependencies().move = &capture_move;
  map_camera_origin_motion_dependencies().refresh_campaign_transition_tile_dependencies = &capture_refresh;
  map_camera_origin_motion_dependencies().wait_map_camera_origin_motion_dependencies = &capture_wait;
  map_camera_origin_motion_dependencies().animate_map_camera_origin_motion_dependencies = &capture_animate;
  if (vector.function == "prepare") {
    prepare_map_origin_motion(object.data(), nullptr);
  } else if (vector.function == "recenter") {
    recenter_map_origin(object.data(), nullptr);
  } else {
    animate_map_origin(
        object.data(), nullptr, vector.target_x, vector.target_y);
  }
  reset_map_camera_origin_motion_dependencies();
  return "name=" + vector.name + " trace=" + current.trace +
      " old=" + hex8(object[0x54U]) + ":" + hex8(object[0x55U]);
}

}  // namespace map_camera_origin_motion_test_support
