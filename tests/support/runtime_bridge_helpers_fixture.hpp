#pragma once

#include <caocao/native/runtime_bridge_helpers.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace runtime_bridge_helpers_test_support {

struct Vector {
  std::string name;
  std::uint32_t function{0};
  std::uint32_t arg0{0};
  std::uint32_t arg1{0};
  std::uint32_t target_result{0};
};

inline std::string field(const std::string& line, std::size_t index) {
  std::size_t start = 0;
  for (std::size_t current = 0; current < index; ++current) {
    start = line.find('\t', start);
    if (start == std::string::npos) return {};
    ++start;
  }
  const auto end = line.find('\t', start);
  return line.substr(start, end == std::string::npos ? std::string::npos
                                                     : end - start);
}

inline std::uint32_t parse_hex(const std::string& value) {
  return value.empty()
             ? 0U
             : static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    result.push_back({
        field(line, 0), parse_hex(field(line, 1)), parse_hex(field(line, 2)),
        parse_hex(field(line, 3)), parse_hex(field(line, 4))});
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline const Vector* current = nullptr;
inline std::string events;

inline void __fastcall render_scene(
    void* scene, void*, std::int32_t center_x,
    std::int32_t center_y) noexcept {
  events += "render:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(scene))) + ':' +
      hex32(static_cast<std::uint32_t>(center_x)) + ':' +
      hex32(static_cast<std::uint32_t>(center_y)) + ';';
}

inline void __fastcall set_deadline(
    void* timing, void*, std::uint32_t amount) noexcept {
  events += "deadline:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(timing))) + ':' + hex32(amount) + ';';
}

inline void __cdecl pump() noexcept {
  events += "pump;";
}

inline std::uint32_t __fastcall forward_overview(
    void* receiver, void*, const std::uint8_t* message) noexcept {
  std::string bytes;
  for (std::size_t index = 0; index < 8; ++index) {
    bytes += hex32(message[index]).substr(6);
  }
  events += "overview:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(receiver))) + ':' + bytes + ';';
  return current->target_result;
}

inline void install_dependencies() {
  caocao::native::runtime_bridge_helper_dependencies() = {
      &render_scene,
      &set_deadline,
      &pump,
      &forward_overview,
  };
}

inline std::string run(const Vector& vector) {
  current = &vector;
  events.clear();
  install_dependencies();
  std::uint32_t result = 0;
  switch (vector.function) {
    case 0x00421879U:
      caocao::native::present_scene_event_421879(
          reinterpret_cast<void*>(static_cast<std::uintptr_t>(vector.arg0)),
          nullptr, static_cast<std::int32_t>(vector.arg0),
          static_cast<std::int32_t>(vector.arg1));
      break;
    case 0x004698AFU:
      result = caocao::native::send_overview_message_4698af(
          reinterpret_cast<void*>(static_cast<std::uintptr_t>(vector.arg0)),
          nullptr);
      break;
    default:
      events += "invalid;";
      break;
  }
  caocao::native::reset_runtime_bridge_helper_dependencies();
  return "name=" + vector.name + " result=" + hex32(result) + " events=" +
         events;
}

}  // namespace runtime_bridge_helpers_test_support
