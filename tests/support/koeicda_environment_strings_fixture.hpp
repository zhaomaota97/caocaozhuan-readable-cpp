#pragma once

#include <caocao/native/koeicda_environment_strings.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace koeicda_environment_strings_test_support {

struct Vector {
  std::string name;
  std::uint32_t mode;
  bool wide_available;
  bool ansi_available;
  std::uint32_t conversion_mode;
  bool allocation_available;
  std::uint32_t last_error;
  std::vector<std::uint8_t> wide_bytes;
  std::vector<std::uint8_t> ansi_bytes;
};

inline std::vector<std::uint8_t> bytes(const std::string& text) {
  std::vector<std::uint8_t> value;
  for (std::size_t i = 0; i + 1U < text.size(); i += 2U)
    value.push_back(static_cast<std::uint8_t>(
        std::stoul(text.substr(i, 2), nullptr, 16)));
  return value;
}

inline std::uint32_t word(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty()) continue;
    std::array<std::string, 9> f{};
    std::istringstream row(line);
    for (auto& item : f) std::getline(row, item, '\t');
    result.push_back({f[0], word(f[1]), word(f[2]) != 0U,
                      word(f[3]) != 0U, word(f[4]),
                      word(f[5]) != 0U, word(f[6]), bytes(f[7]), bytes(f[8])});
  }
  return result;
}

inline std::string trace;
inline const Vector* active = nullptr;
inline std::vector<wchar_t> wide;
inline std::vector<char> ansi;
inline std::uint32_t allocation_size = 0U;
inline char* allocation = nullptr;

inline wchar_t* __stdcall get_wide() noexcept {
  trace += "get-wide;";
  return active->wide_available ? wide.data() : nullptr;
}

inline char* __stdcall get_ansi() noexcept {
  trace += "get-ansi;";
  return active->ansi_available ? ansi.data() : nullptr;
}

inline std::int32_t __stdcall free_wide(wchar_t*) noexcept {
  trace += "free-wide;";
  return 1;
}

inline std::int32_t __stdcall free_ansi(char*) noexcept {
  trace += "free-ansi;";
  return 1;
}

inline std::int32_t __stdcall convert(
    std::uint32_t, std::uint32_t, const wchar_t* source, std::int32_t count,
    char* output, std::int32_t, const char*, std::int32_t*) noexcept {
  if (output == nullptr) {
    trace += "wide-size:" + std::to_string(count) + ';';
    return active->conversion_mode == 0U ? 0 : count;
  }
  trace += "wide-convert:" + std::to_string(count) + ';';
  if (active->conversion_mode == 2U) return 0;
  for (std::int32_t i = 0; i < count; ++i)
    output[i] = static_cast<char>(source[i]);
  return count;
}

inline std::uint32_t __stdcall get_last_error() noexcept {
  trace += "last-error:" + std::to_string(active->last_error) + ';';
  return active->last_error;
}

inline void* __cdecl allocate(std::uint32_t size) noexcept {
  trace += "alloc:" + std::to_string(size) + ';';
  if (!active->allocation_available) return nullptr;
  allocation_size = size;
  allocation = static_cast<char*>(std::malloc(size));
  return allocation;
}

inline void __cdecl release(void* block) noexcept {
  trace += block == allocation ? "release-converted;" : "release-other;";
  std::free(block);
}

inline std::string run(const Vector& vector) {
  active = &vector;
  wide.assign(vector.wide_bytes.size() / sizeof(wchar_t), L'\0');
  if (!vector.wide_bytes.empty()) {
    std::memcpy(wide.data(), vector.wide_bytes.data(), vector.wide_bytes.size());
  }
  ansi.assign(vector.ansi_bytes.begin(), vector.ansi_bytes.end());
  trace.clear();
  allocation_size = 0U;
  allocation = nullptr;
  std::uint32_t mode = vector.mode;
  auto& hooks = caocao::native::koeicda_environment_string_dependencies();
  caocao::native::reset_koeicda_environment_string_dependencies();
  hooks.get_wide = &get_wide;
  hooks.get_ansi = &get_ansi;
  hooks.free_wide = &free_wide;
  hooks.free_ansi = &free_ansi;
  hooks.convert = &convert;
  hooks.get_last_error = &get_last_error;
  hooks.allocate = &allocate;
  hooks.release = &release;
  hooks.api_mode = &mode;
  auto* result = caocao::native::convert_koeicda_environment_strings();
  std::ostringstream output;
  output << "name=" << vector.name << " trace=" << trace << " result=";
  if (result == nullptr) {
    output << "null";
  } else {
    output << std::hex << std::nouppercase << std::setfill('0');
    for (std::uint32_t i = 0; i < allocation_size; ++i) {
      output << std::setw(2)
             << static_cast<unsigned>(static_cast<unsigned char>(result[i]));
    }
  }
  output << std::dec << " mode=" << mode;
  std::free(result);
  caocao::native::reset_koeicda_environment_string_dependencies();
  active = nullptr;
  return output.str();
}

}  // namespace koeicda_environment_strings_test_support
