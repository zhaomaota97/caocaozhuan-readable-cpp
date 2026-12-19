#pragma once

#include <caocao/native/render_frame_counter.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace render_frame_counter_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation = 0;
  std::uint8_t initial_count = 0;
};

inline std::string& trace() {
  static std::string value;
  return value;
}

inline bool __cdecl record_update(std::int32_t adjust) noexcept {
  std::ostringstream output;
  output << "update:" << adjust << ';';
  trace() += output.str();
  return true;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open frame counter vectors");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("frame counter vector file has no header");
  }
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 3U) {
      throw std::runtime_error("malformed frame counter vector row");
    }
    Vector vector;
    vector.name = fields[0];
    vector.operation = static_cast<std::uint32_t>(
        std::stoul(fields[1], nullptr, 16));
    vector.initial_count = static_cast<std::uint8_t>(
        std::stoul(fields[2], nullptr, 16));
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  trace().clear();
  set_render_frame_lock_count_497a70(vector.initial_count);
  set_surface_frame_update_entry(&record_update);
  if (vector.operation == 0x41e5dbU) {
    retain_render_frame_41e5db();
  } else if (vector.operation == 0x41e5f6U) {
    release_render_frame_41e5f6();
  } else {
    throw std::runtime_error("unknown frame counter operation");
  }
  std::ostringstream count;
  count << std::hex << std::setfill('0') << std::setw(2)
        << static_cast<unsigned>(render_frame_lock_count_497a70());
  return "name=" + vector.name + " lock=" + count.str() +
         " trace=" + trace();
}

}  // namespace render_frame_counter_test_support
