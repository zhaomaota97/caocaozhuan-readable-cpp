#pragma once

#include <caocao/native/window_teardown_chain.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace window_teardown_chain_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint32_t receiver;
  std::uint32_t tracked_handle;
  std::uint32_t fixed_window_1;
  std::uint32_t fixed_window_2;
  std::uint32_t main_window;
  std::uint32_t tracker_map;
  std::uint32_t child_result;
  std::uint32_t unlink_result;
  std::uint32_t show_result_1;
  std::uint32_t show_result_2;
  std::uint32_t set_parent_result_1;
  std::uint32_t set_parent_result_2;
  std::uint32_t teardown_byte;
};

struct Context {
  const Vector* vector = nullptr;
  std::array<std::uint8_t, 0x20> receiver{};
  std::string trace;
  std::uint32_t show_calls = 0;
  std::uint32_t set_parent_calls = 0;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline void* pointer(std::uint32_t value) {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}

inline std::uint32_t address(const void* value) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(value));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 15> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto separator = line.find('\t', start);
      const auto length = separator == std::string::npos
                              ? std::string::npos : separator - start;
      fields[index] = line.substr(start, length);
      if (index + 1 != fields.size()) start = separator + 1;
    }
    vectors.push_back({
        fields[0], parse_hex(fields[1]), parse_hex(fields[2]),
        parse_hex(fields[3]), parse_hex(fields[4]), parse_hex(fields[5]),
        parse_hex(fields[6]), parse_hex(fields[7]), parse_hex(fields[8]),
        parse_hex(fields[9]), parse_hex(fields[10]), parse_hex(fields[11]),
        parse_hex(fields[12]), parse_hex(fields[13]), parse_hex(fields[14])});
  }
  return vectors;
}

inline std::uint32_t __fastcall destroy_child(void*, void*) noexcept {
  auto& current = context();
  current.trace += "destroy_child=self;";
  return current.vector->child_result;
}

inline std::uint32_t __stdcall unlink_tracker(
    void* map, std::uint32_t key) noexcept {
  auto& current = context();
  current.trace += "unlink_tracker=" + hex32(address(map)) + ":" +
      hex32(key) + ";";
  return current.vector->unlink_result;
}

inline std::int32_t __stdcall show_window(
    void* window, std::int32_t command) noexcept {
  auto& current = context();
  const auto result = current.show_calls++ == 0 ? current.vector->show_result_1
                                                : current.vector->show_result_2;
  current.trace += "show=" + hex32(address(window)) + ":" +
      hex32(static_cast<std::uint32_t>(command)) + ":" + hex32(result) + ";";
  return static_cast<std::int32_t>(result);
}

inline void* __stdcall set_parent(void* window, void* parent) noexcept {
  auto& current = context();
  const auto result =
      current.set_parent_calls++ == 0 ? current.vector->set_parent_result_1
                                      : current.vector->set_parent_result_2;
  current.trace += "parent=" + hex32(address(window)) + ":" +
      hex32(address(parent)) + ":" + hex32(result) + ";";
  return pointer(result);
}

inline void* __stdcall fixed_window_1() noexcept {
  return pointer(context().vector->fixed_window_1);
}

inline void* __stdcall fixed_window_2() noexcept {
  return pointer(context().vector->fixed_window_2);
}

inline void* __stdcall main_window() noexcept {
  return pointer(context().vector->main_window);
}

inline void* __stdcall tracker_map() noexcept {
  return pointer(context().vector->tracker_map);
}

inline void __fastcall teardown_chain(void* receiver, void*) noexcept {
  auto& current = context();
  current.trace += "teardown=self;";
  if (receiver == current.receiver.data()) {
    current.receiver[0x1f] =
        static_cast<std::uint8_t>(current.vector->teardown_byte);
  }
}

inline std::string memory_hex() {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0');
  for (const auto value : context().receiver) {
    stream << std::setw(2) << static_cast<unsigned int>(value);
  }
  return stream.str();
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  current.show_calls = 0;
  current.set_parent_calls = 0;
  for (std::size_t index = 0; index < current.receiver.size(); ++index) {
    current.receiver[index] = static_cast<std::uint8_t>(index * 5U + 3U);
  }
  std::memcpy(current.receiver.data() + 4, &vector.tracked_handle,
              sizeof(vector.tracked_handle));
  window_teardown_dependencies() = {
      &destroy_child, &unlink_tracker, &show_window, &set_parent,
      &fixed_window_1, &fixed_window_2, &main_window, &tracker_map,
      &teardown_chain};
  if (vector.operation == 0x0046D207U) {
    release_tracked_handle_46d207(current.receiver.data());
  } else if (vector.operation == 0x0046E9DBU) {
    destroy_window_chain_46e9db(current.receiver.data());
  } else {
    detach_window_pair_470036(current.receiver.data());
  }
  reset_window_teardown_dependencies();
  std::string result("name=");
  result += vector.name;
  result += " memory=";
  result += memory_hex();
  result += " trace=";
  result += current.trace;
  return result;
}

}  // namespace window_teardown_chain_test_support
