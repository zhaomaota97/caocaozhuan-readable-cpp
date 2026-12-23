#pragma once

#include <caocao/native/exception_frame_bridge.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace exception_frame_bridge_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t context = 0U;
  std::uint32_t target_frame = 0U;
  std::uint32_t dispatcher_data = 0U;
  std::uint32_t object = 0U;
};

struct Context {
  void* exception_record = nullptr;
  void* frame = nullptr;
  void* target_frame = nullptr;
  void* dispatcher_data = nullptr;
  void* object = nullptr;
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(8) << std::hex
         << value;
  return output.str();
}

inline std::uint32_t parse_word(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  if (!input) return {};
  std::string line;
  std::getline(input, line);
  std::vector<Vector> vectors;
  while (std::getline(input, line)) {
    if (line.empty() || line[0] == '#') continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, static_cast<char>(9))) {
      fields.push_back(field);
    }
    if (fields.size() != 5U) return {};
    vectors.push_back({fields[0], parse_word(fields[1]),
                       parse_word(fields[2]), parse_word(fields[3]),
                       parse_word(fields[4])});
  }
  return vectors;
}

inline std::uint32_t __cdecl dispatch(
    void* exception_record, void* frame, std::uint32_t context_value,
    std::uint32_t frame_flags, void* dispatcher_data, void* object,
    void* frame_object, std::uint8_t state) noexcept {
  auto& current = context();
  current.trace += "dispatch:";
  current.trace += exception_record == current.exception_record ? "RECORD"
                                                                : "MISMATCH";
  current.trace += ":";
  current.trace += frame == current.target_frame ? "TARGET" : "MISMATCH";
  current.trace += ":" + hex8(context_value) + ":" + hex8(frame_flags);
  current.trace += ":";
  current.trace += dispatcher_data == current.dispatcher_data ? "DATA"
                                                              : "MISMATCH";
  current.trace += ":";
  current.trace += object == current.object ? "OBJECT" : "MISMATCH";
  current.trace += ":";
  current.trace += frame_object == current.frame ? "FRAME" : "MISMATCH";
  current.trace += ":" + hex8(state) + "/";
  return 0U;
}

inline void store_word(
    std::array<std::uint8_t, 0x14>& frame, std::uint32_t offset,
    std::uint32_t value) noexcept {
  std::memcpy(frame.data() + offset, &value, sizeof(value));
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  std::array<std::uint8_t, 0x14> selected_frame{};
  store_word(selected_frame, 0x08U, vector.dispatcher_data);
  store_word(selected_frame, 0x0CU, vector.target_frame);
  store_word(selected_frame, 0x10U, vector.object);
  std::uint8_t exception_record = 0U;
  current.exception_record = &exception_record;
  current.frame = selected_frame.data();
  current.target_frame = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.target_frame));
  current.dispatcher_data = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.dispatcher_data));
  current.object = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.object));
  current.trace.clear();
  reset_exception_frame_dispatch_dependencies();
  exception_frame_dispatch_dependencies() = &dispatch;
  exception_frame_handler_bridge(
      current.exception_record, current.frame, vector.context);
  reset_exception_frame_dispatch_dependencies();

  std::string output = "name=";
  output.append(vector.name);
  output.append(" trace=");
  output.append(current.trace);
  return output;
}

}  // namespace exception_frame_bridge_test_support
