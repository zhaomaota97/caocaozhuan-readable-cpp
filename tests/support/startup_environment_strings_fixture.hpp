#pragma once

#include <caocao/native/startup_environment_strings.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace startup_environment_strings_test_support {

struct Vector {
  std::string name;
  std::uint32_t mode = 0U;
  bool wide_available = false;
  bool ansi_available = false;
  std::uint32_t conversion_mode = 1U;
  bool allocation_available = true;
  std::vector<std::uint8_t> wide_bytes;
  std::vector<std::uint8_t> ansi_bytes;
  std::string expected_trace;
};

inline std::vector<std::uint8_t> parse_bytes(const std::string& text) {
  std::vector<std::uint8_t> result;
  for (std::size_t index = 0; index + 1U < text.size(); index += 2U) {
    result.push_back(static_cast<std::uint8_t>(
        std::stoul(text.substr(index, 2), nullptr, 16)));
  }
  return result;
}

inline std::uint32_t parse_word(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty() || line[0] == '#') continue;
    std::array<std::string, 9> fields{};
    std::istringstream row(line);
    for (auto& field : fields) std::getline(row, field, '\t');
    result.push_back({fields[0], parse_word(fields[1]),
                      parse_word(fields[2]) != 0U,
                      parse_word(fields[3]) != 0U,
                      parse_word(fields[4]),
                      parse_word(fields[5]) != 0U,
                      parse_bytes(fields[6]), parse_bytes(fields[7]),
                      fields[8]});
  }
  return result;
}

inline std::string hex_memory(const char* pointer, std::size_t size) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0');
  for (std::size_t index = 0; index < size; ++index) {
    output << std::setw(2)
           << static_cast<unsigned>(static_cast<unsigned char>(pointer[index]));
  }
  return output.str();
}

inline std::string trace;
inline const Vector* active_vector = nullptr;
inline std::vector<wchar_t> active_wide;
inline std::vector<char> active_ansi;
inline std::uint32_t allocated_size = 0U;
inline char* allocated_pointer = nullptr;

inline wchar_t* __stdcall get_wide() noexcept {
  trace += "get-wide;";
  return active_vector->wide_available ? active_wide.data() : nullptr;
}

inline char* __stdcall get_ansi() noexcept {
  trace += "get-ansi;";
  return active_vector->ansi_available ? active_ansi.data() : nullptr;
}

inline std::int32_t __stdcall free_wide(wchar_t*) noexcept {
  trace += "free-wide;";
  return 1;
}

inline std::int32_t __stdcall free_ansi(char*) noexcept {
  trace += "free-ansi;";
  return 1;
}

inline std::int32_t __stdcall wide_to_ansi(
    std::uint32_t, std::uint32_t, const wchar_t* wide_string,
    std::int32_t wide_count, char* output, std::int32_t, const char*,
    std::int32_t*) noexcept {
  if (output == nullptr) {
    trace += "wide-size:" + std::to_string(wide_count) + ';';
    return active_vector->conversion_mode == 0U ? 0 : wide_count;
  }
  trace += "wide-convert:" + std::to_string(wide_count) + ';';
  if (active_vector->conversion_mode == 2U) return 0;
  for (std::int32_t index = 0; index < wide_count; ++index) {
    output[index] = static_cast<char>(wide_string[index]);
  }
  return wide_count;
}

inline std::uint32_t __cdecl allocate(std::uint32_t size) noexcept {
  trace += "alloc:" + std::to_string(size) + ';';
  if (!active_vector->allocation_available) return 0U;
  allocated_size = size;
  allocated_pointer = static_cast<char*>(std::malloc(size));
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      allocated_pointer));
}

inline void __cdecl release(std::uint32_t block) noexcept {
  auto* pointer = reinterpret_cast<char*>(static_cast<std::uintptr_t>(block));
  trace += pointer == allocated_pointer ? "release-converted;" : "release-other;";
  std::free(pointer);
}

inline std::string run(const Vector& vector) {
  active_vector = &vector;
  active_wide.assign(vector.wide_bytes.size() / sizeof(wchar_t), L'\0');
  if (!vector.wide_bytes.empty()) {
    std::memcpy(active_wide.data(), vector.wide_bytes.data(),
                vector.wide_bytes.size());
  }
  active_ansi.assign(vector.ansi_bytes.begin(), vector.ansi_bytes.end());
  trace.clear();
  allocated_size = 0U;
  allocated_pointer = nullptr;
  std::uint32_t mode = vector.mode;

  auto& hooks = caocao::native::startup_environment_strings_dependencies();
  caocao::native::reset_startup_environment_strings_dependencies();
  hooks.get_wide = &get_wide;
  hooks.get_ansi = &get_ansi;
  hooks.free_wide = &free_wide;
  hooks.free_ansi = &free_ansi;
  hooks.wide_to_ansi = &wide_to_ansi;
  hooks.allocate = &allocate;
  hooks.release = &release;
  hooks.api_mode = &mode;
  const auto* result = caocao::native::convert_startup_environment_strings();

  std::ostringstream output;
  output << "name=" << vector.name << " trace=" << trace
         << " result=";
  if (result == nullptr) {
    output << "null";
  } else {
    output << hex_memory(result, allocated_size);
  }
  output << " mode=" << mode;
  std::free(const_cast<char*>(result));
  caocao::native::reset_startup_environment_strings_dependencies();
  active_vector = nullptr;
  return output.str();
}

}  // namespace startup_environment_strings_test_support
