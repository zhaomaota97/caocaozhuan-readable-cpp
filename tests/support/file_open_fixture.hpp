#pragma once

#include <caocao/native/file_open.hpp>

#include <algorithm>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace file_open_test_support {

struct Vector {
  std::string kind;
  std::string name;
  std::string prefix;
  std::string filename;
  std::uint32_t initial_handle = 0;
  std::uint16_t mode = 0;
  std::vector<std::uint32_t> handles;
  std::string cwd;
};

struct Context {
  const Vector* vector = nullptr;
  std::size_t next_handle = 0;
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline std::vector<std::uint32_t> parse_handles(const std::string& text) {
  std::vector<std::uint32_t> values;
  if (text == "-") return values;
  std::size_t start = 0;
  while (start <= text.size()) {
    const auto end = text.find(',', start);
    const auto token = text.substr(
        start, end == std::string::npos ? std::string::npos : end - start);
    values.push_back(parse_hex(token));
    if (end == std::string::npos) break;
    start = end + 1;
  }
  return values;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open vectors");
  std::string line;
  if (!std::getline(stream, line)) throw std::runtime_error("missing header");
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::vector<std::string> fields;
    std::size_t start = 0;
    while (start <= line.size()) {
      const auto end = line.find('\t', start);
      fields.push_back(line.substr(start, end - start));
      if (end == std::string::npos) break;
      start = end + 1;
    }
    if (fields.size() != 8U) throw std::runtime_error("bad vector row");
    vectors.push_back({fields[0], fields[1], fields[2], fields[3],
        parse_hex(fields[4]), static_cast<std::uint16_t>(parse_hex(fields[5])),
        parse_handles(fields[6]), fields[7]});
  }
  return vectors;
}

inline void* pointer(std::uint32_t value) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}

inline std::uint32_t __stdcall fake_current_directory(
    std::uint32_t capacity, char* buffer) noexcept {
  const auto& value = context().vector->cwd;
  const auto count = static_cast<std::uint32_t>(value.size());
  if (count < capacity) {
    value.copy(buffer, count);
    buffer[count] = '\0';
  }
  return count;
}

inline char* __cdecl fake_current_path(const char* filename) noexcept {
  context().trace += "current:" + std::string(filename) + ';';
  static std::string path;
  path = "CUR/" + std::string(filename);
  return path.data();
}

inline char* __cdecl fake_relative_path(const char* filename) noexcept {
  context().trace += "relative:" + std::string(filename) + ';';
  static std::string path;
  path = "./" + std::string(filename);
  return path.data();
}

inline void* __stdcall fake_create_file(
    const char* path, std::uint32_t desired_access, std::uint32_t share_mode,
    void*, std::uint32_t creation_disposition,
    std::uint32_t flags_and_attributes, void*) noexcept {
  auto& current = context();
  std::uint32_t result = 0xFFFFFFFFU;
  if (current.next_handle < current.vector->handles.size()) {
    result = current.vector->handles[current.next_handle++];
  }
  current.trace += "create:" + std::string(path) + ':' +
      hex32(desired_access) + ':' + hex32(share_mode) + ':' +
      hex32(creation_disposition) + ':' + hex32(flags_and_attributes) + ';';
  return pointer(result);
}

inline std::string run_append(const Vector& vector) {
  const std::string prefix = vector.prefix == "-" ? "" : vector.prefix;
  std::vector<char> destination(
      prefix.size() + vector.filename.size() + 1);
  std::copy(prefix.begin(), prefix.end(), destination.begin());
  destination[prefix.size()] = '\0';
  char* const result = caocao::native::append_zero_string_4811a0(
      destination.data(), vector.filename.c_str());
  return "kind=strcat name=" + vector.name + " result=" + destination.data() +
      " returned=" + (result == destination.data() ? std::string("dest")
                                                     : std::string("other"));
}

inline std::string run_join(const Vector& vector) {
  using namespace caocao::native;
  reset_file_path_state();
  const char* prefix = vector.prefix == "-" ? nullptr : vector.prefix.c_str();
  char* const result = build_game_path_418e90(prefix, vector.filename.c_str());
  return "kind=join name=" + vector.name + " result=" + result;
}

inline std::string run_cwd(const Vector& vector) {
  using namespace caocao::native;
  reset_file_path_state();
  auto& dependencies = current_directory_path_dependencies();
  dependencies.get_current_directory = &fake_current_directory;
  dependencies.join_path = &build_game_path_418e90;
  context().vector = &vector;
  char* const result = build_current_directory_path_418ed4(
      vector.filename.c_str());
  return "kind=cwd name=" + vector.name + " result=" + result;
}

inline std::string run_relative(const Vector& vector) {
  using namespace caocao::native;
  reset_file_path_state();
  char* const result = build_relative_path_418f06(vector.filename.c_str());
  return "kind=relative name=" + vector.name + " result=" + result;
}

inline std::string run_open(const Vector& vector) {
  using namespace caocao::native;
  reset_file_path_state();
  auto& current = context();
  current.vector = &vector;
  current.next_handle = 0;
  current.trace.clear();
  auto& dependencies = file_open_dependencies();
  dependencies.current_directory_path = &fake_current_path;
  dependencies.relative_path = &fake_relative_path;
  dependencies.create_file = &fake_create_file;
  NativeFileHandle handle{pointer(vector.initial_handle)};
  const auto result = handle.open_file_with_retry_418f5c(
      vector.filename.c_str(), vector.mode);
  return "kind=open name=" + vector.name + " result=" + hex32(result) +
      " final=" + hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(handle.handle))) +
      " trace=" + current.trace;
}

inline std::string run_open_or_create(const Vector& vector) {
  using namespace caocao::native;
  reset_file_path_state();
  auto& current = context();
  current.vector = &vector;
  current.next_handle = 0;
  current.trace.clear();
  auto& dependencies = file_open_dependencies();
  dependencies.current_directory_path = &fake_current_path;
  dependencies.create_file = &fake_create_file;
  NativeFileHandle handle{pointer(vector.initial_handle)};
  const auto result = handle.open_or_create_file_4190bb(
      vector.filename.c_str());
  return "kind=open-or-create name=" + vector.name + " result=" +
      hex32(result) + " final=" + hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(handle.handle))) +
      " trace=" + current.trace;
}

inline std::string run(const Vector& vector) {
  if (vector.kind == "strcat") return run_append(vector);
  if (vector.kind == "join") return run_join(vector);
  if (vector.kind == "cwd") return run_cwd(vector);
  if (vector.kind == "relative") return run_relative(vector);
  if (vector.kind == "open") return run_open(vector);
  if (vector.kind == "open-or-create") return run_open_or_create(vector);
  throw std::runtime_error("unknown file-open vector kind");
}

}  // namespace file_open_test_support
