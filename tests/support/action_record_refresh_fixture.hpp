#pragma once

#include <caocao/native/action_record_refresh.hpp>

#include <algorithm>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_record_refresh_test_support {

struct Vector {
  std::string name;
  std::int32_t index{0};
  std::uint32_t record{0};
};

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto first = line.find('\t');
    const auto second = line.find('\t', first + 1);
    if (first == std::string::npos || second == std::string::npos) return {};
    Vector vector;
    vector.name = line.substr(0, first);
    vector.index = static_cast<std::int32_t>(
        parse_hex(line.substr(first + 1, second - first - 1)));
    vector.record = parse_hex(line.substr(second + 1));
    result.push_back(vector);
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return stream.str();
}

inline const Vector* current = nullptr;
inline std::string events;
constexpr std::uintptr_t kReceiver = 0x12340000U;

inline void __fastcall reset(void* receiver, void*) noexcept {
  events += "reset:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(receiver))) + ';';
}

inline void* __fastcall select(
    void* receiver, void*, std::int32_t index) noexcept {
  events += "select:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(receiver))) + ':' +
      hex32(static_cast<std::uint32_t>(index)) + ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(current->record));
}

inline void __fastcall apply(
    void* receiver, void*, void* record) noexcept {
  events += "apply:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(receiver))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(record))) + ';';
}

inline std::string run(const Vector& vector) {
  current = &vector;
  events.clear();
  auto* receiver = reinterpret_cast<void*>(kReceiver);
  caocao::native::action_record_refresh_dependencies() = {
      &reset, &select, &apply};
  caocao::native::action_record_refresh_468bd1(
      receiver, nullptr, vector.index);
  caocao::native::reset_action_record_refresh_dependencies();
  return "name=" + vector.name + " result=00000000 events=" + events;
}

}  // namespace action_record_refresh_test_support
